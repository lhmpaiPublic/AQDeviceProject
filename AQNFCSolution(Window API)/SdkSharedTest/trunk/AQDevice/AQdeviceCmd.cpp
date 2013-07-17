
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAQdeviceCmd::CAQdeviceCmd(void):
m_module(NULL),
bLoadModule(FALSE),
AQInstance(NULL),
mp_AQNFCManager(NULL),
mp_AQNFCDestroy(NULL),
mp_getInstance(NULL),
mp_ReleaseInstance(NULL),
mp_initDevice(NULL),
mp_SetFirstNFCCardModeSetting(NULL),
mp_SetFirstNFCReaderModeSetting(NULL),
mp_SetFirstNFCP2PModeSetting(NULL),
mp_SetNFCCardMode(NULL),
mp_SetNFCReaderMode(NULL),
mp_SetNFCP2PMode(NULL),
mp_ModeReset_init(NULL),
mp_ModeReStart(NULL),
mp_GetNFCCommandErrorData(NULL),
mp_PollingStart(NULL),
mp_PollingReStart(NULL),
mp_PollingStop(NULL),
mp_SESSIONClose(NULL),
mp_AQDeviceVersion(NULL),
mp_GetFirmwareVersion(NULL),
mp_NfcApduCommand(NULL),
mp_NDEFDataWrite(NULL),
mp_NDEFDataRead(NULL),
mp_JEWELTOPAZCmdResp(NULL),
mp_ISO15693CmdResp(NULL),
mp_ISO7816Open(NULL),
mp_ISO7816Close(NULL),
mp_ISO7816CmdResp(NULL),
mp_NFCIp1Send(NULL),
mp_NPPServer(NULL),
mp_NPPClient(NULL),
mp_MIFAREAuth(NULL),
mp_MIFARERead(NULL),
mp_MIFAREWrite(NULL),
mp_NDEFUriParser(NULL),
mp_NDEFMifareUriParser(NULL),
mp_NDEFMediaTextParser(NULL),
mp_NDEFMediaApplicationParser(NULL),
mp_ActiveUriDataWrite(NULL),
mp_ActiveMifareUriDataWrite(NULL),
mp_ActiveMediaTextDataWrite(NULL),
mp_ActiveMediaApplicationDataWrite(NULL),
mp_ActiveExternalDataWrite(NULL),
mp_CommandNFCData(NULL),
mp_AQDeviceNFCData(NULL),
mp_NFCDataParser(NULL),
mp_SetFirmwareUpdateMode(NULL),
mp_LEDControl(NULL),
mp_SOFTReset(NULL),
mp_SERIALNumberWrite(NULL),
mp_SERIALNumberRead(NULL),
mp_AQDeviceNFCDataCardWrite(NULL),
mp_AQDeviceNFCDataP2PWrite(NULL),
mp_AQDeviceNFCDataP2PServer(NULL),
mp_AQNfcDelayP2PServer(NULL),
mp_AQNfcDelayP2PClient(NULL),
mp_AQNfcDelayCard(NULL),
mp_AQNfcDelayReader(NULL),
mp_AQNfcDelayPollingStop(NULL),
mp_AQNFCDelayManager(NULL),
mp_AQNfcOpenState(NULL),
mp_CreateAQNfcShared(NULL),
mp_ReleaseAQNfcShared(NULL),
mp_SharedCommand(NULL),
mp_SharedCommandResp(NULL),
mp_ISO7816Openshared(NULL),
mp_ISO7816CmdRespShared(NULL),
mp_ISO7816CloseShared(NULL),
mp_GetWebLicenseSend32Data(NULL),
mp_GetWebLicenseSend16Data(NULL),
mp_AQNfcDelayLed(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAQdeviceCmd::~CAQdeviceCmd(void)
{
	Release();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQdeviceCmd::Release(void)
{
	if( bLoadModule && m_module!=NULL)
	{
		AQNFCDestroy();
		::FreeLibrary(m_module);
	}
	m_module=NULL;
	bLoadModule=FALSE;
	AQInstance=NULL;
	mp_AQNFCManager=NULL;
	mp_AQNFCDestroy=NULL;
	mp_getInstance=NULL;
	mp_ReleaseInstance=NULL;
	mp_initDevice=NULL;
	mp_SetFirstNFCCardModeSetting=NULL;
	mp_SetFirstNFCReaderModeSetting=NULL;
	mp_SetFirstNFCP2PModeSetting=NULL;
	mp_SetNFCCardMode=NULL;
	mp_SetNFCReaderMode=NULL;
	mp_SetNFCP2PMode=NULL;
	mp_ModeReset_init=NULL;
	mp_ModeReStart=NULL;
	mp_GetNFCCommandErrorData=NULL;
	mp_PollingStart=NULL;
	mp_PollingReStart=NULL;
	mp_PollingStop=NULL;
	mp_SESSIONClose=NULL;
	mp_AQDeviceVersion=NULL;
	mp_GetFirmwareVersion=NULL;
	mp_NfcApduCommand=NULL;
	mp_NDEFDataWrite=NULL;
	mp_NDEFDataRead=NULL;
	mp_JEWELTOPAZCmdResp=NULL;
	mp_ISO15693CmdResp=NULL;
	mp_ISO7816Open=NULL;
	mp_ISO7816Close=NULL;
	mp_ISO7816CmdResp=NULL;
	mp_NFCIp1Send=NULL;
	mp_NPPServer=NULL;
	mp_NPPClient=NULL;
	mp_MIFAREAuth=NULL;
	mp_MIFARERead=NULL;
	mp_MIFAREWrite=NULL;
	mp_NDEFUriParser=NULL;
	mp_NDEFMifareUriParser=NULL;
	mp_NDEFMediaTextParser=NULL;
	mp_NDEFMediaApplicationParser=NULL;
	mp_ActiveUriDataWrite=NULL;
	mp_ActiveMifareUriDataWrite=NULL;
	mp_ActiveMediaTextDataWrite=NULL;
	mp_ActiveMediaApplicationDataWrite=NULL;
	mp_ActiveExternalDataWrite=NULL;
	mp_CommandNFCData=NULL;
	mp_AQDeviceNFCData=NULL;
	mp_NFCDataParser=NULL;
	mp_SetFirmwareUpdateMode=NULL;
	mp_LEDControl=NULL;
	mp_SOFTReset=NULL;
	mp_SERIALNumberWrite=NULL;
	mp_SERIALNumberRead=NULL;
	mp_AQDeviceNFCDataCardWrite=NULL;
	mp_AQDeviceNFCDataP2PWrite=NULL;
	mp_AQDeviceNFCDataP2PServer=NULL;
	mp_AQNfcDelayP2PServer=NULL;
	mp_AQNfcDelayP2PClient=NULL;
	mp_AQNfcDelayCard=NULL;
	mp_AQNfcDelayReader=NULL;
	mp_AQNfcDelayPollingStop=NULL;
	mp_AQNFCDelayManager=NULL;
	mp_AQNfcOpenState=NULL;
	mp_CreateAQNfcShared=NULL;
	mp_ReleaseAQNfcShared=NULL;
	mp_SharedCommand=NULL;
	mp_SharedCommandResp=NULL;
	mp_ISO7816Openshared=NULL;
	mp_ISO7816CmdRespShared=NULL;
	mp_ISO7816CloseShared=NULL;
	mp_GetWebLicenseSend32Data=NULL;
	mp_GetWebLicenseSend16Data=NULL;
	mp_AQNfcDelayLed=NULL;
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::initAQdeviceCmd(HWND _hWnd, LPCTSTR dlllib, LPVOID lpThreadParameter, LPTSTR lic)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_Resp;
	//
	hWndp=_hWnd;
	//AQ NFC DLL 객체 변수 초기화
	Release();
	//DLL 동적 로딩 부분
	if(dlllib && *dlllib)
	{
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
			if(bLoadModule)
			{
				Error = AQNFCManager(lpThreadParameter, lic);
			}
		}
	}
	return Error;
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::initDelayAQdeviceCmd(HWND _hWnd, LPCTSTR dlllib, LPVOID lpThreadParameter, GENERALEVENTFUNC_ROUTINE _genfunc, int delay, LPTSTR lic)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_Resp;
	//
	hWndp=_hWnd;
	//AQ NFC DLL 객체 변수 초기화
	Release();
	//DLL 동적 로딩 부분
	if(dlllib && *dlllib)
	{
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
			if(bLoadModule)
			{
				Error = AQNFCDelayManager(lpThreadParameter, _genfunc, delay, lic);
			}
		}
	}
	return Error;
}
//--------------------------------------------------------------
//|
//|AQ NFc 객체 생성
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::AQNFCManager(LPVOID lpThreadParameter, LPTSTR lic)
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
		return mp_AQNFCManager(lpThreadParameter, lic);
	return  AQErrorCode::Any_E_Resp;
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
	if(mp_AQNFCDestroy)
		mp_AQNFCDestroy();
}
//--------------------------------------------------------------
//|
//|AQ Device Instance 객체 가져오기
//|
//---------------------------------------------------------------
void* CAQdeviceCmd::getInstance()
{
	FARPROC pfn = NULL;
	if(mp_getInstance==NULL && bLoadModule)
	{
		if( m_module )
		{	
			mp_getInstance = (type_getInstance) GetProcAddressFunc(_T("getInstance"));
		}
	}
	if(mp_getInstance)
		return mp_getInstance();
	//DebugEditCall(_T("instance null"));
	return NULL;
}
//--------------------------------------------------------------
//|
//|인스턴스 객체 소멸
//|
//---------------------------------------------------------------
void CAQdeviceCmd::ReleaseInstance()
{
	if(mp_ReleaseInstance==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_ReleaseInstance = (type_ReleaseInstance) GetProcAddressFunc("ReleaseInstance");
		}
	}
	if(mp_ReleaseInstance)
		mp_ReleaseInstance();
}
//--------------------------------------------------------------
//|
//|NFC 초기화 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc)
{
	if(mp_initDevice==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_initDevice = (type_initDevice) GetProcAddressFunc("initDevice");
		}
	}
	if(mp_initDevice)
		return mp_initDevice(lpThreadParameter, _readfunc, _p2pfunc, _cardfunc);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|카드 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetFirstNFCCardModeSetting(AQPollingCardType::Enum cardmode)
{
	if(mp_SetFirstNFCCardModeSetting==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetFirstNFCCardModeSetting = (type_SetFirstNFCCardModeSetting) GetProcAddressFunc("SetFirstNFCCardModeSetting");
		}
	}
	if(mp_SetFirstNFCCardModeSetting)
		return mp_SetFirstNFCCardModeSetting(cardmode);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Reader 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetFirstNFCReaderModeSetting(AQPollingReaderType::Enum readermode)
{
	if(mp_SetFirstNFCReaderModeSetting==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetFirstNFCReaderModeSetting = (type_SetFirstNFCReaderModeSetting) GetProcAddressFunc("SetFirstNFCReaderModeSetting");
		}
	}
	if(mp_SetFirstNFCReaderModeSetting)
		return mp_SetFirstNFCReaderModeSetting(readermode);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Card 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetFirstNFCP2PModeSetting(AQPollingP2PType::Enum p2pmode)
{
	if(mp_SetFirstNFCP2PModeSetting==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetFirstNFCP2PModeSetting = (type_SetFirstNFCP2PModeSetting) GetProcAddressFunc("SetFirstNFCP2PModeSetting");
		}
	}
	if(mp_SetFirstNFCP2PModeSetting)
		return mp_SetFirstNFCP2PModeSetting(p2pmode);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|카드 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype)
{
	if(mp_SetNFCCardMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCCardMode = (type_SetNFCCardMode) GetProcAddressFunc("SetNFCCardMode");
		}
	}
	if(mp_SetNFCCardMode)
		return mp_SetNFCCardMode(_cardfunc, cardtype);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|리더 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte readermode)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|P2P 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	if(mp_SetNFCP2PMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCP2PMode = (type_SetNFCP2PMode) GetProcAddressFunc("SetNFCP2PMode");
		}
	}
	if(mp_SetNFCP2PMode)
		return mp_SetNFCP2PMode(_p2pfunc, p2ptype);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|디바이스 리셋 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::ModeReset_init()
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Polling ReStart
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::ModeReStart()
{
	if(mp_ModeReStart==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ModeReStart = (type_ModeReStart) GetProcAddressFunc("ModeReStart");
		}
	}
	if(mp_ModeReStart)
		return mp_ModeReStart();
	return  AQErrorCode::Any_E_Resp;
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
//NFC 함수
//--------------------------------------------------------------
//|
//|폴링 스타트 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::PollingStart(byte reader, byte p2p, byte card)
{
	if(mp_PollingStart==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_PollingStart = (type_PollingStart) GetProcAddressFunc("PollingStart");
		}
	}
	if(mp_PollingStart)
		return mp_PollingStart(reader, p2p, card);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|폴링 다시 스타트
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::PollingReStart()
{
	if(mp_PollingReStart==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_PollingReStart = (type_PollingReStart) GetProcAddressFunc("PollingReStart");
		}
	}
	if(mp_PollingReStart)
		return mp_PollingReStart();
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Polling Stop
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::PollingStop()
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Session close
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SESSIONClose()
{
	if(mp_SESSIONClose==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SESSIONClose = (type_SESSIONClose) GetProcAddressFunc("SESSIONClose");
		}
	}
	if(mp_SESSIONClose)
		return mp_SESSIONClose();
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|디바이스 버전 채크
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQDeviceVersion(byte* version, int& resplen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Get Firmware Version
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::GetFirmwareVersion(byte* version, int& resplen)
{
	if(mp_GetFirmwareVersion==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetFirmwareVersion = (type_GetFirmwareVersion) GetProcAddressFunc("GetFirmwareVersion");
		}
	}
	if(mp_GetFirmwareVersion)
		return mp_GetFirmwareVersion(version, resplen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Apdu cmdresp
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Ndef data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NDEFDataWrite(byte* Ndefdata, int len)
{
	if(mp_NDEFDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFDataWrite = (type_NDEFDataWrite) GetProcAddressFunc("NDEFDataWrite");
		}
	}
	if(mp_NDEFDataWrite)
		return mp_NDEFDataWrite(Ndefdata, len);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Ndef data Read
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NDEFDataRead(byte* respdata, int& resplen)
{
	if(mp_NDEFDataRead==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFDataRead = (type_NDEFDataRead) GetProcAddressFunc("NDEFDataRead");
		}
	}
	if(mp_NDEFDataRead)
		return mp_NDEFDataRead(respdata, resplen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|jewel
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|ISO15693 APDU Command
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|ISO 7816 Open
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816Open(byte samIndex)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|ISO 7816 Close
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816Close()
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|ISO 7816 APDU Command
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|P2p 구현 함수
//Ip1타입 P2p
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NFCIp1Send(byte mi, byte* _data, int len)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|P2p Receive
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NPPServer()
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|P2p Send
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NPPClient(byte* _data, int len)
{
	if(mp_NPPClient==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NPPClient = (type_NPPClient) GetProcAddressFunc("NPPClient");
		}
	}
	if(mp_NPPClient)
		return mp_NPPClient(_data, len);
	return  AQErrorCode::Any_E_Resp;
}
//Mifare
//--------------------------------------------------------------
//|
//|Mifare Data 인증 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Mifare Data Read 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Mifare Data Write 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Sam Count
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::GetSamCount(byte samIndex, int& _count)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Uri Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFUriParser(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFUriParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFUriParser = (type_NDEFUriParser) GetProcAddressFunc("NDEFUriParser");
		}
	}
	if(mp_NDEFUriParser)
		mp_NDEFUriParser(headertype, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Mifare Uri Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFMifareUriParser(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFMifareUriParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFMifareUriParser = (type_NDEFMifareUriParser) GetProcAddressFunc("NDEFMifareUriParser");
		}
	}
	if(mp_NDEFMifareUriParser)
		mp_NDEFMifareUriParser(uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Media Type "text/" Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFMediaTextParser(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFMediaTextParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFMediaTextParser = (type_NDEFMediaTextParser) GetProcAddressFunc("NDEFMediaTextParser");
		}
	}
	if(mp_NDEFMediaTextParser)
		mp_NDEFMediaTextParser(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Media Type "application/" Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFMediaApplicationParser(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFMediaApplicationParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFMediaApplicationParser = (type_NDEFMediaApplicationParser) GetProcAddressFunc("NDEFMediaApplicationParser");
		}
	}
	if(mp_NDEFMediaApplicationParser)
		mp_NDEFMediaApplicationParser(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Uri Type Ndef Data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveUriDataWrite(NfcHeader::Enum headertype, byte* Ndefdata, int len)
{
	if(mp_ActiveUriDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveUriDataWrite = (type_ActiveUriDataWrite) GetProcAddressFunc("ActiveUriDataWrite");
		}
	}
	if(mp_ActiveUriDataWrite)
		return mp_ActiveUriDataWrite(headertype, Ndefdata, len);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Uri Type Ndef Data Mifare Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Ndef Media data text/ Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveMediaTextDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Ndef Media data application/ Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveMediaApplicationDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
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
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|Ndef External data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveExternalDataWrite(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen)
{
	if(mp_ActiveExternalDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveExternalDataWrite = (type_ActiveExternalDataWrite) GetProcAddressFunc("ActiveExternalDataWrite");
		}
	}
	if(mp_ActiveExternalDataWrite)
		return mp_ActiveExternalDataWrite(headertype, tyep, typelen,  payload, payloadlen);
	return  AQErrorCode::Any_E_Resp;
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
		//DebugEditCall(_T("FARPROC NULL"));
	}
	return Farproc;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen)
{
	if(mp_CommandNFCData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_CommandNFCData = (type_CommandNFCData) GetProcAddressFunc("CommandNFCData");
		}
	}
	if(mp_CommandNFCData)
		return mp_CommandNFCData(strData, maxbuflen, NFCParsebuf, NFCParselen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::AQDeviceNFCData(char* strData, int maxbuflen)
{
	if(mp_AQDeviceNFCData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_AQDeviceNFCData = (type_AQDeviceNFCData) GetProcAddressFunc("AQDeviceNFCData");
		}
	}
	if(mp_AQDeviceNFCData)
		return mp_AQDeviceNFCData(strData, maxbuflen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen)
{
	if(mp_NFCDataParser==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NFCDataParser = (type_NFCDataParser) GetProcAddressFunc("NFCDataParser");
		}
	}
	if(mp_NFCDataParser)
		return mp_NFCDataParser(strData, strDatalen, parserpos, NFCParsebuf, NFCParselen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|카드 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetFirmwareUpdateMode(FIRMWAREUPDATEEVENTFUNC_ROUTINE _firmwareupdatefunc, char* filename, int filenamelen)
{
	if(mp_SetFirmwareUpdateMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetFirmwareUpdateMode = (type_SetFirmwareUpdateMode) GetProcAddressFunc("SetFirmwareUpdateMode");
		}
	}
	if(mp_SetFirmwareUpdateMode)
		return mp_SetFirmwareUpdateMode(_firmwareupdatefunc, filename, filenamelen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::LEDControl(LedFParam::Enum fparam, byte ms)
{
	if(mp_LEDControl==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_LEDControl = (type_LEDControl) GetProcAddressFunc("LEDControl");
		}
	}
	if(mp_LEDControl)
		return mp_LEDControl(fparam, ms);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::SOFTReset()
{
	if(mp_SOFTReset==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SOFTReset = (type_SOFTReset) GetProcAddressFunc("SOFTReset");
		}
	}
	if(mp_SOFTReset)
		return mp_SOFTReset();
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::SERIALNumberWrite(byte* number, int numberlen)
{
	if(mp_SERIALNumberWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SERIALNumberWrite = (type_SERIALNumberWrite) GetProcAddressFunc("SERIALNumberWrite");
		}
	}
	if(mp_SERIALNumberWrite)
		return mp_SERIALNumberWrite(number, numberlen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::SERIALNumberRead(byte* number, int& numberlen)
{
	if(mp_SERIALNumberRead==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SERIALNumberRead = (type_SERIALNumberRead) GetProcAddressFunc("SERIALNumberRead");
		}
	}
	if(mp_SERIALNumberRead)
		return mp_SERIALNumberRead(number, numberlen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQDeviceNFCDataCardWrite(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype)
{
	if(mp_AQDeviceNFCDataCardWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQDeviceNFCDataCardWrite = (type_AQDeviceNFCDataCardWrite) GetProcAddressFunc("AQDeviceNFCDataCardWrite");
		}
	}
	if(mp_AQDeviceNFCDataCardWrite)
		return mp_AQDeviceNFCDataCardWrite(strData, maxbuflen, _cardfunc, cardtype);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQDeviceNFCDataP2PWrite(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	if(mp_AQDeviceNFCDataP2PWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQDeviceNFCDataP2PWrite = (type_AQDeviceNFCDataP2PWrite) GetProcAddressFunc("AQDeviceNFCDataP2PWrite");
		}
	}
	if(mp_AQDeviceNFCDataP2PWrite)
		return mp_AQDeviceNFCDataP2PWrite(strData, maxbuflen, _p2pfunc, p2ptype);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQDeviceNFCDataP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	if(mp_AQDeviceNFCDataP2PServer==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQDeviceNFCDataP2PServer = (type_AQDeviceNFCDataP2PServer) GetProcAddressFunc("AQDeviceNFCDataP2PServer");
		}
	}
	if(mp_AQDeviceNFCDataP2PServer)
		return mp_AQDeviceNFCDataP2PServer(_p2pfunc, p2ptype);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNfcDelayP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay)
{
	if(mp_AQNfcDelayP2PServer==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNfcDelayP2PServer = (type_AQNfcDelayP2PServer) GetProcAddressFunc("AQNfcDelayP2PServer");
		}
	}
	if(mp_AQNfcDelayP2PServer)
		return mp_AQNfcDelayP2PServer(_p2pfunc, p2ptype, delay);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNfcDelayP2PClient(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay)
{
	if(mp_AQNfcDelayP2PClient==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNfcDelayP2PClient = (type_AQNfcDelayP2PClient) GetProcAddressFunc("AQNfcDelayP2PClient");
		}
	}
	if(mp_AQNfcDelayP2PClient)
		return mp_AQNfcDelayP2PClient(strData, maxbuflen, _p2pfunc, p2ptype, delay);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNfcDelayCard(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype, int delay)
{
	if(mp_AQNfcDelayCard==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNfcDelayCard = (type_AQNfcDelayCard) GetProcAddressFunc("AQNfcDelayCard");
		}
	}
	if(mp_AQNfcDelayCard)
		return mp_AQNfcDelayCard(strData, maxbuflen, _cardfunc, cardtype, delay);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNfcDelayReader(READEREVENTFUNC_ROUTINE _readerfunc, byte readertype, int delay)
{
	if(mp_AQNfcDelayReader==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNfcDelayReader = (type_AQNfcDelayReader) GetProcAddressFunc("AQNfcDelayReader");
		}
	}
	if(mp_AQNfcDelayReader)
		return mp_AQNfcDelayReader(_readerfunc, readertype, delay);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNfcDelayPollingStop(GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	if(mp_AQNfcDelayPollingStop==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNfcDelayPollingStop = (type_AQNfcDelayPollingStop) GetProcAddressFunc("AQNfcDelayPollingStop");
		}
	}
	if(mp_AQNfcDelayPollingStop)
		return mp_AQNfcDelayPollingStop(_genfunc, delay);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNFCDelayManager(LPVOID lpThreadParameter, GENERALEVENTFUNC_ROUTINE _genfunc, int delay, LPTSTR lic)
{
	if(mp_AQNFCDelayManager==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNFCDelayManager = (type_AQNFCDelayManager) GetProcAddressFunc("AQNFCDelayManager");
		}
	}
	if(mp_AQNFCDelayManager)
		return mp_AQNFCDelayManager(lpThreadParameter, _genfunc, delay, lic);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNfcDelayLed(char* strData, int maxbuflen, GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	if(mp_AQNfcDelayLed==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNfcDelayLed = (type_AQNfcDelayLed) GetProcAddressFunc("AQNfcDelayLed");
		}
	}
	if(mp_AQNfcDelayLed)
		return mp_AQNfcDelayLed(strData, maxbuflen, _genfunc, delay);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQNfcOpenState()
{
	if(mp_AQNfcOpenState==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQNfcOpenState = (type_AQNfcOpenState) GetProcAddressFunc("AQNfcOpenState");
		}
	}
	if(mp_AQNfcOpenState)
		return mp_AQNfcOpenState();
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::CreateAQNfcShared(LPVOID lpThreadParameter, SHAREDEVENTFUNC_ROUTINE _sharedfunc)
{
	if(mp_CreateAQNfcShared==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_CreateAQNfcShared = (type_CreateAQNfcShared) GetProcAddressFunc("CreateAQNfcShared");
		}
	}
	if(mp_CreateAQNfcShared)
		return mp_CreateAQNfcShared(lpThreadParameter, _sharedfunc);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ReleaseAQNfcShared()
{
	if(mp_ReleaseAQNfcShared==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ReleaseAQNfcShared = (type_ReleaseAQNfcShared) GetProcAddressFunc("ReleaseAQNfcShared");
		}
	}
	if(mp_ReleaseAQNfcShared)
		return mp_ReleaseAQNfcShared();
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::AQNfcOpenStateCmd(LPCTSTR dlllib)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_Resp;
	//AQ NFC DLL 객체 변수 초기화
	Release();
	//DLL 동적 로딩 부분
	if(dlllib && *dlllib)
	{
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
			if(bLoadModule)
			{
				Error = AQNfcOpenState();
			}
		}
	}
	return Error;
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::AQNfcSharedStateCmd(LPCTSTR dlllib, LPVOID lpThreadParameter, SHAREDEVENTFUNC_ROUTINE _sharedfunc)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_Resp;
	//AQ NFC DLL 객체 변수 초기화
	Release();
	//DLL 동적 로딩 부분
	if(dlllib && *dlllib)
	{
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
			if(bLoadModule)
			{
				Error = CreateAQNfcShared(lpThreadParameter, _sharedfunc);
			}
		}
	}
	return Error;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::SharedCommand(AQCmdKind::Enum cmd, byte* senddata, int senddatalen)
{
	if(mp_SharedCommand==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SharedCommand = (type_SharedCommand) GetProcAddressFunc("SharedCommand");
		}
	}
	if(mp_SharedCommand)
		return mp_SharedCommand(cmd, senddata, senddatalen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::SharedCommandResp(AQCmdKind::Enum cmd, byte* senddata, int senddatalen, byte* respdata, int& respdatalen)
{
	if(mp_SharedCommandResp==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SharedCommandResp = (type_SharedCommandResp) GetProcAddressFunc("SharedCommandResp");
		}
	}
	if(mp_SharedCommandResp)
		return mp_SharedCommandResp(cmd, senddata, senddatalen, respdata, respdatalen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816Openshared(byte samIndex)
{
	if(mp_ISO7816Openshared==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816Openshared = (type_ISO7816Openshared) GetProcAddressFunc("ISO7816Openshared");
		}
	}
	if(mp_ISO7816Openshared)
		return mp_ISO7816Openshared(samIndex);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816CmdRespShared(byte* cmddata, int len, byte* respdata, int& resplen)
{
	if(mp_ISO7816CmdRespShared==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816CmdRespShared = (type_ISO7816CmdRespShared) GetProcAddressFunc("ISO7816CmdRespShared");
		}
	}
	if(mp_ISO7816CmdRespShared)
		return mp_ISO7816CmdRespShared(cmddata, len, respdata, resplen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816CloseShared()
{
	if(mp_ISO7816CloseShared==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816CloseShared = (type_ISO7816CloseShared) GetProcAddressFunc("ISO7816CloseShared");
		}
	}
	if(mp_ISO7816CloseShared)
		return mp_ISO7816CloseShared();
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::GetWebLicenseSend32Data(byte samNum, byte* _resp, int& _resplen)
{
	if(mp_GetWebLicenseSend32Data==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetWebLicenseSend32Data = (type_GetWebLicenseSend32Data) GetProcAddressFunc("GetWebLicenseSend32Data");
		}
	}
	if(mp_GetWebLicenseSend32Data)
		return mp_GetWebLicenseSend32Data(samNum, _resp, _resplen);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::GetWebLicenseSend16Data(byte* _data, int _len)
{
	if(mp_GetWebLicenseSend16Data==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetWebLicenseSend16Data = (type_GetWebLicenseSend16Data) GetProcAddressFunc("GetWebLicenseSend16Data");
		}
	}
	if(mp_GetWebLicenseSend16Data)
		return mp_GetWebLicenseSend16Data(_data, _len);
	return  AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CAQdeviceCmd::DebugEditCall(CString str)
{
#if DEBUGVIEWER
#ifdef WM_COMMANDDEBUGSTRING
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(), len);
	PostMessage(hWndp, WM_COMMANDDEBUGSTRING,0,(LPARAM)data);
#endif //#ifdef WM_COMMANDDEBUGSTRING
#endif//DEBUGVIEWER
}