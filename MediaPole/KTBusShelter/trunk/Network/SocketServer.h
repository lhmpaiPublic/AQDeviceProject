
#ifndef __SOCKETESERVER_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __SOCKETESERVER_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSocketServer
{
	HWND hWndp;
	//
	CThread NfcThread;
	//
	CString ServerIp;
public:
	//생성자
	CSocketServer();
	//소멸자
	~CSocketServer();
//======================================================//
//		 디폴트 클라이언트 접속 값
//======================================================//
	static const UINT DEFAULTPORT;
//======================================================//
//			일반함수 선언
//======================================================//
	void ServerMain(CSocketServer *_socketserver);
	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
//=======================================================//
//			객체 포인터 변수
//======================================================//

//=======================================================//
//			멤버변수 선언
//======================================================//
	SOCKET sock;
	SOCKET clientsock;
	//수신 버퍼
	byte recvbuf[BUFFSIZE_4096];
	UINT recvbuflen;
	//포트
	u_short port;
	//사용내역 조회 구조체
//======================================================//
//			
//======================================================//
	void ReleaseServer();
	BOOL initServer(HWND _hwnd);
	BOOL CreateServer();
	BOOL SendData(int code, CString type, byte* data, UINT datalen);
//=======================================================//
	//디버그 출력 호출
	void DebugEditCall(CString str);

	SOCKET GetServerSocket();
	void SetClientSocket(SOCKET _clientsock);
	//
	void TransferClientMessage(byte* str, int len);
	//
	CString GetLocalIp();
};
#endif// __SOCKETESERVER_74F736E25AB94b5dA789E4730F58F2A1_H__
