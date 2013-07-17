
#include "stdafx.h"
const UINT CSocketServer::DEFAULTPORT = 1000;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CSocketServer::CSocketServer():
sock(INVALID_SOCKET),
clientsock(INVALID_SOCKET)
,ServerIp(_T(""))
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSocketServer::~CSocketServer()
{
// 	if(NfcThread.IsRunning())
// 	{
// 		NfcThread.Release();
// 	}
	ReleaseServer();
}
//--------------------------------------------------------------
//|
//|객체 초기화 함수
//|
//---------------------------------------------------------------
// #include <BluetoothAPIs.h>
// BOOL __stdcall callback(ULONG uAttribId, LPBYTE pValueStream, ULONG cbStreamSize, LPVOID pvParam)
// {
// 	SDP_ELEMENT_DATA element;
// 	if(ERROR_SUCCESS != BluetoothSdpGetElementData(pValueStream, cbStreamSize, & element))
// 	{
// 		return false;
// 	}
// 	return true;
// }
BOOL CSocketServer::initServer(HWND _hwnd)
{
	BOOL b=FALSE;
	//========================================
	// 부모 클래스
	//========================================
	hWndp = _hwnd;

	//윈속 초기화
	WSADATA wsa;
	if(WSAStartup(MAKEWORD(2,2),&wsa) !=0)
		return b;

	//버퍼 초기화
	memset(recvbuf, 0x00, BUFFSIZE_4096);
	//스래드 생성
	NfcThread.Create(ThreadProcess, (LPVOID)this);
	//
	HOSTENT *phostnet;
	char myaddr[MAX_PATH];
	memset(myaddr, 0, MAX_PATH);
	gethostname(myaddr, sizeof(myaddr));
	phostnet = gethostbyname(myaddr);
	ServerIp = inet_ntoa(*(in_addr*)*phostnet->h_addr_list);

	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("IP:%s>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),ServerIp, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
	GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
	return b;
}
//--------------------------------------------------------------
//|
//|Local ip
//|
//---------------------------------------------------------------
//
CString CSocketServer::GetLocalIp()
{
	return ServerIp;
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CSocketServer::ReleaseServer()
{
	if(clientsock!= INVALID_SOCKET)
	{
		closesocket(clientsock); clientsock=0;
	}
	if(sock!= INVALID_SOCKET)
	{
		closesocket(sock); sock=0;
	}
	WSACleanup();
}

void CSocketServer::ServerMain(CSocketServer *_socketserver)
{
	int retval;
	while(TRUE)
	{
		SOCKADDR_IN serveraddr;
		int addrlen = sizeof(serveraddr);
		SOCKET _clientsocket = 0;
		_clientsocket = accept(_socketserver->GetServerSocket(), (SOCKADDR*)&serveraddr, &addrlen);
		if(_clientsocket != INVALID_SOCKET)
		{
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString strtime=_T("");
			strtime.Format(_T("ACCEPT:%s>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),inet_ntoa(serveraddr.sin_addr), dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			_socketserver->SetClientSocket(_clientsocket);
			//송수신 임시버퍼
			byte tempbuf[BUFFSIZE_1024];
			UINT tempbuflen=BUFFSIZE_1024;
			while(TRUE)
			{
				memset(tempbuf, 0x00, BUFFSIZE_1024);
				retval = recv(_clientsocket,(char*)tempbuf, tempbuflen, 0);
				if(retval == SOCKET_ERROR)
				{
					break;
				}
				else if(retval == 0)
				{
					break;
				}
				else
				{
					_socketserver->TransferClientMessage(tempbuf, retval);
				}
			}
		}
		else
		{
			break;
		}
	}
}
BOOL CSocketServer::SendData(int code, CString type, byte* data, UINT datalen)
{
	BOOL b=FALSE;
	return b;
}
BOOL CSocketServer::CreateServer()
{
	int retval;
	//윈속 초기화
	WSADATA wsa;
	if(WSAStartup(MAKEWORD(2,2),&wsa) !=0)
		return FALSE;
	//socket()
	sock = socket(AF_INET, SOCK_STREAM,0);
	if(sock == INVALID_SOCKET)
	{
		return FALSE;
	}
	//bind()
	SOCKADDR_IN serveraddr;
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_addr.s_addr = htons(INADDR_ANY);
	serveraddr.sin_port = htons(DEFAULTPORT);

	retval = bind(sock, (SOCKADDR*)&serveraddr, sizeof(serveraddr));
	if(retval==SOCKET_ERROR)
	{
		closesocket(sock); sock=INVALID_SOCKET;
		WSACleanup();
		MessageBox(NULL, "서버 bind 실패", "확인", MB_OK);
		return FALSE;
	}
	retval = listen(sock, 1);
	if(retval==SOCKET_ERROR)
	{
		closesocket(sock); sock=INVALID_SOCKET;
		WSACleanup();
		MessageBox(NULL, "서버 listen 실패", "확인", MB_OK);
		return FALSE;
	}
	else
	{
		//DebugEditCall("Send 준비상태");
	}
	return TRUE;

}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
SOCKET CSocketServer::GetServerSocket()
{
	return sock;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CSocketServer::SetClientSocket(SOCKET _clientsock)
{
	clientsock = _clientsock;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CSocketServer::ThreadProcess(LPVOID lpArg)
{
	CSocketServer *socketserver = (CSocketServer *)lpArg;
	//서버 생성
	if(socketserver->CreateServer())
	{
		//서버 통신
		socketserver->ServerMain(socketserver);
	}
	//스래드 종료
	socketserver->NfcThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CSocketServer::DebugEditCall(CString str)
{
#if DEBUGVIEWER
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(), len);
	PostMessage(hWndp, WM_COMMANDDEBUGSTRING,0,(LPARAM)data);
#endif//DEBUGVIEWER
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CSocketServer::TransferClientMessage(byte* str, int len)
{
// 	COleDateTime dateTime;
// 	dateTime = COleDateTime::GetCurrentTime();
// 	CString strtime=_T("");
// 	strtime.Format(_T("Msg:%s>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),(char*)str, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
// 	GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);

	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str, len);
	PostMessage(hWndp, WM_NFCAQDEVICEMESSAGE,AQDCMSG_SERVER,(LPARAM)data);
}