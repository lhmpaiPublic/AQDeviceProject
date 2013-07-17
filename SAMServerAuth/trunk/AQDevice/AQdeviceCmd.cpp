
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAQdeviceCmd::CAQdeviceCmd(void):
m_module(NULL),
bLoadModule(FALSE),
mp_AQNFCManager(NULL),
mp_AQNFCDestroy(NULL),
mp_SetNFCCardMode(NULL),
mp_SetNFCReaderMode(NULL),
mp_SetNFCP2PMode(NULL),
mp_ModeReset_init(NULL),
mp_GetNFCCommandErrorData(NULL),
mp_PollingStop(NULL),
mp_SetParameter(NULL),
mp_GetParameter(NULL),
mp_NfcApduCommand(NULL),
mp_JEWELTOPAZCmdResp(NULL),
mp_ISO15693CmdResp(NULL),
mp_ISO7816Open(NULL),
mp_ISO7816Close(NULL),
mp_ISO7816CmdResp(NULL),
mp_NFCIp1Send(NULL),
mp_NPPServer(NULL),
mp_MIFAREAuth(NULL),
mp_MIFARERead(NULL),
mp_MIFAREWrite(NULL),
mp_ActiveUriDataWrite(NULL),
mp_ActiveMifareUriDataWrite(NULL),
mp_ActiveMediaTextDataWrite(NULL),
mp_ActiveMediaApplicationDataWrite(NULL),
mp_GetSamCount(NULL),
mp_AQDeviceVersion(NULL),
mp_AQAuthSamInit(NULL),
mp_AQAuthVerify(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAQdeviceCmd::~CAQdeviceCmd(void)
{
	if( bLoadModule && m_module!=NULL)
	{
		::FreeLibrary(m_module);
	}
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
BOOL CAQdeviceCmd::initAQdeviceCmd(HWND _hWnd, LPCTSTR dlllib)
{
	hWndp=_hWnd;
	bLoadModule=FALSE;
	if(dlllib && *dlllib)
	{
		if(m_module!=NULL)
		{
			::FreeLibrary(m_module);
		}
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
		}
	}
	return bLoadModule;
}
//--------------------------------------------------------------
//|
//|AQ NFc 객체 생성
//|
//---------------------------------------------------------------
AQErrorCode CAQdeviceCmd::AQNFCManager(LPVOID lpThreadParameter)
{
	FARPROC pfn = NULL;
	if(mp_AQNFCManager==NULL && bLoadModule)
	{
		if( m_module )
		{	
			mp_AQNFCManager = (type_AQNFCManager) GetProcAddressFunc(_T("AQNFCManager"));
		}
	}
	if(mp_AQNFCManager)
		return mp_AQNFCManager(lpThreadParameter);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|AQ NFc 객체 소멸
//|
//---------------------------------------------------------------
void CAQdeviceCmd::AQNFCDestroy()
{
	if(mp_AQNFCDestroy==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_AQNFCDestroy = (type_AQNFCDestroy) GetProcAddressFunc("AQNFCDestroy");
		}
	}
	else
		mp_AQNFCDestroy();
}
//--------------------------------------------------------------
//|
//|카드 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode CAQdeviceCmd::SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc)
{
	if(mp_SetNFCCardMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCCardMode = (type_SetNFCCardMode) GetProcAddressFunc("SetNFCCardMode");
		}
	}
	if(mp_SetNFCCardMode)
		return mp_SetNFCCardMode(_cardfunc);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|리더 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode CAQdeviceCmd::SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, AQPollingReaderType readermode)
{
	if(mp_SetNFCReaderMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCReaderMode = (type_SetNFCReaderMode) GetProcAddressFunc("SetNFCReaderMode");
		}
	}
	if(mp_SetNFCReaderMode)
		return mp_SetNFCReaderMode(_readfunc, readermode);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|P2P 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode CAQdeviceCmd::SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc)
{
	if(mp_SetNFCP2PMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCP2PMode = (type_SetNFCP2PMode) GetProcAddressFunc("SetNFCP2PMode");
		}
	}
	if(mp_SetNFCP2PMode)
		return mp_SetNFCP2PMode(_p2pfunc);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|디바이스 리셋 함수
//|
//---------------------------------------------------------------
BOOL CAQdeviceCmd::ModeReset_init()
{
	if(mp_ModeReset_init==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ModeReset_init = (type_ModeReset_init) GetProcAddressFunc("ModeReset_init");
		}
	}
	if(mp_ModeReset_init)
		return mp_ModeReset_init();
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|에러 값 가져오는 함수
//|
//---------------------------------------------------------------
BOOL CAQdeviceCmd::GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen)
{
	if(mp_GetNFCCommandErrorData==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetNFCCommandErrorData = (type_GetNFCCommandErrorData) GetProcAddressFunc("GetNFCCommandErrorData");
		}
	}
	if(mp_GetNFCCommandErrorData)
		return mp_GetNFCCommandErrorData(ErrorData, ErrorDatalen);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|디바이스 버전 채크
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::AQDeviceVersion(byte* version, int& resplen)
{
	if(mp_AQDeviceVersion==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQDeviceVersion = (type_AQDeviceVersion) GetProcAddressFunc("AQDeviceVersion");
		}
	}
	if(mp_AQDeviceVersion)
		return mp_AQDeviceVersion(version, resplen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|AQ  서버 인증값 초기화(가져오기)
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::AQAuthSamInit(byte* SamAuth, int& SamAuthlen)
{
	if(mp_AQAuthSamInit==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQAuthSamInit = (type_AQAuthSamInit) GetProcAddressFunc("AQAuthSamInit");
		}
	}
	if(mp_AQAuthSamInit)
		return mp_AQAuthSamInit(SamAuth, SamAuthlen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|서버 인증값으로 응답값 받기
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen)
{
	if(mp_AQAuthVerify==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQAuthVerify = (type_AQAuthVerify) GetProcAddressFunc("AQAuthVerify");
		}
	}
	if(mp_AQAuthVerify)
		return mp_AQAuthVerify(Authdata, Authlen, respdata, resplen);
	return  Any_E_NotLoadLib;
}
//NFC 함수
//--------------------------------------------------------------
//|
//|Polling Stop
//|
//---------------------------------------------------------------
AQErrorCode CAQdeviceCmd::PollingStop()
{
	if(mp_PollingStop==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_PollingStop = (type_PollingStop) GetProcAddressFunc("PollingStop");
		}
	}
	if(mp_PollingStop)
		return mp_PollingStop();
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|SetParameter
//|
//---------------------------------------------------------------
AQErrorCode CAQdeviceCmd::SetParameter(SetParameterCmdType param, byte* data, int datalen)
{
	if(mp_SetParameter==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetParameter = (type_SetParameter) GetProcAddressFunc("SetParameter");
		}
	}
	if(mp_SetParameter)
		return mp_SetParameter(param, data, datalen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|GetParameter
//|
//---------------------------------------------------------------
AQErrorCode CAQdeviceCmd::GetParameter(GetParameterCmdType param, byte* respdata, int& resplen)
{
	if(mp_GetParameter==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetParameter = (type_GetParameter) GetProcAddressFunc("GetParameter");
		}
	}
	if(mp_GetParameter)
		return mp_GetParameter(param, respdata, resplen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Apdu cmdresp
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
	if(mp_NfcApduCommand==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NfcApduCommand = (type_NfcApduCommand) GetProcAddressFunc("NfcApduCommand");
		}
	}
	if(mp_NfcApduCommand)
		return mp_NfcApduCommand(Apdudata, len, respdata, resplen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|jewel
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
{
	if(mp_JEWELTOPAZCmdResp==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_JEWELTOPAZCmdResp = (type_JEWELTOPAZCmdResp) GetProcAddressFunc("JEWELTOPAZCmdResp");
		}
	}
	if(mp_JEWELTOPAZCmdResp)
		return mp_JEWELTOPAZCmdResp(_cmd, _data, len, respdata, resplen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO15693 APDU Command
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
{
	if(mp_ISO15693CmdResp==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO15693CmdResp = (type_ISO15693CmdResp) GetProcAddressFunc("ISO15693CmdResp");
		}
	}
	if(mp_ISO15693CmdResp)
		return mp_ISO15693CmdResp(_cmd, payload, len, respdata, resplen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO 7816 Open
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ISO7816Open(byte samIndex)
{
	if(mp_ISO7816Open==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816Open = (type_ISO7816Open) GetProcAddressFunc("ISO7816Open");
		}
	}
	if(mp_ISO7816Open)
		return mp_ISO7816Open(samIndex);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO 7816 Close
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ISO7816Close()
{
	if(mp_ISO7816Close==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816Close = (type_ISO7816Close) GetProcAddressFunc("ISO7816Close");
		}
	}
	if(mp_ISO7816Close)
		return mp_ISO7816Close();
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO 7816 APDU Command
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	if(mp_ISO7816CmdResp==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816CmdResp = (type_ISO7816CmdResp) GetProcAddressFunc("ISO7816CmdResp");
		}
	}
	if(mp_ISO7816CmdResp)
		return mp_ISO7816CmdResp(cmddata, len, respdata, resplen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|P2p 구현 함수
//Ip1타입 P2p
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::NFCIp1Send(byte mi, byte* _data, int len)
{
	if(mp_NFCIp1Send==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NFCIp1Send = (type_NFCIp1Send) GetProcAddressFunc("NFCIp1Send");
		}
	}
	if(mp_NFCIp1Send)
		return mp_NFCIp1Send(mi, _data, len);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|P2p Receive
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::NPPServer()
{
	if(mp_NPPServer==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NPPServer = (type_NPPServer) GetProcAddressFunc("NPPServer");
		}
	}
	if(mp_NPPServer)
		return mp_NPPServer();
	return  Any_E_NotLoadLib;
}
//Mifare
//--------------------------------------------------------------
//|
//|Mifare Data 인증 함수
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
{
	if(mp_MIFAREAuth==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_MIFAREAuth = (type_MIFAREAuth) GetProcAddressFunc("MIFAREAuth");
		}
	}
	if(mp_MIFAREAuth)
		return mp_MIFAREAuth(sector, keykind, keydata, len);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Mifare Data Read 함수
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
{
	if(mp_MIFARERead==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_MIFARERead = (type_MIFARERead) GetProcAddressFunc("MIFARERead");
		}
	}
	if(mp_MIFARERead)
		return mp_MIFARERead(sector, blocknum, respdata, resplen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Mifare Data Write 함수
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
	if(mp_MIFAREWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_MIFAREWrite = (type_MIFAREWrite) GetProcAddressFunc("MIFAREWrite");
		}
	}
	if(mp_MIFAREWrite)
		return mp_MIFAREWrite(sector, blocknum, _data, len);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Uri Type  Data Write
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ActiveUriDataWrite(NfcHeader headertype, byte* _uridata, int len)
{
	if(mp_ActiveUriDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveUriDataWrite = (type_ActiveUriDataWrite) GetProcAddressFunc("ActiveUriDataWrite");
		}
	}
	if(mp_ActiveUriDataWrite)
		return mp_ActiveUriDataWrite(headertype, _uridata, len);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Uri Type  Data Mifare Write
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen)
{
	if(mp_ActiveMifareUriDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveMifareUriDataWrite = (type_ActiveMifareUriDataWrite) GetProcAddressFunc("ActiveMifareUriDataWrite");
		}
	}
	if(mp_ActiveMifareUriDataWrite)
		return mp_ActiveMifareUriDataWrite(sector, blocknum, _uridata, uridatalen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//| Media data text/ Write
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ActiveMediaTextDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(mp_ActiveMediaTextDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveMediaTextDataWrite = (type_ActiveMediaTextDataWrite) GetProcAddressFunc("ActiveMediaTextDataWrite");
		}
	}
	if(mp_ActiveMediaTextDataWrite)
		return mp_ActiveMediaTextDataWrite(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//| Media data application/ Write
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::ActiveMediaApplicationDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(mp_ActiveMediaApplicationDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveMediaApplicationDataWrite = (type_ActiveMediaApplicationDataWrite) GetProcAddressFunc("ActiveMediaApplicationDataWrite");
		}
	}
	if(mp_ActiveMediaApplicationDataWrite)
		return mp_ActiveMediaApplicationDataWrite(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen);
	return  Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Sam Count
//|
//---------------------------------------------------------------
AQErrorCode  CAQdeviceCmd::GetSamCount(byte samIndex, int& _count)
{
	if(mp_GetSamCount==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetSamCount = (type_GetSamCount) GetProcAddressFunc("GetSamCount");
		}
	}
	if(mp_GetSamCount)
		return mp_GetSamCount(samIndex, _count);
	return  Any_E_NotLoadLib;
}
FARPROC CAQdeviceCmd::GetProcAddressFunc(LPCTSTR lpProcName)
{
	if(m_module==NULL) return NULL;
	TCHAR ProcName[MAX_PATH];
	ZeroMemory(ProcName, MAX_PATH*sizeof(TCHAR));
	memcpy(ProcName, lpProcName, lstrlen(lpProcName)*sizeof(TCHAR));
	FARPROC Farproc = NULL;
	Farproc = ::GetProcAddress(m_module,ProcName);
	if(Farproc==NULL)
	{
		return NULL;
	}
	return Farproc;
}
