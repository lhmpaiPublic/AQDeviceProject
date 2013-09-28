
#include "stdAfx.h"
#include <tchar.h>
#define  MAX_REGDATA 4096
#define  MAX_REGDATABIG 65536

#define  RESP_WAITTIMEOUT 1000
#define  RESPOPEN_WAITTIMEOUT 20000
#define  RESPSTOP_WAITTIMEOUT 10000
#define  SOFTRESET_WAITTIMEOUT 2000
#define  FWUpdatePolling_WAITTIMEOUT 5000
#define  RESP7816CMD_WAITTIMEOUT 5000
//Shared Command Event 
#define  SHAREDCMDRESP_WAITTIMEOUT 3000
//Loop 체크 출력 타임 설정
#define SDKCHECKTIME 60000
//레지스트리 출력 타임 설정
#define REGWRITECHECKTIME 60000
//Serial Data 받을 크기
#define SERIALMAXDATA 256

//
#define ZIPROOT _T("AQLogZip")
//
#define NFCAQFORMATTING _T("NFCParser.dll")

//공유 메모리 정의
#pragma  data_seg("SHAREDATA")
//
AQErrorCode::Enum CDeviceCmd::shOpenState=AQErrorCode::Any_E_Resp;
//받기 위한 메모리 공유
byte CDeviceCmd::sharedrevccmd[MAX_COMMANDDATA]={0,};
//Shared Call Cmd
SharedCmdCall::Enum CDeviceCmd::SharedCmd=SharedCmdCall::none;
//보내기 위한 메모리
byte CDeviceCmd::sharedsendcmd[MAX_COMMANDDATA]={0,};
#pragma data_seg()
#pragma comment(linker,"/SECTION:SHAREDATA,RWS")

//싱글턴 객체
CDeviceCmd* CDeviceCmd::AQdeviceSingle=NULL;
CAQNFCParser* CDeviceCmd::AQNDEFParserSingle=NULL;
//
TCHAR CDeviceCmd::ExternModuleName[MAX_PATH]={0,};
CDeviceCmd* CDeviceCmd::getInstance()
{
	if(AQdeviceSingle==NULL)
	{
		AQdeviceSingle=new CDeviceCmd();
		if(AQdeviceSingle)
		{
			AQNDEFParserSingle = &AQdeviceSingle->AQNDEFParser;
		}
	}
	return AQdeviceSingle;
}
CAQNFCParser* CDeviceCmd::getParser()
{
	return AQNDEFParserSingle;
}
void CDeviceCmd::ReleaseInstance()
{
	if(AQdeviceSingle!=NULL)
	{
		delete AQdeviceSingle; AQdeviceSingle=NULL;
	}
}
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDeviceCmd::CDeviceCmd(void):
OpenState(AQErrorCode::Any_E_Resp),
nfcopenfd(0x00),
RespFuncFlag(AQCmdKind::None),
RecvFuncFlag(AQCmdKind::None),
NfcReceivelen(0),
bISO7816Open(FALSE),
PollingMode(AQPollingEventMode::PollingEventType_None),
readfunc(NULL),
p2pfunc(NULL),
cardfunc(NULL),
lpEventTaget(NULL),
RespFirmUpdateFlag(FWUpdateCmdEvent::None),
recvFirmUpdateFlag(FWUpdateCmdEvent::None),
firmwareupdatefunc(NULL)
,ReadyState(FWUpdateCmdEvent::None)
,nfcserial(NULL)
,nfcdelaydata(NULL)
,AQSDKLogFileName(_T(""))
,m_eventsec(NULL)
,m_serialsec(NULL)
,m_commandsec(NULL)
,hsharedMutex(NULL)
,ZipNamebackup(_T(""))
,Ledflickering(0)
,bLedSet(FALSE)
,checktime(0)
,RegWriteCheckTime(0)
{
	//타임 공유
	GetLocalTime(&oleTime);
	CString RegWritetime=_T("");
	RegWritetime.Format(_T("%d"), (oleTime.wHour*3600) + (oleTime.wMinute*60) + oleTime.wSecond);
	CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("RegTime"), RegWritetime);
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDeviceCmd::~CDeviceCmd(void)
{
	Release();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::Release(void)
{
	PollingStop();
	if(OpenState==AQErrorCode::Any_Ok)
	{
		NFCClose(); 
	}
	if(NfcThread.IsRunning())
	{
		NfcThread.Release();
	}
	if(CmdEventThread.IsRunning())
	{
		CmdEventThread.Release();
	}
	EventCriticalSectionTerm();
	CommandCriticalSectionTerm(); 
	SerialCriticalSectionTerm();
	RespFuncFlag=AQCmdKind::None;
	RecvFuncFlag=AQCmdKind::None;
	//컴포트 닫기
	if (nfcserial!=NULL)
	{
		// ------------------
		nfcserial->disconnect();

		// ------------------
		delete nfcserial;
		nfcserial = NULL;
//==========//공유 값 삭제//===========================//
		shOpenState = AQErrorCode::Any_E_Resp;
//======================================================//
	}
	if(lpSharedEventTaget)
	{
		ReleaseAQNfcShared();
	}
#ifdef _LOGFILE
	if(DebugWriteThread.IsRunning())
	{
		DebugWriteThread.Release();
	}
#endif
}
//--------------------------------------------------------------
//|
//|NFC 기능 생성 메니저
//|
//---------------------------------------------------------------
#ifdef _DATALICENSECHECK
#define AQLICENSEMODULE _T("liccheck.dll")
typedef int (*type_VerifyLicFile)(char* );
type_VerifyLicFile mp_VerifyLicFile;
#endif //_DATALICENSECHECK
AQErrorCode::Enum CDeviceCmd::initAQNFC(LPVOID lpThreadParameter, LPTSTR lic)
{
	AQErrorCode::Enum ErrorCode = AQErrorCode::Any_E_Resp;
#ifdef _DATALICENSECHECK
	BOOL bLicenseOk = FALSE;
	TCHAR AQLicensePath[MAX_PATH]={0,};
	_tcscpy_s(AQLicensePath, MAX_PATH, ExternModuleName);
	TCHAR* p = _tcsrchr(&AQLicensePath[0], '\\');
	_tcscpy_s(p+1, _tcslen(AQLICENSEMODULE)+1, AQLICENSEMODULE);
	HMODULE m_module = ::LoadLibrary(AQLicensePath);
	if(m_module) 
	{
		mp_VerifyLicFile =(type_VerifyLicFile) ::GetProcAddress(m_module,_T("VerifyLicFile"));
		int licensecheck = mp_VerifyLicFile(lic);
		if(licensecheck == 0)
		{
			bLicenseOk=TRUE;
		}
	}
	if(bLicenseOk==FALSE)
	{
		ErrorCode = AQErrorCode::Any_E_SamLicense;
		return ErrorCode;
	}
#endif //_DATALICENSECHECK
	if(OpenState==AQErrorCode::Any_Ok)
	{
		GAFileStream::DebugWriteFile("NFC Open State!!");
		return OpenState;
	}
	TCHAR AQNFCParserModulePath[MAX_PATH]={0,};
	_tcscpy_s(AQNFCParserModulePath, MAX_PATH, ExternModuleName);
	TCHAR* point = _tcsrchr(&AQNFCParserModulePath[0], '\\');
	_tcscpy_s(point+1, _tcslen(NFCAQFORMATTING)+1, NFCAQFORMATTING);
	if(AQNDEFParser.initAQNFCParser((HWND)lpThreadParameter, AQNFCParserModulePath)==FALSE)
	{
		GAFileStream::DebugWriteFile(_T("NFC Parser Load Error!!"));
		return ErrorCode;
	}
	//시리얼포트 생성
	nfcserial = new Tserial_event();
	if (nfcserial!=NULL)
	{
		//
		nfcserial->setManager(SerialEventManager);
		nfcserial->owner = (void *) this;

		lpEventTaget=lpThreadParameter;
		//AQ 모듈 Read 버퍼 데이터 읽기 버퍼
		memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
		NfcReceivelen=0;
		//Read 데이터를 파싱처리한 버퍼(command, event, firmware 분리)
		memset(&RespData[0], NULL, MAX_COMMANDDATA);
		Resplen=0;
		//에러 출력 데이터 버퍼
		memset(&RespErrorData[0], NULL, MAX_COMMANDDATA);
		RespErrorlen=0;
		//COM 포트 레지스트리 검색
		vector<CString> valueString;
		GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
		ActiveComPort="";
		//스래드 작동
		NfcThread.Create(ThreadProcess, (LPVOID)this);
		//이벤트 동기화
		EventCriticalSectionInit(); 
		//
		SerialCriticalSectionInit();
		//
		CommandCriticalSectionInit();
		CmdEventThread.Create(EventThreadProcess, (LPVOID)this);
		RespEvent.Create();
		EventRespEvent.Create();

		//Event 공유 메모리 동기화 객체
		SharedEventMutexInit();
		//Cmd 공유 메모리 동기화 객체
		SharedCmdMutexInit(); 
#ifdef _LOGFILE
		//디버그 출력 스래드
		DebugWriteThread.Create(DebugWriteProcess, (LPVOID)this);
		memset(DebugFolderPath, 0, MAX_PATH);
		_tcscpy_s(DebugFolderPath, MAX_PATH, ExternModuleName);
		TCHAR* point = _tcsrchr(&DebugFolderPath[0], '\\');
		_tcscpy_s(point+1, _tcslen(AQSDKDEBUGFOLDER)+1, AQSDKDEBUGFOLDER);
		GAFileStream::FolderMake(DebugFolderPath);
		DebugCriticalSectionInit();
#endif //
		TCHAR AQModulePath[MAX_PATH]={0,};
		_tcscpy_s(AQModulePath, MAX_PATH, ExternModuleName);
		CString strPVer;
		CString ver;
		GAFileStream::GetProductVersion(AQModulePath, ver);
		strPVer.Format(_T("SDKVersion:%s"), ver);
		EventLogFunc(strPVer);
		for (int i = (int) valueString.size()-1; i >=0; i--)
		{
			//시리얼 통신
			CString comport = valueString[i];
			int erreur = nfcserial->connect(comport.GetBuffer(0), 115200, SERIAL_PARITY_NONE, 8, true);
			if (!erreur)
			{
				// Serial Port 저장
				ActiveComPort=valueString[i];
				//NFC Open
				ErrorCode=NFCOpen();
				if(ErrorCode==AQErrorCode::Any_Ok)
				{
					break;
				}
				else if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
				{
					ErrorCode = AQErrorCode::Any_E_FWUpdateReady;
					break;
				}
			}
		}
	}
	return ErrorCode;
}
/* ======================================================== */
/* ===============  OnCharArrival     ===================== */
/* ======================================================== */
void CDeviceCmd::SerialEventManager(uint32 object, uint32 event)
{
	Tserial_event *com;
	CDeviceCmd *_object;

	com = (Tserial_event *) object;
	if (com!=0)
	{
		_object = (CDeviceCmd *) com->owner;
		if (_object!=NULL)
			_object->SerialCallback(object, event);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::SerialCallback(uint32 object, uint32 event)
{
	byte *buffer;
	int   size;
	Tserial_event *com;

	com = (Tserial_event *) object;
	if (com!=0)
	{
		switch(event)
		{
		case  SERIAL_CONNECTED  :

			break;
		case  SERIAL_DISCONNECTED  :

			break;
		case  SERIAL_DATA_SENT  :

			break;
		case  SERIAL_RING       :

			break;
		case  SERIAL_CD_ON      :

			break;
		case  SERIAL_CD_OFF     :

			break;
		case  SERIAL_DATA_ARRIVAL  :
			{
				size   = com->getDataInSize();
				buffer =(byte*) com->getDataInBuffer();

				SerialCriticalSectionLock();
				memcpy(&NfcReceiveData[NfcReceivelen], buffer, size);
				NfcReceivelen+=size;
				SerialCriticalSectionUnlock(); 
				com->dataHasBeenRead();
			}
			break;
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype)
{
	if(bISO7816Open)
	{
#ifdef _STRINGLOG
		ModeLogFunc("Open 7816 Command");
#endif //_STRINGLOG
		return AQErrorCode::Any_E_Iso7816Open;
	}
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _STRINGLOG
		ModeLogFunc("FW Update");
#endif //_STRINGLOG
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		return stop;
	}

	//Card 콜백함수
	cardfunc=_cardfunc;
	readfunc=NULL;
	p2pfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(AQPollingReaderType::Reader_None, AQPollingP2PType::P2P_None,	cardtype);
	//카드 NDEF 데이터를 바꿔야 하기 때문에 넘버가 틀릴 때 Card에 Write 하도록 구성(스래드 안에서 감지)
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Card;
#ifdef _STRINGLOG
		ModeLogFunc("Card Mode");
#endif //_STRINGLOG
		return ErrorCode;
	}
#ifdef _LOGFILE
	ModeLogFunc("Card Mode Error");
#endif
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte readermode)
{
	if(bISO7816Open)
	{
#ifdef _STRINGLOG
		ModeLogFunc("Open 7816 Command");
#endif //_STRINGLOG
		return AQErrorCode::Any_E_Iso7816Open;
	}
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _STRINGLOG
		ModeLogFunc("FW Update");
#endif //_STRINGLOG
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		return stop;
	}

	//Reader 콜백함수
	readfunc=_readfunc;
	p2pfunc=NULL;
	cardfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(readermode, AQPollingP2PType::P2P_None,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Reader;
#ifdef _STRINGLOG
		ModeLogFunc("Reader Mode");
#endif //_STRINGLOG
		return ErrorCode;
	}
#ifdef _LOGFILE
	ModeLogFunc("Reader Mode Error");
#endif
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	if(bISO7816Open)
	{
#ifdef _STRINGLOG
		ModeLogFunc("Open 7816 Command");
#endif //_STRINGLOG
		return AQErrorCode::Any_E_Iso7816Open;
	}
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _STRINGLOG
		ModeLogFunc("FW Update");
#endif //_STRINGLOG
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		return stop;
	}

	//P2p 콜백 함수
	p2pfunc=_p2pfunc;
	readfunc=NULL;
	cardfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(AQPollingReaderType::Reader_None, p2ptype,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_P2p;
#ifdef _STRINGLOG
		ModeLogFunc("P2P Mode");
#endif //_STRINGLOG
		return ErrorCode;
	}
#ifdef _LOGFILE
	ModeLogFunc("P2P Mode Error");
#endif
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceVersion(byte* version, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Verson
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::ReadReaderVersion, data, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>AQDeviceVersion");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화 시작
	CommandCriticalSectionLock(); 
	nfcserial->sendData(&CommandData[0], CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::ReadReaderVersion;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::ReadReaderVersion)
	{
		RespFuncFlag=AQCmdKind::None;
		resplen=0;
		if(RespData[0]<='9')
		{
			memset(&version[0], 0, resplen);
			//펌웨어버전 저장 버퍼
			memset(&Moduleversion[0], NULL, MAX_FIRMWAREVERSION);
			Moduleversionlen = 0;
			memcpy(&version[0], &RespData[0], Resplen);
			memcpy(&Moduleversion[0], &RespData[0], Resplen);
			resplen=Resplen;
			Moduleversionlen = Resplen;
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("FirmwareVersion"), (char*)Moduleversion);
		}
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetFirmwareVersion(byte* version, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(Moduleversionlen > 0)
	{
#ifdef _STRINGLOG
		CommandStringFunc("@CMDNAME>>GetFirmwareVersion");
#endif //_STRINGLOG
		memset(&version[0], 0, resplen);
		memcpy(&version[0], &Moduleversion[0], Moduleversionlen);
		resplen=Moduleversionlen;
		return AQErrorCode::Any_Ok;
	}
	return AQDeviceVersion(version, resplen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQAuthSamInit(byte* SamAuth, int& SamAuthlen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//AQ Sam Init
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::AqSamInit, data, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>AQAuthSamInit");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(&CommandData[0], CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::AqSamInit;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::AqSamInit)
	{
		RespFuncFlag=AQCmdKind::None;
		memset(&SamAuth[0], 0, SamAuthlen);
		memcpy(&SamAuth[0], &RespData[0], Resplen);
		SamAuthlen=Resplen;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	//Sam Verify
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::AqSamVerify, Authdata, Authlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>AQAuthVerify");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::AqSamVerify;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::AqSamVerify)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCOpen()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Open
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcOpen, data, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NFCOpen");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(&CommandData[0], CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NfcOpen;
	BOOL bTimeOut = RespEvent.WaitForEvent(RESPOPEN_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NfcOpen)
	{
		// 오픈 fd 값 저장
		nfcopenfd = RespData[0];
		RespFuncFlag=AQCmdKind::None;
		OpenState = RespErrorCode;
		//공유 변수
		shOpenState = RespErrorCode;
		//버전 호출
		byte v[MAX_COMMANDDATA]={0,};
		int vlen = 0;
		AQDeviceVersion(v, vlen);
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCClose()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//NFC Close
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Close
	data[0]=nfcopenfd;
	//Open Not State
	OpenState = AQErrorCode::Any_E_Resp;
	//공유 변수
	shOpenState = AQErrorCode::Any_E_Resp;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcClose, data, 1, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NFCClose");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(&CommandData[0], CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NfcClose;
	BOOL bTimeOut = RespEvent.WaitForEvent(RESPSTOP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NfcClose)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte senddata[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	int sendcmdlen=0;
	switch(PollingMode)
	{
	case AQPollingEventMode::PollingEventType_Reader:
		{
			switch (param)
			{
			case SetParameterCmdType::setparametercmdreader_typea_dataratemax: break;
			case SetParameterCmdType::setparametercmdreader_typeb_afi: break;
			case SetParameterCmdType::setparametercmdreader_typeb_higherlayerdata: break;
			case SetParameterCmdType::setparametercmdreader_relica_polreqsyscode: break;
			}
			//readermode 값
			senddata[sendcmdlen++]=0x01;
			senddata[sendcmdlen++]=(param>>8)&0xFF;
			senddata[sendcmdlen++]=param&0xFF;	
			//data
			memcpy(&senddata[sendcmdlen], data, datalen);
			sendcmdlen+=datalen;
		}
		break;
	case AQPollingEventMode::PollingEventType_Card:
		{
			switch (param)
			{
			case SetParameterCmdType::setparametercmdcard_sak: break;
			case SetParameterCmdType::setparametercmdcard_atqa: break;
			case SetParameterCmdType::setparametercmdcard_applicationdata: break;
			}
			//cardmode 값
			senddata[sendcmdlen++]=0x04;
			senddata[sendcmdlen++]=(param>>8)&0xFF;
			senddata[sendcmdlen++]=param&0xFF;	
			//data
			memcpy(&senddata[sendcmdlen], data, datalen);
			sendcmdlen+=datalen;
		}
		break;
	case AQPollingEventMode::PollingEventType_P2p:
		{
			return AQErrorCode::Any_E_Resp;
		}
		break;
	default:return AQErrorCode::Any_E_Resp;
	}
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SetParameter, senddata, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	//CommandStringFunc("@CMDNAME>>SetParameter");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::SetParameter;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::SetParameter)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte senddata[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	int sendcmdlen=0;
	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;
	switch(PollingMode)
	{
	case AQPollingEventMode::PollingEventType_Reader:
		{
			switch (param)
			{
			case GetParameterCmdType::getparametercmdreader_typea_dataratemax: break;
			case GetParameterCmdType::getparametercmdreader_typea_uid: break;
			case GetParameterCmdType::getparametercmdreader_typea_sak: break;
			case GetParameterCmdType::getparametercmdreader_typea_atqa: break;
			case GetParameterCmdType::getparametercmdreader_typea_aplicationdata: break;
			case GetParameterCmdType::getparametercmdreader_typea_fwisfgt: break;
			case GetParameterCmdType::getparametercmdreader_typeb_pup: break;
			case GetParameterCmdType::getparametercmdreader_typeb_applicationdata: break;
			case GetParameterCmdType::getparametercmdreader_typeb_higherlayerdata: break;
			case GetParameterCmdType::getparametercmdreader_pelica_systemcode: break;
			case GetParameterCmdType::getparametercmdreader_pelica_polreqsyscode: break;
			case GetParameterCmdType::getparametercmdreader_pelica_currentidm: break;
			case GetParameterCmdType::getparametercmdreader_pelica_currentpmm: break;
			}
			//readermode 값
			senddata[sendcmdlen++]=0x01;
			senddata[sendcmdlen++]=(param>>8)&0xFF;
			senddata[sendcmdlen++]=param&0xFF;			
		}
		break;
	case AQPollingEventMode::PollingEventType_Card:
		{
			return AQErrorCode::Any_E_Resp;
		}
		break;
	case AQPollingEventMode::PollingEventType_P2p:
		{
			return AQErrorCode::Any_E_Resp;
		}
		break;
	default:return AQErrorCode::Any_E_Resp;
	}
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::GetParameter, senddata, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>GetParameter");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::GetParameter;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::GetParameter)
	{
		resplen=Resplen-sendcmdlen;
		memcpy(&respdata[0], &RespData[sendcmdlen], resplen);		
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816Open(byte samIndex)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//ISO7816 Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//SAM INDEX
	memcpy(&data[0], &samIndex, sendcmdlen);
	//NFC Open
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816Open, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>ISO7816Open");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(&CommandData[0], CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::Iso7816Open;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::Iso7816Open)
	{
		// 오픈 fd 값 저장
		memcpy(&Iso7816Opendata[0], &RespData[0], 2);
		bISO7816Open=TRUE;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}

// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816Close()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(bISO7816Open)
	{
		//
		byte data[MAX_COMMANDDATA];
		byte CommandData[MAX_COMMANDDATA];
		int  CommandDatalen=MAX_COMMANDDATA;

		int sendcmdlen = 1;
		//fd
		memcpy(&data[0], &Iso7816Opendata[0], sendcmdlen);

		makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816Close, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
		CommandStringFunc("@CMDNAME>>ISO7816Close");
#endif //_STRINGLOG
#ifdef _LOGFILE
		CString strtime=_T("");
		strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
		CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
		//NFC Data 동기화
		CommandCriticalSectionLock(); 
		nfcserial->sendData(&CommandData[0], CommandDatalen);
		//대기
		RecvFuncFlag=AQCmdKind::Iso7816Close;
		RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
		RecvFuncFlag=AQCmdKind::None;
		//NFC Data 동기화 끝
		CommandCriticalSectionUnlock(); 
		if(RespFuncFlag==AQCmdKind::Iso7816Close)
		{
			bISO7816Open=FALSE;
			RespFuncFlag=AQCmdKind::None;
			return RespErrorCode;
		}
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 type을 저장 후 스타트(PollingReStart 호출 시 사용)
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingSettingStart(byte reader, byte p2p, byte card)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	PollingStartCommand[0]=reader;
	PollingStartCommand[1]=p2p;
	PollingStartCommand[2]=card;
	PollingStartCommand[3]=0;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	ModeSettingAreaLogFunc();
#endif //
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif //_STRINGLOG
#ifdef _STRINGLOG
	switch(reader)
	{
	case AQPollingReaderType::Reader_TypeA:ModeLogFunc("Mode Type : Reader TypeA");
		break;
	case AQPollingReaderType::Reader_TypeB:ModeLogFunc("Mode Type : Reader TypeB");
		break;
	case AQPollingReaderType::Reader_Felica212:ModeLogFunc("Mode Type : Reader Felica212");
		break;
	case AQPollingReaderType::Reader_Felica424:ModeLogFunc("Mode Type : Reader Felica424");
		break;
	case AQPollingReaderType::Reader_Iso15693:ModeLogFunc("Mode Type : Reader Iso15693");
		break;
	}
	switch(p2p)
	{
	case AQPollingP2PType::P2P_106Kpassive:ModeLogFunc("Mode Type : P2P 106Kpassive");
		break;
	case AQPollingP2PType::P2P_212Kpassive:ModeLogFunc("Mode Type : P2P 212Kpassive");
		break;
	case AQPollingP2PType::P2P_424Kpassive:ModeLogFunc("Mode Type : P2P 424Kpassive");
		break;
	case AQPollingP2PType::P2P_106Kactive:ModeLogFunc("Mode Type : P2P 106Kactive");
		break;
	case AQPollingP2PType::P2P_212Kactive:ModeLogFunc("Mode Type : P2P 212Kactive");
		break;
	case AQPollingP2PType::P2P_424Kactive:ModeLogFunc("Mode Type : P2P 424Kactive");
		break;
	}
	switch(card)
	{
	case AQPollingCardType::Card_Hostcard:ModeLogFunc("Mode Type : Card Hostcard");
		break;
	case AQPollingCardType::Card_Swpcard:ModeLogFunc("Mode Type : Card Swpcard");
		break;
	case AQPollingCardType::Card_Wicard:ModeLogFunc("Mode Type : Card Wicard");
		break;
	}
#endif //_STRINGLOG
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStart;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		if(RespErrorCode==AQErrorCode::Any_Ok)
		{
// 			//Led 설정
// 			char ledset[3]={0,};
// 			ledset[0]=(char)LedFParam::ledfparam_blink;
// 			ledset[1]=(char)Ledflickering;
// 			AQNfcDelayLed(ledset, 2, NULL, 10);
			bLedSet = TRUE;
			LEDControl(LedFParam::ledfparam_blink, Ledflickering);
		}
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 타입 저장 안함
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingStart(byte reader, byte p2p, byte card)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte StartCommand[POLLINGSTARTLEN+1];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	StartCommand[0]=reader;
	StartCommand[1]=p2p;
	StartCommand[2]=card;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, StartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	ModeSettingAreaLogFunc();
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif //
#ifdef _STRINGLOG
	switch(reader)
	{
	case AQPollingReaderType::Reader_TypeA:ModeLogFunc("Reader TypeA");
		break;
	case AQPollingReaderType::Reader_TypeB:ModeLogFunc("Reader TypeB");
		break;
	case AQPollingReaderType::Reader_Felica212:ModeLogFunc("Reader Felica212");
		break;
	case AQPollingReaderType::Reader_Felica424:ModeLogFunc("Reader Felica424");
		break;
	case AQPollingReaderType::Reader_Iso15693:ModeLogFunc("Reader Iso15693");
		break;
	}
	switch(p2p)
	{
	case AQPollingP2PType::P2P_106Kpassive:ModeLogFunc("P2P 106Kpassive");
		break;
	case AQPollingP2PType::P2P_212Kpassive:ModeLogFunc("P2P 212Kpassive");
		break;
	case AQPollingP2PType::P2P_424Kpassive:ModeLogFunc("P2P 424Kpassive");
		break;
	case AQPollingP2PType::P2P_106Kactive:ModeLogFunc("P2P 106Kactive");
		break;
	case AQPollingP2PType::P2P_212Kactive:ModeLogFunc("P2P 212Kactive");
		break;
	case AQPollingP2PType::P2P_424Kactive:ModeLogFunc("P2P 424Kactive");
		break;
	}
	switch(card)
	{
	case AQPollingCardType::Card_Hostcard:ModeLogFunc("Card Hostcard");
		break;
	case AQPollingCardType::Card_Swpcard:ModeLogFunc("Card Swpcard");
		break;
	case AQPollingCardType::Card_Wicard:ModeLogFunc("Card Wicard");
		break;
	}
#endif //_STRINGLOG
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStart;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		if(RespErrorCode==AQErrorCode::Any_Ok)
		{
// 			//Led 설정
// 			char ledset[3]={0,};
// 			ledset[0]=(char)LedFParam::ledfparam_blink;
// 			ledset[1]=(char)Ledflickering;
// 			AQNfcDelayLed(ledset, 2, NULL, 10);
			bLedSet = TRUE;
			LEDControl(LedFParam::ledfparam_blink, Ledflickering);
		}
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingReStart()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	ModeSettingAreaLogFunc();
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif //
#ifdef _STRINGLOG
	switch(PollingStartCommand[0])
	{
	case AQPollingReaderType::Reader_TypeA:ModeLogFunc("Reader TypeA");
		break;
	case AQPollingReaderType::Reader_TypeB:ModeLogFunc("Reader TypeB");
		break;
	case AQPollingReaderType::Reader_Felica212:ModeLogFunc("Reader Felica212");
		break;
	case AQPollingReaderType::Reader_Felica424:ModeLogFunc("Reader Felica424");
		break;
	case AQPollingReaderType::Reader_Iso15693:ModeLogFunc("Reader Iso15693");
		break;
	}
	switch(PollingStartCommand[1])
	{
	case AQPollingP2PType::P2P_106Kpassive:ModeLogFunc("P2P 106Kpassive");
		break;
	case AQPollingP2PType::P2P_212Kpassive:ModeLogFunc("P2P 212Kpassive");
		break;
	case AQPollingP2PType::P2P_424Kpassive:ModeLogFunc("P2P 424Kpassive");
		break;
	case AQPollingP2PType::P2P_106Kactive:ModeLogFunc("P2P 106Kactive");
		break;
	case AQPollingP2PType::P2P_212Kactive:ModeLogFunc("P2P 212Kactive");
		break;
	case AQPollingP2PType::P2P_424Kactive:ModeLogFunc("P2P 424Kactive");
		break;
	}
	switch(PollingStartCommand[2])
	{
	case AQPollingCardType::Card_Hostcard:ModeLogFunc("Card Hostcard");
		break;
	case AQPollingCardType::Card_Swpcard:ModeLogFunc("Card Swpcard");
		break;
	case AQPollingCardType::Card_Wicard:ModeLogFunc("Card Wicard");
		break;
	}
#endif //_STRINGLOG
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStart;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		if(RespErrorCode==AQErrorCode::Any_Ok)
		{
// 			//Led 설정
// 			char ledset[3]={0,};
// 			ledset[0]=(char)LedFParam::ledfparam_blink;
// 			ledset[1]=(char)Ledflickering;
// 			AQNfcDelayLed(ledset, 2, NULL, 10);
			bLedSet = TRUE;
			LEDControl(LedFParam::ledfparam_blink, Ledflickering);
		}
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingStop()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	//NFC Data 동기화
	if(PollingMode==AQPollingEventMode::PollingEventType_None || RecvFuncFlag==AQCmdKind::PollingLoopStop)
	{
		return AQErrorCode::Any_Ok;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStop, data, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>PollingStop");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStop;
	RespEvent.WaitForEvent(RESPSTOP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	//PollingMode=AQPollingEventMode::PollingEventType_None;
	if(RespFuncFlag==AQCmdKind::PollingLoopStop)
	{
		RespFuncFlag=AQCmdKind::None;
		if(RespErrorCode==AQErrorCode::Any_Ok)
		{
			PollingMode=AQPollingEventMode::PollingEventType_None;
			//Led 설정
			if(bLedSet == TRUE)
			{
				bLedSet=FALSE;
				LEDControl(LedFParam::ledfparam_off, 0);
			}
#ifdef _STRINGLOG
			ModeStopAreaLogFunc();
#endif
		}
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SESSIONClose()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SessionClose, data, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>SESSIONClose");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::SessionClose;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::SessionClose)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FELICACmdResp(FelicaCmdType::Enum _cmdtype, byte* _data, int len, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[0], &_cmdtype, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::FelicaCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>FELICACmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::FelicaCmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::FelicaCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcApduCmdResp, Apdudata, len, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NfcApduCommand");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif	
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NfcApduCmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NfcApduCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//
AQErrorCode::Enum CDeviceCmd::GetNfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
	if(NfcApduCommand(Apdudata, len, respdata, resplen)==AQErrorCode::Any_Ok)
	{
		CString str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
		CString str61 = str9000.Right(4);
		if(str61.Left(2).Compare(_T("61"))==0)
		{
			byte sendData[MAX_COMMANDDATA];
			int  sendDatalen=MAX_COMMANDDATA;
			CString resp61Str =  _T("00C00000");
			sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
			if(NfcApduCommand(sendData, sendDatalen, respdata, resplen)==AQErrorCode::Any_Ok)
			{
				str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
			}
		}
		ModeLogFunc(str9000);
		if(str9000.Right(4).Compare(_T("9000"))==0)
		{
			return AQErrorCode::Any_Ok;
		}
	}
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[0], &_cmd, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::JewelTopazCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>JEWELTOPAZCmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::JewelTopazCmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::JewelTopazCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[0], &_cmd, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &payload[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso15693CmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>ISO15693CmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::Iso15693CmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::Iso15693CmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(bISO7816Open==FALSE)
	{
		ModeLogFunc("ISO7816 Not Open");
		return AQErrorCode::Any_E_Resp;
	}

	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &Iso7816Opendata[1], sendcmdlen);
	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &cmddata[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816ApduCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>ISO7816CmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::Iso7816ApduCmdResp;
	RespEvent.WaitForEvent(RESP7816CMD_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::Iso7816ApduCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//
AQErrorCode::Enum CDeviceCmd::GetISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	if(ISO7816CmdResp(cmddata, len, respdata, resplen)==AQErrorCode::Any_Ok)
	{
		CString str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
		CString str61 = str9000.Right(4);
		if(str61.Left(2).Compare(_T("61"))==0)
		{
			byte sendData[MAX_COMMANDDATA];
			int  sendDatalen=MAX_COMMANDDATA;
			CString resp61Str =  _T("00C00000");
			sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
			if(NfcApduCommand(sendData, sendDatalen, respdata, resplen)==AQErrorCode::Any_Ok)
			{
				str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
			}
		}
		if(str9000.Right(4).Compare(_T("9000"))==0)
		{
			return AQErrorCode::Any_Ok;
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NDEFDataWrite(byte* Ndefdata, int len)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NdefDataWrite, Ndefdata, len, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NDEFDataWrite");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NdefDataWrite;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NdefDataWrite)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NDEFDataRead(byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NdefDataRead, NULL, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NDEFDataRead");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NdefDataRead;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NdefDataRead)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCIp1Send(byte mi, byte* _data, int len)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &mi, sendcmdlen);
	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcIp1Send, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NFCIp1Send");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NfcIp1Send;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NfcIp1Send)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NPPServer()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NppServer, data, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NPPServer");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NppServer;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NppServer)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NPPClient(byte* _data, int len)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 4;
	//길이 카피
	data[0] = (byte) ((len >> 24) & 0xFF);
	data[1] = (byte) ((len >> 16) & 0xFF);
	data[2] = (byte) ((len >> 8) & 0xFF);
	data[3] = (byte) (len & 0xFF);

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NppClient, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>NPPClient");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::NppClient;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::NppClient)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = keykind;

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &keydata[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareAuth, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>MIFAREAuth");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::MifareAuth;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::MifareAuth)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = blocknum;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareRead, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>MIFARERead");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::MifareRead;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::MifareRead)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = blocknum;

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareWrite, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>MIFAREWrite");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::MifareWrite;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::MifareWrite)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::LEDControl(LedFParam::Enum fparam, byte ms)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//Param 값
	data[0] = fparam;
	data[1] = ms;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::LedControl, data, sendcmdlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>LEDControl");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::LedControl;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::LedControl)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SOFTReset()
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//먼저 모든 커멘트의 진입 막기
	OpenState=AQErrorCode::Any_E_Resp;
	//공유 변수
	shOpenState = AQErrorCode::Any_E_Resp;
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SoftReset, data, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>SOFTReset");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::SoftReset;
	RespEvent.WaitForEvent(SOFTRESET_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	//먼저 모든 커멘트의 진입 막기 - 복구
	OpenState=AQErrorCode::Any_Ok;
	//공유 변수
	shOpenState = AQErrorCode::Any_Ok;
	if(RespFuncFlag==AQCmdKind::SoftReset)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SERIALNumberWrite(byte* number, int numberlen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SerialNumberWrite, number, numberlen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>SERIALNumberWrite");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::SerialNumberWrite;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::SerialNumberWrite)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SERIALNumberRead(byte* number, int& numberlen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update");
#endif
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Resp Data 초기화
	memset(number, NULL, numberlen);
	numberlen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SerialNumberRead, NULL, 0, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>SERIALNumberRead");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::SerialNumberRead;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::SerialNumberRead)
	{
		memcpy(&number[0], &RespData[0], Resplen);
		numberlen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
unsigned short CDeviceCmd::UpdateCrc(unsigned char ch, unsigned short* lpwCrc)
{
	ch = (ch^(unsigned char)((*lpwCrc) & 0x00FF));
	ch = (ch^(ch<<4));
	*lpwCrc = (*lpwCrc >> 8)^((unsigned short)ch << 8)^((unsigned short)ch<<3)^((unsigned short)ch>>4);
	return(*lpwCrc);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::ComputeCrc(byte *Data, int Length, byte& TransmitFirst, byte& TransmitSecond)
{
	unsigned char chBlock;
	unsigned short wCrc;
	wCrc = 0xFFFF; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	do {
		chBlock = *Data++;
		UpdateCrc(chBlock, &wCrc);
	} while (--Length);
	wCrc = ~wCrc; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	TransmitFirst = (byte) (wCrc & 0xFF);
	TransmitSecond = (byte) ((wCrc >> 8) & 0xFF);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Command Data
UINT CDeviceCmd::makeCommandData(byte stx, byte cmd, byte* data, int datalen, byte* CommandData, int& CommandDatalen)
{
	memset(CommandData, NULL, CommandDatalen);
	//cmd len + data len
	CommandDatalen = (1+datalen)&0xFFFF;
	CommandData[0]=stx;
	//길이 카피
	CommandData[1] = (byte) ((CommandDatalen >> 8) & 0xFF);
	CommandData[2] = (byte) (CommandDatalen & 0xFF);

	//memcpy(&CommandData[1], &CommandDatalen, 2);
	//명령
	CommandData[3]=cmd;
	//검증 코드
	byte first, second;

	//data 카피
	memcpy(&CommandData[4], &data[0], datalen);
	//stx len + len len
	CommandDatalen+=3;
	//Crc 검증 코드
	ComputeCrc(&CommandData[1], CommandDatalen-1, first, second);
	//Serial Data Total len
	//검증 코드 추가
	CommandData[CommandDatalen++]=first;
	CommandData[CommandDatalen++]=second;
	return (CommandDatalen);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetNfcLoddingData(byte* data, int& datalen)
{
	//가져갈 데이터 버퍼 초기화
	memset(&data[0], NULL, datalen);
	datalen=0;
	//AQ 프로토콜 첫번째 시작값 확인
	if(NfcReceiveData[0]!=AQStxE::stx_aqformat)
	{
		SerialCriticalSectionLock();
		memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
		NfcReceivelen=0;
		SerialCriticalSectionUnlock();
		return AQErrorCode::Any_E_Resp;
	}
	if(NfcReceiveData[1]==FWUpdateCmdEvent::FwUpdateNxpMode ||
		NfcReceiveData[1]==FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
		if(NfcReceiveData[3]==FWUpdateStxExt::pkt_ext)
		{
			return AQErrorCode::Any_E_FWUpdateReady;
		}
	}
	if(NfcReceivelen>5)
	{
		//Resp 데이터 길이
		byte lenth[2];
		lenth[0]=NfcReceiveData[2];
		lenth[1]=NfcReceiveData[1];
		//데이터 길이 
		memcpy(&datalen, &lenth[0], 2);
		//stx len + len len 2 +  Crc len 추가
		datalen+=5;
		if(NfcReceivelen>=datalen)
		{
			memcpy(&data[0], &NfcReceiveData[0], datalen);
			//
			//남은 데이터 조정
			SerialCriticalSectionLock();
			NfcReceivelen-=datalen;
			if(NfcReceivelen>0 && NfcReceiveData[datalen]==AQStxE::stx_aqformat)
			{
				byte backdata[MAX_COMMANDDATA];
				memcpy(&backdata[0], &NfcReceiveData[datalen], NfcReceivelen);
				//조정 데이터 저장
				memcpy(&NfcReceiveData[0], &backdata[0], NfcReceivelen);
			}
			else
			{
				memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
				NfcReceivelen=0;
			}
			SerialCriticalSectionUnlock();
		}		
		else
		{
#ifdef _LOGFILE
			CString strtime=_T("");
			strtime.Format(_T("DATALEN:%d/%d>%02d:%02d:%02d<<"),datalen, NfcReceivelen,oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
			RespLogFunc(strtime, NfcReceiveData, NfcReceivelen);
#endif
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::ThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	while (aqdevice->NfcThread.IsRunning() && aqdevice->NfcThread.WaitForThread(THREAD_LOOPTIME)==FALSE)
	{
		aqdevice->NfcLoop();
	}
	aqdevice->NfcThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcLoop()
{
	//타임 공유
	GetLocalTime(&oleTime);
	BOOL b = FALSE;
	if(RegWriteCheckTime++ > REGWRITECHECKTIME/THREAD_LOOPTIME)
	{
		CString RegWritetime=_T("");
		RegWritetime.Format(_T("%d"), (oleTime.wHour*3600) + (oleTime.wMinute*60) + oleTime.wSecond);
		CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("RegTime"), RegWritetime);
		RegWriteCheckTime = 0;
	}
#ifdef _LOGFILE
	if(checktime++ > SDKCHECKTIME/THREAD_LOOPTIME)
	{
		CString strtime=_T("");
		strtime.Format(_T("<sdkcheck>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
		ModeLogFunc(strtime);
		checktime = 0;
	}
#endif

	switch(PollingMode)
	{
	case AQPollingEventMode::PollingEventType_Card:
	case AQPollingEventMode::PollingEventType_Reader:
	case AQPollingEventMode::PollingEventType_P2p:
	case AQPollingEventMode::PollingEventType_None:
		{
			//Shared Call Cmd 함수
			AQNfcSharedCmdThread();
			//
			while(NfcReceivelen)
			{
#ifdef _STRINGLOG
				CString strtime=_T("");
				strtime.Format(_T("<nfcdatalen:%d>%02d:%02d:%02d>>"),NfcReceivelen, oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				ModeLogFunc(strtime);
#endif
				// 받은 데이터 길이
				int datalen=MAX_COMMANDDATA;
				byte data[MAX_COMMANDDATA];
				AQErrorCode::Enum Er = GetNfcLoddingData(&data[0], datalen);
				if(Er == AQErrorCode::Any_E_FWUpdateReady)
				{
					PollingMode=AQPollingEventMode::PollingEventType_FirmwareUpdate;
#ifdef _LOGFILE
					CString strtime=_T("");
					strtime.Format(_T("<firmware update Loop go:>%02d:%02d>"),oleTime.wMinute, oleTime.wSecond);
					ModeLogFunc(strtime);
#endif
					return b;
				}
				if(datalen>0)
				{
					RespErrorCode = NfcResponseLoop(RespFuncFlag, data, datalen);
					//공유 데이터 세팅
					if(AQNfcSharedEventStting(RespFuncFlag, RespErrorCode, RespData, Resplen)==TRUE)
					{
#ifdef _LOGFILE
						CString strtime=_T("");
						strtime.Format(_T("SHAREDRES>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
						RespLogFunc(strtime, data, datalen);
#endif
						RespFuncFlag=AQCmdKind::None;
						Resplen=0;
						b=TRUE;
						return b;
					}
					switch(RespFuncFlag)
					{
					case AQCmdKind::NfcOpen:
					case AQCmdKind::NfcClose:
					case AQCmdKind::PollingLoopStart:
					case AQCmdKind::PollingLoopStop:
					case AQCmdKind::NfcApduCmdResp:
					case AQCmdKind::SessionClose:
					case AQCmdKind::NdefDataWrite:
					case AQCmdKind::NdefDataRead:
					case AQCmdKind::FelicaCmdResp:
					case AQCmdKind::JewelTopazCmdResp:
					case AQCmdKind::Iso15693CmdResp:
					case AQCmdKind::Iso7816Open:
					case AQCmdKind::Iso7816Close:
					case AQCmdKind::Iso7816ApduCmdResp:
					case AQCmdKind::NfcIp1Send:
					case AQCmdKind::NppServer:
					case AQCmdKind::NppClient:
					case AQCmdKind::ReadReaderVersion:
					case AQCmdKind::MifareAuth:
					case AQCmdKind::MifareRead:
					case AQCmdKind::MifareWrite:
					case AQCmdKind::AqSamInit:
					case AQCmdKind::AqSamVerify:
					case AQCmdKind::FwUpdateRequest:
					case AQCmdKind::SerialNumberWrite:
					case AQCmdKind::SerialNumberRead:
					case AQCmdKind::SoftReset:
					case AQCmdKind::LedControl:
						{
#ifdef _LOGFILE
							CString strtime=_T("");
							strtime.Format(_T("RES>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
							RespLogFunc(strtime, data, datalen);
#endif
							if(RespFuncFlag==RecvFuncFlag)
							{
								RespEvent.PulseEvent();
								b=TRUE;
								return b;
							}
						}break;
					case AQCmdKind::EventData:
						{
#ifdef _LOGFILE
							CString strtime=_T("");
							strtime.Format(_T("EVENT>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
							RespLogFunc(strtime, data, datalen);
#endif //
#ifdef _STRINGLOG
							switch(RespData[0])
							{
							case AQPollingEventMode::PollingEventType_Reader:
								{
									switch(RespData[1])
									{
									case AQEventReaderKind::TargetDiscovered:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:Reader Taget detect>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									case AQEventReaderKind::TargetEventLost:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:Reader Taget Lost>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									}
								}break;
							case AQPollingEventMode::PollingEventType_P2p:
								{
									switch(RespData[1])
									{
									case AQEventP2PKind::Llcp_Activated:
									case AQEventP2PKind::NfcActivated:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:P2P Taget detect>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									case AQEventP2PKind::Llcp_DeActivated:
									case AQEventP2PKind::NfcDeactivated:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:P2P Lost detect>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									case AQEventP2PKind::NfcReciveData:
									case AQEventP2PKind::NfcNppData:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:P2P Server Taget Read>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									}
								}break;
							case AQPollingEventMode::PollingEventType_Card:
								{

									switch(RespData[1])
									{
									case AQEventCardKind::FieldOn:
									case AQEventCardKind::CardActivated:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:Card Taget detect>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									case AQEventCardKind::FieldOff:
									case AQEventCardKind::CardDeactivated:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:Card Taget Lost>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									case AQEventCardKind::Transaction:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:Card Data Taget Transfer>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									case AQEventCardKind::LicenseError:
										{	
											CString strtime=_T("");
											strtime.Format(_T("Event:Card Sam LicenseError>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
											EventLogFunc(strtime);
										}break;
									}
								}break;
							}
#endif //_STRINGLOG
							//이벤트 큐에 데이터를 넣고 처리는 Event 프로세서에서 처리
							EventCriticalSectionLock();
							EventQ.push(EventData(RespData, Resplen));
							EventCriticalSectionUnlock(); 
							Resplen=0;
							RespFuncFlag=AQCmdKind::None;
						}break;
					}
				}
				continue;
			}
		}break;
	case AQPollingEventMode::PollingEventType_FirmwareUpdate:
		{
			while(NfcReceivelen)
			{
				// 받은 데이터 길이
				int datalen=MAX_COMMANDDATA;
				byte data[MAX_COMMANDDATA];
				AQErrorCode::Enum Er = GetFirmwareUpdateLoddingData(&data[0], datalen);
				if(Er != AQErrorCode::Any_Ok)
				{
					CommandStringFunc("@CMDLOOP>>FirmwareUpdate break");
					break;
				}
				if(datalen>0)
				{
					RespErrorCode = FirmwareResponseLoop(RespFirmUpdateFlag, data, datalen);
					switch (RespFirmUpdateFlag)
					{
					case FWUpdateCmdEvent::Fwupdatestart:
					case FWUpdateCmdEvent::Fwupdaterun:
					case FWUpdateCmdEvent::Fwupdatestop:
						{
#ifdef _FIRMWARELOG
							CString strtime=_T("");
							strtime.Format(_T("FIRMRES CMD>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
							RespLogFunc(strtime, data, datalen);
#endif //_FIRMWARELOG
							if(RespFirmUpdateFlag==recvFirmUpdateFlag)
							{
								FirmwareUpdateRespEvent.PulseEvent();
								b=TRUE;
								return b;
							}
						}break;
					case FWUpdateCmdEvent::FwUpdateReadyEvent:
						{
#ifdef _FIRMWARELOG
							CString strtime=_T("");
							strtime.Format(_T("FIRM READY>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
							RespLogFunc(strtime, data, datalen);
							ModeLogFunc("FW FwUpdateReadyEvent");
#endif //_FIRMWARELOG
							RespEvent.PulseEvent();
						}break;
					case FWUpdateCmdEvent::FwUpdateNxpMode:
						{
#ifdef _FIRMWARELOG
							CString strtime=_T("");
							strtime.Format(_T("FIRM NxpMode>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
							RespLogFunc(strtime, data, datalen);
		 					ModeLogFunc("FW FwUpdateNxpMode");
#endif //_FIRMWARELOG
							RespEvent.PulseEvent();
						}break;
					}
				}
				continue;
			}
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Serial Polling Loop
AQErrorCode::Enum CDeviceCmd::NfcResponseLoop(AQCmdKind::Enum& func, byte* data, int readlen)
{
	AQErrorCode::Enum returnvalue = AQErrorCode::Any_E_CmdParUnknown;
	func = AQCmdKind::None;

	if(data[0]==AQStxE::stx_aqformat)
	{
		Resplen=MAX_COMMANDDATA;
		byte crc[2];
		//검증 코드
		byte first, second;
		//Crc 검증 코드 stx len Crc len 빼기
		ComputeCrc(&data[1], readlen-3, first, second);
		//Crc 코드 추출
		memcpy(&crc, &data[readlen-2], 2);
		if(crc[0]==first && crc[1]==second)
		{
			memset(RespData, NULL, Resplen);
			//Resp 데이터 길이
			byte lenth[2];
			lenth[0]=data[2];
			lenth[1]=data[1];
			memcpy(&Resplen, &lenth[0], 2);
			//Response command
			func=(AQCmdKind::Enum)data[3];
			//순수 데이터 길이 cmd len , Resp len 데이터 길이 빼기
			Resplen-=2;
			if(Resplen<0)
			{
				return AQErrorCode::Any_E_Resp;
			}
			memcpy(&RespData[0], &data[5], Resplen);
		}
		else
		{
			return AQErrorCode::Any_E_CrcError;
		}
		if(data[4]==AQErrorCode::Any_Ok)
		{
			return (AQErrorCode::Enum)data[4];
		}
		//에러 코드가 발생할 때 데이터를 모두 출력하게 한다
		memcpy(&RespErrorData[0], &data[0], readlen);
		RespErrorlen=readlen;
#ifdef _LOGFILE
		CString strtime=_T("");
		strtime.Format(_T("RESPERROR>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
		RespLogFunc(strtime, RespErrorData, RespErrorlen);
		switch(data[4])
		{
		case AQErrorCode::Any_E_NotConnected:AQErrorCodeLogFunc(_T("ERROR! NotConnected"));
			break;
		case AQErrorCode::Any_E_CmdParUnknown:AQErrorCodeLogFunc(_T("ERROR! CmdParUnknown"));
			break;
		case AQErrorCode::Any_E_Nok:AQErrorCodeLogFunc(_T("ERROR! Nok"));
			break;
		case AQErrorCode::Any_E_NoPipeAvailable:AQErrorCodeLogFunc(_T("ERROR! NoPipeAvailable"));
			break;
		case AQErrorCode::Any_E_PipeNotOpened:AQErrorCodeLogFunc(_T("ERROR! PipeNotOpened"));
			break;
		case AQErrorCode::Any_E_CmdNotSupported:AQErrorCodeLogFunc(_T("ERROR! CmdNotSupported"));
			break;
		case AQErrorCode::Any_E_Inhibited:AQErrorCodeLogFunc(_T("ERROR! Inhibited"));
			break;
		case AQErrorCode::Any_E_Timeout:AQErrorCodeLogFunc(_T("ERROR! Timeout"));
			break;
		case AQErrorCode::Any_E_RegAccessDenied:AQErrorCodeLogFunc(_T("ERROR! RegAccessDenied"));
			break;
		case AQErrorCode::Any_E_PipeAccessDenied:AQErrorCodeLogFunc(_T("ERROR! PipeAccessDenied"));
			break;
		case AQErrorCode::Any_E_CrcError:AQErrorCodeLogFunc(_T("ERROR! CrcError"));
			break;
		case AQErrorCode::Any_E_SamCount:AQErrorCodeLogFunc(_T("ERROR! SamCount"));
			break;
		case AQErrorCode::Any_E_SamExpired:AQErrorCodeLogFunc(_T("ERROR! SamExpired"));
			break;
		case AQErrorCode::Any_E_SamLicense:AQErrorCodeLogFunc(_T("ERROR! SamLicense"));
			break;
		case AQErrorCode::Any_E_SamInvalid:AQErrorCodeLogFunc(_T("ERROR! SamInvalid"));
			break;
		case AQErrorCode::Any_E_SamEmpty:AQErrorCodeLogFunc(_T("ERROR! SamEmpty"));
			break;
		case AQErrorCode::Any_E_SamInvalidLicense:AQErrorCodeLogFunc(_T("ERROR! Any_E_SamInvalidLicense"));
			break;
		}
#endif
		returnvalue = (AQErrorCode::Enum)data[4];
	}
	return returnvalue;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcEventLoop()
{
	BOOL b = FALSE;
	if(EventQ.size())
	{
		EventCriticalSectionLock();
		EventData ev = EventQ.front();
		EventQ.pop();
		EventCriticalSectionUnlock(); 
		switch(ev.data[0])
		{
		case AQPollingEventMode::PollingEventType_Reader:
			{
				AQEventReaderKind::Enum readkind = (AQEventReaderKind::Enum)ev.data[1];
				if(readfunc!=NULL)
				{
					DWORD ret = readfunc(lpEventTaget, readkind, &ev.data[2], ev.datalen-2);
					switch(readkind)
					{
					case AQEventReaderKind::TargetDiscovered:
						{
							if(ret == 0)
								SESSIONClose();
						}break;
					case AQEventReaderKind::TargetEventLost:
						{
							if(PollingReStart()!=AQErrorCode::Any_Ok)
							{
#ifdef _STRINGLOG
								AQErrorCodeLogFunc(_T("Reader ReStart Error"));
#endif //_STRINGLOG
							}
						}break;
					}
				}
			}break;
		case AQPollingEventMode::PollingEventType_P2p:
			{
				AQEventP2PKind::Enum p2pkind = (AQEventP2PKind::Enum)ev.data[1];
				if(p2pfunc!=NULL)
				{
					p2pfunc(lpEventTaget, p2pkind, &ev.data[2], ev.datalen-2);
				}
			}break;
		case AQPollingEventMode::PollingEventType_Card:
			{
				AQEventCardKind::Enum cardkind = (AQEventCardKind::Enum)ev.data[1];
				if(cardfunc!=NULL)
				{
					cardfunc(lpEventTaget, cardkind, &ev.data[2], ev.datalen-2);
				}
			}break;
		}
		ev.deletedata();
		b = TRUE;
	}
	return b;
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::EventThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	while (aqdevice->CmdEventThread.IsRunning() && aqdevice->CmdEventThread.WaitForThread(EVENTTHREAD_LOOPTIME)==FALSE)
	{
		aqdevice->NfcEventLoop();
	}
	aqdevice->CmdEventThread.SetCloseEvent();
	return 0;
}
//
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
size_t CDeviceCmd::GetFindRegKeyEnumValue(HKEY hRKey, TCHAR *pRegName, vector<CString>& valueString)
{
	TCHAR    lpValue[MAX_REGDATA];
	TCHAR*    lpOutput=NULL;
	TCHAR    lpTmpData[10];
	DWORD    i, k;
	LONG     Result;
	DWORD    Size;
	HKEY     key=NULL;

	DWORD    Type;
	BYTE*     Data=NULL;
	TCHAR pBackGegName[MAX_REGDATA];
	ZeroMemory(pBackGegName,MAX_REGDATA);
	_tcscpy_s(pBackGegName, MAX_REGDATA, pRegName);
	if (RegOpenKeyEx(hRKey,pBackGegName,0,KEY_READ,&key) == ERROR_SUCCESS) 
	{
		// 값중에서 찾고자하는 값과 일치하는 것을 리스트에 추가합니다.
		Result=ERROR_SUCCESS;
		for (i=0;Result==ERROR_SUCCESS;i++) 
		{
			Size=MAX_REGDATA;
			Result=RegEnumValue(key,i,lpValue,&Size,NULL,NULL,NULL,NULL);
			if (Result==ERROR_SUCCESS)
			{
				TCHAR *tmp = _tcsstr(lpValue,_T("Silabser"));
				if( tmp == NULL)
				{
					continue;
				}
				Size=MAX_REGDATABIG;
				Data = new BYTE[Size+1];
				ZeroMemory(Data, (Size+1)*sizeof(BYTE));
				RegQueryValueEx(key,lpValue,NULL,&Type,Data,&Size);
				lpOutput = new TCHAR[(Size*3)+1];
				ZeroMemory(lpOutput, ((Size*3)+1)*sizeof(TCHAR));
				switch (Type) 
				{
				case REG_DWORD:
					wsprintf(lpOutput,TEXT("%d"),*(LPDWORD)Data);
					break;
				case REG_EXPAND_SZ:
				case REG_SZ:
					wsprintf(lpOutput,TEXT("%s"),Data);
					break;
				case REG_BINARY:
					lpOutput[0]=0;
					for(k=0; k < Size; k++)
					{
						if (k > 0) _tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), TEXT(" "));
						wsprintf(lpTmpData,TEXT("%002X"),Data[k]);
						_tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), lpTmpData);
					}
					break;
				default:
					wsprintf(lpOutput,TEXT("[%d]"),Type);
					lpOutput[0]=0;
					for(k=0; k < Size; k++)
					{
						if (k > 0) _tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), TEXT(" "));
						wsprintf(lpTmpData,TEXT("%02X"),Data[k]);
						_tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), lpTmpData);
					}
					break;
				}
				valueString.push_back(lpOutput);
				if(Data)
				{
					delete [] Data; Data = NULL;
				}
				if(lpOutput)
				{
					delete [] lpOutput; lpOutput=NULL;
				}
			}
		} 
		RegCloseKey(key);
	}
	return valueString.size();
}
byte samselect[13]={0x00, 0xA4, 0x04, 0x00, 0x08, 0xD4, 0x10, 0x09, 0x31, 0x37, 0x00, 0x00, 0x01};
byte samcount[5]={0x00, 0xCA, 0x00, 0x02, 0x04};
//--------------------------------------------------------------
//|
//| Sam count 확인
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetSamCount(byte samIndex, int& _count)
{
#ifdef _STRINGLOG
	CommandStringFunc("@@FunctionName>>GetSamCount");
#endif //_STRINGLOG
	BOOL b=FALSE;
	if(ISO7816Open(samIndex)==AQErrorCode::Any_Ok)
	{
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		if(ISO7816CmdResp(samselect, 13, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			if(ISO7816CmdResp(samcount, 5, RespData, RespDatalen)==AQErrorCode::Any_Ok)
			{
				byte count[4];
				count[0]=RespData[4];
				count[1]=RespData[3];
				count[2]=RespData[2];
				count[3]=RespData[1];
				memcpy(&_count, count, 4);
				b=TRUE;
			}
		}
		ISO7816Close();
	}
	if(b)
		return AQErrorCode::Any_Ok;
	return AQErrorCode::Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen) 
{ 
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{
		AQNDEFParser.CommandNFCData(strData, maxbuflen, NFCParsebuf, NFCParselen);
		if(NFCParselen > 0)
		{
			return AQErrorCode::Any_Ok;
		}
	}
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! Not NFC Parser DLL Load"));
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceNFCData(char* strData, int maxbuflen) 
{ 
#ifdef _STRINGLOG
	CString f = _T("NfcData Hax : ");
	CommandStringFunc(f + strData);
#endif //_STRINGLOG
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{
#ifdef _AQNFCTAGCHECK
		char* find = strstr(strData, "http://aqtouch.com");
		if(find == NULL)
		{
#ifdef _LOGFILE
			AQErrorCodeLogFunc(_T("URL Check Error"));
#endif
			return AQErrorCode::Any_E_Resp;
		}
#endif//_AQNFCTAGCHECK
		if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
		{
			int Ndefdatalen=MAX_COMMANDDATA;
			byte Ndefdata[MAX_COMMANDDATA];
			AQNDEFParser.CommandNFCData(strData, maxbuflen, Ndefdata, Ndefdatalen);
			if(Ndefdatalen > 0)
			{
				switch(PollingMode)
				{
				case AQPollingEventMode::PollingEventType_Card:
					{
						return NDEFDataWrite(Ndefdata, Ndefdatalen);
					}
					break;
				case AQPollingEventMode::PollingEventType_P2p:
					{

						return NPPClient(Ndefdata, Ndefdatalen);
					}
					break;
				}
			}
		}
	}
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! Not NFC Parser DLL Load"));
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceNFCDataCardWrite(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype) 
{ 
#ifdef _STRINGLOG
	CString f = _T("NfcData Hax : ");
	CommandStringFunc(f + strData);
#endif //_STRINGLOG
#ifdef _AQNFCTAGCHECK
	char* find = strstr(strData, "http://aqtouch.com");
	if(find == NULL)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("URL Check Error"));
#endif
		return AQErrorCode::Any_E_Resp;
	}
#endif//_AQNFCTAGCHECK
	if(OpenState!=AQErrorCode::Any_Ok)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("ERROR! Not NFC Open"));
#endif
		return OpenState;
	}
#ifdef _STRINGLOG
	CommandStringFunc("@@FunctionName>>AQDeviceNFCDataCardWrite");
#endif //_STRINGLOG
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{

		if(PollingMode!=AQPollingEventMode::PollingEventType_Card)
		{
			AQErrorCode::Enum stop = PollingStop();
			if(stop!=AQErrorCode::Any_Ok)
			{
				return stop;
			}

			char versionbuff[MAX_FIRMWAREVERSION]={0,};
			int versionlen = MAX_FIRMWAREVERSION;
			if(GetFirmwareVersion((byte*)&versionbuff[0], versionlen)==AQErrorCode::Any_Ok)
			{
				CString verstr(versionbuff, versionlen);
#ifdef _STRINGLOG
				CString strtime=_T("");
				strtime.Format(_T("****Firmware_Version:%s>%02d:%02d:%02d*****"), verstr, oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				EventLogFunc(strtime);
#endif //_STRINGLOG
				//double verdouble = atof(verstr);
				//if(verdouble < 0.59)
				if(verstr.Compare(_T("0.59")) < 0)
				{
#ifdef _STRINGLOG
					CommandStringFunc("version : 0.59 Low");
#endif //_STRINGLOG
					//Call back Function Setting
					AQErrorCode::Enum ErrCheck = SetNFCCardMode(_cardfunc, cardtype);
					switch(ErrCheck)
					{
					case AQErrorCode::Any_Ok:
						{
						}break;
					default:return ErrCheck;
					}
				}

			}
		}
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.CommandNFCData(strData, maxbuflen, Ndefdata, Ndefdatalen);
		if(Ndefdatalen > 0)
		{
			AQErrorCode::Enum WriteCheck = NDEFDataWrite(Ndefdata, Ndefdatalen);
			switch(WriteCheck)
			{
			case AQErrorCode::Any_Ok:
				{
					if(PollingMode!=AQPollingEventMode::PollingEventType_Card)
					{
						//Call back Function Setting
						return SetNFCCardMode(_cardfunc, cardtype);
					}
				}
			default:return WriteCheck;
			}
		}
	}
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! Not NFC Parser DLL Load"));
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceNFCDataP2PWrite(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype) 
{ 
#ifdef _AQNFCTAGCHECK
	char* find = strstr(strData, "http://aqtouch.com");
	if(find == NULL)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("URL Check Error"));
#endif
		return AQErrorCode::Any_E_Resp;
	}
#endif//_AQNFCTAGCHECK
	if(OpenState!=AQErrorCode::Any_Ok)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("ERROR! Not NFC Open"));
#endif
		return OpenState;
	}
#ifdef _STRINGLOG
	CommandStringFunc("@@FunctionName>>AQDeviceNFCDataP2PWrite");
#endif //_STRINGLOG
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{
		if(PollingMode!=AQPollingEventMode::PollingEventType_P2p)
		{
			//Call back Function Setting
			AQErrorCode::Enum ErrCheck = SetNFCP2PMode(_p2pfunc, p2ptype);
			if(ErrCheck!=AQErrorCode::Any_Ok)
			{
				return ErrCheck;
			}
		}
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.CommandNFCData(strData, maxbuflen, Ndefdata, Ndefdatalen);
		if(Ndefdatalen > 0)
		{
			return NPPClient(Ndefdata, Ndefdatalen);
		}
	}
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! Not NFC Parser DLL Load"));
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceNFCDataP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype) 
{ 
	if(OpenState!=AQErrorCode::Any_Ok)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("ERROR! Not NFC Open"));
#endif
		return OpenState;
	}
#ifdef _STRINGLOG
	CommandStringFunc("@@FunctionName>>AQDeviceNFCDataP2PServer");
#endif //_STRINGLOG

	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = SetNFCP2PMode(_p2pfunc, p2ptype);
	if(ErrCheck!=AQErrorCode::Any_Ok)
	{
		return ErrCheck;
	}
	/*AQErrorCode::Enum*/ ErrCheck =  NPPServer();
	if(ErrCheck==AQErrorCode::Any_Ok)
	{
		return ErrCheck;
	}
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! P2P Server"));
#endif
	return ErrCheck;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_p2pserver, _p2pfunc, p2ptype,  NULL, 0, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayP2PClient(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_p2pclient, _p2pfunc, p2ptype, strData, maxbuflen, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayCard(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_card, _cardfunc, cardtype, strData, maxbuflen, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayReader(READEREVENTFUNC_ROUTINE _readerfunc, byte readertype, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_readeratype, _readerfunc, readertype, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayPollingStop(GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_pollingstop, _genfunc, 0, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayNfcOpen(GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_nfcopen, _genfunc, 0, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|NFC 기능 생성 메니저
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::initDelayAQNFC(LPVOID lpThreadParameter, LPTSTR lic, GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_initnfcopen, lpThreadParameter, _genfunc, 0, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayLogZip(char* strData, int maxbuflen, GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_logzipmake, _genfunc, strData, maxbuflen, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQNfcDelayLed(char* strData, int maxbuflen, GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	if(nfcdelaydata==NULL)
	{
		nfcdelaydata = new NfcDelayData(NfcDelayCode::nfcdelaycode_led, _genfunc, strData, maxbuflen, delay);
		if(nfcdelaydata)
		{
			//delay Nfc Setting 스래드 생성
			NfcDelayThread.Create(NfcDelayThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcDelayThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				return AQErrorCode::Any_Ok;
			}
		}
	}
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::NfcDelayThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	aqdevice->NfcDelayLoop();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::NfcDelayLoop()
{
	if(nfcdelaydata)
	{
		//delay 이벤트
		CEvent delayEvent;
		delayEvent.Create();
		delayEvent.WaitForEvent(nfcdelaydata->delalyTime);
		switch(nfcdelaydata->code)
		{
			//card mode delay setting
		case NfcDelayCode::nfcdelaycode_card:
			{
				AQErrorCode::Enum error =	AQDeviceNFCDataCardWrite(nfcdelaydata->data, nfcdelaydata->datalen, nfcdelaydata->cardfunc, nfcdelaydata->settype);
				if(error == AQErrorCode::Any_Ok)
				{
					if(cardfunc)
					{
						cardfunc(lpEventTaget, AQEventCardKind::DelayConnectSuccess, NULL, 0);
					}
				}
				else
				{
					if(cardfunc)
					{
						cardfunc(lpEventTaget, AQEventCardKind::DelayConnectFailed, NULL, 0);
					}
				}
			}break;
			//p2pclient mode delay setting
		case NfcDelayCode::nfcdelaycode_p2pclient:
			{
				AQErrorCode::Enum error =	AQDeviceNFCDataP2PWrite(nfcdelaydata->data, nfcdelaydata->datalen, nfcdelaydata->p2pfunc, nfcdelaydata->settype);
				if(error == AQErrorCode::Any_Ok)
				{
					if(p2pfunc)
					{
						p2pfunc(lpEventTaget, AQEventP2PKind::DelayConnectSuccess, NULL, 0);
					}
				}
				else
				{
					if(p2pfunc)
					{
						p2pfunc(lpEventTaget, AQEventP2PKind::DelayConnectFailed, NULL, 0);
					}
				}
			}break;
			//p2pserver mode delay setting
		case NfcDelayCode::nfcdelaycode_p2pserver:
			{
				AQErrorCode::Enum error =	AQDeviceNFCDataP2PServer(nfcdelaydata->p2pfunc, nfcdelaydata->settype);
				if(error == AQErrorCode::Any_Ok)
				{
					if(p2pfunc)
					{
						p2pfunc(lpEventTaget, AQEventP2PKind::DelayConnectSuccess, NULL, 0);
					}
				}
				else
				{
					if(p2pfunc)
					{
						p2pfunc(lpEventTaget, AQEventP2PKind::DelayConnectFailed, NULL, 0);
					}
				}
			}break;
			//reader mode delay setting
		case NfcDelayCode::nfcdelaycode_readeratype:
			{
				AQErrorCode::Enum error =	SetNFCReaderMode(nfcdelaydata->readfunc, nfcdelaydata->settype);
				if(error == AQErrorCode::Any_Ok)
				{
					if(readfunc)
					{
						readfunc(lpEventTaget, AQEventReaderKind::DelayConnectSuccess, NULL, 0);
					}
				}
				else
				{
					if(readfunc)
					{
						readfunc(lpEventTaget, AQEventReaderKind::DelayConnectFailed, NULL, 0);
					}
				}
			}break;
		case NfcDelayCode::nfcdelaycode_pollingstop:
			{
				AQErrorCode::Enum error =	PollingStop();
				if(nfcdelaydata->genfunc)
				{
					byte buff[MAX_COMMANDDATA]={0,};
					buff[0]=(byte)error;
					nfcdelaydata->genfunc(lpEventTaget, GeneralEventKind::PollingStopMsg, &buff[0], 1);
				}
			}break;
		case NfcDelayCode::nfcdelaycode_initnfcopen:
			{
				AQErrorCode::Enum error =	initAQNFC(nfcdelaydata->lpEventTaget, _T("lic.dat"));
				if(nfcdelaydata->genfunc)
				{
					byte buff[MAX_COMMANDDATA]={0,};
					buff[0]=(byte)error;
					nfcdelaydata->genfunc(lpEventTaget, GeneralEventKind::NFCOpenMsg, &buff[0], 1);
				}
			}break;
		case NfcDelayCode::nfcdelaycode_nfcopen:
			{
				AQErrorCode::Enum error =	NFCOpen();
				if(nfcdelaydata->genfunc)
				{
					byte buff[MAX_COMMANDDATA]={0,};
					buff[0]=(byte)error;
					nfcdelaydata->genfunc(lpEventTaget, GeneralEventKind::NFCOpenMsg, &buff[0], 1);
				}
				if(firmwareupdatefunc)
				{
					byte buff[MAX_COMMANDDATA]={0,};
					buff[0]=(byte)error;
					firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_NFCOpen, &buff[0], 1);
					firmwareupdatefunc=NULL;
				}
			}break;
		case NfcDelayCode::nfcdelaycode_logzipmake:
			{
				GAFileStream::FolderMake(ZIPROOT);
				vecFileStreamString logfile;
				GAFileStream::DirectoryFileFind(nfcdelaydata->data, logfile);
				CString ZipName;
				HZIP hz;
				ZipName.Format(_T("%s\\SDKLog(%d%02d%02d).zip"),ZIPROOT, oleTime.wYear, oleTime.wMonth, oleTime.wDay);
				if(GAFileStream::FileExist(ZipName)==FALSE)
				{
					hz = CreateZip(ZipName,0);
				}
				for (int i=0; i<(int)logfile.size(); i++)
				{
					CString filename = logfile[i].Right(logfile[i].GetLength() - (logfile[i].ReverseFind(_T('\\'))+1));
					if(filename.Compare(AQSDKLogFileName.Right(filename.GetLength())))
					{
						ZipAdd(hz, filename, logfile[i]);
						GAFileStream::FileDelete(logfile[i]);
					}
				}
				CloseZip(hz);
				if(nfcdelaydata->genfunc)
				{
					nfcdelaydata->genfunc(lpEventTaget, GeneralEventKind::LogZipMakeMsg, NULL, 0);
				}
				ZipNamebackup = ZipName;
			}break;
		case NfcDelayCode::nfcdelaycode_led:
			{
				AQErrorCode::Enum error =	LEDControl((LedFParam::Enum)nfcdelaydata->data[0], nfcdelaydata->data[1]);
				if(nfcdelaydata->genfunc)
				{
					byte buff[MAX_COMMANDDATA]={0,};
					buff[0]=(byte)error;
					nfcdelaydata->genfunc(lpEventTaget, GeneralEventKind::LedOnMsg, &buff[0], 1);
				}
			}break;
		}

		nfcdelaydata->deletedata();
		delete nfcdelaydata;	nfcdelaydata=NULL;
	}
	NfcDelayThread.Release();
}
//--------------------------------------------------------------
//|
//| // NDEF 파싱 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen)
{
	if(strDatalen> 0 && AQNDEFParser.DllLoadOk())
	{
		BOOL b = AQNDEFParser.NFCDataParser(strData, strDatalen, parserpos, NFCParsebuf, NFCParselen);
		if(b)
		{
			return AQErrorCode::Any_Ok;
		}
	}
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! Not NFC Parser DLL Load"));
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateRequest()
{
	//
	byte data[MAX_FIRMWAREUPDATA];
	int datalen = 0;
	memset(data, NULL, MAX_FIRMWAREUPDATA);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::FwUpdateRequest, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>FWUpdateRequest");
#endif //_STRINGLOG
#ifdef _LOGFILE
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//대기
	RecvFuncFlag=AQCmdKind::FwUpdateRequest;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFuncFlag==AQCmdKind::FwUpdateRequest)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateStart()
{
	//
	byte firmdata[MAX_FIRMWAREDATA];
	int firmdatalen = MAX_FIRMWAREDATA;
	memset(firmdata, NULL, MAX_FIRMWAREDATA);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeFirmwareUpdateCommandData(FWUpdateStxExt::pkt_stx, FWUpdateCmd::Fwupdatestart, firmdata, firmdatalen, FWUpdateStxExt::pkt_ext, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
	CommandStringFunc("@CMDNAME>>FWUpdateStart");
#endif //_STRINGLOG
#ifdef _FIRMWARELOG
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif //_FIRMWARELOG
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//1초 대기
	recvFirmUpdateFlag = FWUpdateCmdEvent::Fwupdatestart;
	FirmwareUpdateRespEvent.WaitForEvent(FWUpdatePolling_WAITTIMEOUT);
	recvFirmUpdateFlag = FWUpdateCmdEvent::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFirmUpdateFlag==FWUpdateCmdEvent::Fwupdatestart)
	{
		RespFirmUpdateFlag=FWUpdateCmdEvent::None;
		return AQErrorCode::Any_Ok;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateRun(byte* data, int len)
{
	//
	byte firmdata[MAX_FIRMWAREDATA];
	int firmdatalen = MAX_FIRMWAREDATA;
	memset(firmdata, NULL, MAX_FIRMWAREDATA);

	//data 카피
	memcpy(&firmdata[0], &data[0], len);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeFirmwareUpdateCommandData(FWUpdateStxExt::pkt_stx, FWUpdateCmd::Fwupdaterun, firmdata, firmdatalen, FWUpdateStxExt::pkt_ext, &CommandData[0], CommandDatalen);
 #ifdef _STRINGLOG
 	CommandStringFunc("@CMDNAME>>FWUpdateRun");
#endif //_STRINGLOG
#ifdef _FIRMWARELOG
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif //_FIRMWARELOG
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//1초 대기
	recvFirmUpdateFlag = FWUpdateCmdEvent::Fwupdaterun;
	FirmwareUpdateRespEvent.WaitForEvent(FWUpdatePolling_WAITTIMEOUT);
	recvFirmUpdateFlag = FWUpdateCmdEvent::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFirmUpdateFlag==FWUpdateCmdEvent::Fwupdaterun)
	{
		RespFirmUpdateFlag=FWUpdateCmdEvent::None;
		return AQErrorCode::Any_Ok;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateStop()
{
	//
	byte firmdata[MAX_FIRMWAREDATA];
	int firmdatalen = MAX_FIRMWAREDATA;
	memset(firmdata, NULL, MAX_FIRMWAREDATA);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeFirmwareUpdateCommandData(FWUpdateStxExt::pkt_stx, FWUpdateCmd::Fwupdatestop, firmdata, firmdatalen, FWUpdateStxExt::pkt_ext, &CommandData[0], CommandDatalen);
 #ifdef _STRINGLOG
 	CommandStringFunc("@CMDNAME>>FWUpdateStop");
#endif //_STRINGLOG
#ifdef _FIRMWARELOG
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif //_FIRMWARELOG
	//NFC Data 동기화
	CommandCriticalSectionLock(); 
	nfcserial->sendData(CommandData, CommandDatalen);
	//1초 대기
	recvFirmUpdateFlag = FWUpdateCmdEvent::Fwupdatestop;
	FirmwareUpdateRespEvent.WaitForEvent(FWUpdatePolling_WAITTIMEOUT);
	recvFirmUpdateFlag = FWUpdateCmdEvent::None;
	//NFC Data 동기화 끝
	CommandCriticalSectionUnlock(); 
	if(RespFirmUpdateFlag==FWUpdateCmdEvent::Fwupdatestop)
	{
		RespFirmUpdateFlag=FWUpdateCmdEvent::None;
		return AQErrorCode::Any_Ok;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_E_Resp;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetFirmwareUpdateMode(FIRMWAREUPDATEEVENTFUNC_ROUTINE _firmwareupdatefunc, char* filename, int filenamelen)
{
	//펌웨어 업데이트 진행 중일 때 중복으로 업데이트를 하지 못하도록 한다
	if(ReadyState == FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
		return AQErrorCode::Any_E_FWUpdateReady;
	}
	//폴링 모드가 펌웨어 업데이트 모드가 아닐 때 설정항목
	if(PollingMode!=AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
		AQErrorCode::Enum ErrorCode=AQErrorCode::Any_E_Resp;
		char versionbuff[MAX_FIRMWAREVERSION];
		int versionlen = MAX_FIRMWAREVERSION;
		if(GetFirmwareVersion((byte*)&versionbuff[0], versionlen)==AQErrorCode::Any_Ok)
		{
			if(versionbuff[versionlen-2]==0 || (versionbuff[versionlen-2]%2)==0)
			{
#ifdef _LOGFILE
				AQErrorCodeLogFunc(_T("ERROR! Not FW Update Version"));
#endif
				return ErrorCode;
			}
		}
		//펌웨어 업데이트 요청
		ErrorCode = FWUpdateRequest();
		if(ErrorCode!=AQErrorCode::Any_Ok)
		{
			return ErrorCode;
		}
	}
	//폴링모드 작동
	PollingMode=AQPollingEventMode::PollingEventType_FirmwareUpdate;
	//delay 이벤트
	CEvent delayEvent;
	delayEvent.Create();
	delayEvent.WaitForEvent(1000);
	//콜백 함수
	firmwareupdatefunc = _firmwareupdatefunc;
	//펌웨어 파일이름
	memset(FirmwareFileName, NULL, MAX_PATH);
	memcpy(FirmwareFileName, filename, filenamelen);
	//펌웨어 업데이트 스래드 생성
	FirmwareUpdateThread.Create(FirmwareUpdateThreadProcess, (LPVOID)this);
	//펌웨어 업데이트 이벤트 생성
	FirmwareUpdateRespEvent.Create();
	ReadyState = FWUpdateCmdEvent::FwUpdateReadyEvent;
	return AQErrorCode::Any_Ok;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::FirmwareUpdateThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	aqdevice->FirmwareUpdateLoop();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::FirmwareUpdateLoop()
{
	//타임아웃이 아닐 때 시작
	if(ReadyState == FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
		BOOL bFirmUpdateOk = FALSE;
		HANDLE hFile;
		hFile = CreateFileA(FirmwareFileName,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
			FILE_ATTRIBUTE_NORMAL, NULL);
		byte FirmwareEventMsg[MAX_COMMANDDATA];
		int FirmwareEventMsglen=0;
		if(hFile!=INVALID_HANDLE_VALUE)
		{
			memset(&FirmwareEventMsg[0], 0, MAX_COMMANDDATA);
			FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
			FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_BinFileLoad;
			FirmwareEventMsglen = 2;
			if(firmwareupdatefunc)
			{
				firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_BinFileLoad, NULL, 0);
			}
			DWORD dwRead;
			byte firmdata[MAX_FIRMWAREDATA];
			DWORD firmdatalen;
			firmdatalen = GetFileSize(hFile, NULL);
			if(firmdatalen>0)
			{
				if(FWUpdateStart()==AQErrorCode::Any_Ok)
				{
					memset(&FirmwareEventMsg[0], 0, MAX_COMMANDDATA);
					FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
					FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_Start;
					FirmwareEventMsglen = 2;
					if(firmwareupdatefunc)
					{
						firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Start, NULL, 0);
					}
					UINT loop = 0;
					UINT len;
					FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
					FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_Run;
					FirmwareEventMsglen = 2;
					while(loop!=firmdatalen)
					{
						memset(firmdata,NULL,MAX_FIRMWAREDATA);
						if(loop < firmdatalen-MAX_FIRMWAREDATA)
						{
							len=MAX_FIRMWAREDATA;
						}
						else
						{
							len=firmdatalen-loop;
						}
						ReadFile(hFile, firmdata, len ,&dwRead,NULL);
						len = dwRead;loop+=len;
						if(len==0)
						{
							break;
						}
						if(FWUpdateRun(&firmdata[0], len)==AQErrorCode::Any_Ok)
						{
							char respondata[MAX_FIRMWAREDATA];
							memset(respondata, NULL, MAX_FIRMWAREDATA);
							sprintf_s(respondata, MAX_FIRMWAREDATA, "Data:%d%%,%d,%d", loop*100/firmdatalen, firmdatalen, loop);
							size_t respondatalen = strlen(respondata);


							memcpy(&FirmwareEventMsg[2], respondata, respondatalen);
							FirmwareEventMsglen=respondatalen+2;
							Sleep(10);
							if(firmwareupdatefunc)
							{
								firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Run, (byte*)respondata, respondatalen);
							}
						}
					}			
					if(FWUpdateStop()==AQErrorCode::Any_Ok)
					{
						memset(&FirmwareEventMsg[0], 0, MAX_COMMANDDATA);
						FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
						FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_Stop;
						FirmwareEventMsglen = 2;
						if(firmwareupdatefunc)
						{
							firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Stop, NULL, 0);
						}
						//
						if(firmdatalen==loop)
						{
							//펌웨어 업데이트 성공 시 Loop 상태 종료
							PollingMode=AQPollingEventMode::PollingEventType_None;
							memset(&FirmwareEventMsg[0], 0, MAX_COMMANDDATA);
							FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
							FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_Success;
							FirmwareEventMsglen = 2;
							if(firmwareupdatefunc)
							{
								firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Success, NULL, 0);
							}
#ifdef _FIRMWARELOG
							CString FirmRum=_T("");
							FirmRum.Format(_T("Firmware update Sucess::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
							AQErrorCodeLogFunc(FirmRum);
#endif //_FIRMWARELOG
						}
						else
						{
#ifdef _LOGFILE
							CString FirmRum=_T("");
							FirmRum.Format(_T("Firmware update Fail::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
							AQErrorCodeLogFunc(FirmRum);
#endif
						}
					}
				}
			}
			else
			{
				memset(&FirmwareEventMsg[0], 0, MAX_COMMANDDATA);
				FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
				FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_FileSizeZero;
				FirmwareEventMsglen = 2;
				if(firmwareupdatefunc)
				{
					firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_FileSizeZero, NULL, 0);
				}
#ifdef _LOGFILE
				CString Errorstrtime=_T("");
				Errorstrtime.Format(_T("Firmware Not File::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				AQErrorCodeLogFunc(Errorstrtime);
#endif
			}
			CloseHandle(hFile);
		}
		//펌웨어 설정 항목 제거
		ReadyState = FWUpdateCmdEvent::None;
		firmwareupdatefunc=NULL;
		FirmwareUpdateThread.Release();
		FirmwareUpdateRespEvent.Close();
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetFirmwareUpdateLoddingData(byte* data, int& datalen)
{
	AQErrorCode::Enum returnvalue = AQErrorCode::Any_Ok;
	memset(&data[0], NULL, datalen);
	datalen = 0;
	if(NfcReceivelen>0)
	{
		datalen = 4;
		int pos = NfcReceivelen - datalen;
		SerialCriticalSectionLock();
		memcpy(&data[0], &NfcReceiveData[pos], datalen);
		NfcReceivelen-=datalen;
		if(NfcReceivelen>0 && NfcReceiveData[datalen]==FWUpdateStxExt::pkt_stx)
		{
			byte backdata[MAX_COMMANDDATA];
			memcpy(&backdata[0], &NfcReceiveData[datalen], NfcReceivelen);
			//조정 데이터 저장
			memcpy(&NfcReceiveData[0], &backdata[0], NfcReceivelen);
		}
		else
		{
			memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
			NfcReceivelen=0;
		}
		SerialCriticalSectionUnlock();
	}
	return returnvalue;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FirmwareResponseLoop(FWUpdateCmdEvent::Enum& func, byte* data, int readlen)
{
	byte temdata[MAX_PATH];
	memset(temdata, NULL, MAX_PATH);
	memcpy(temdata, data, readlen);
	Resplen=0;
	memset(&RespData[0], NULL, MAX_COMMANDDATA);
	func = (FWUpdateCmdEvent::Enum)data[1];
	return AQErrorCode::Any_Ok;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Command Data
UINT CDeviceCmd::makeFirmwareUpdateCommandData(byte stx, byte cmd, byte* data, int datalen, byte ext, byte* CommandData, int& CommandDatalen)
{
	byte crcdata = 0;
	//초기화 작업
	memset(CommandData, NULL, CommandDatalen);
	CommandDatalen = 0;
	//시작
	CommandData[CommandDatalen++]=stx;
	//명령
	CommandData[CommandDatalen++]=cmd;
	//data 카피
	memcpy(&CommandData[CommandDatalen], &data[0], datalen);
	//길이 추가
	CommandDatalen += datalen;
	//끝
	CommandData[CommandDatalen++]=ext;
	//Crc 검증 코드
	FirmwareUpdateComputeCrc(&CommandData[0], CommandDatalen, crcdata);
	//Serial Data Total len
	//검증 코드 추가
	CommandData[CommandDatalen++]=crcdata;
	return (CommandDatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::FirmwareUpdateComputeCrc(byte *Data, int Length, byte& crcdate)
{
	for(int i =0; i < Length; i++)
	{
		crcdate ^= Data[i]; 	
	}
}
#ifdef _LOGFILE
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::DebugWriteProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	while (aqdevice->DebugWriteThread.IsRunning() && aqdevice->DebugWriteThread.WaitForThread(DEBUGWRITETHREAD_LOOPTIME)==FALSE)
	{
		aqdevice->DebugTextWrite();
	}
	aqdevice->DebugWriteThread.SetCloseEvent();
	return 0;
}
void CDeviceCmd::DebugTextWrite()
{
	//없으면 폴더 생성
	//GAFileStream::FolderMake(AQSDKDEBUGFOLDER);
	AQSDKLogFileName=_T("");
	AQSDKLogFileName.Format(_T("%s/AQSDKDebug-%02d-%02d-%02d.log"),DebugFolderPath,oleTime.wMonth, oleTime.wDay, oleTime.wHour);
	TCHAR fullpath[MAX_PATH];
	memset(&fullpath[0], 0, MAX_PATH);
	_stprintf_s(fullpath,MAX_PATH ,_T("%s"), AQSDKLogFileName);
	HANDLE hFile;
	hFile = CreateFile(fullpath,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwWritten;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		if(dwfilesz)
		{
			DWORD dwfilepointer = SetFilePointer(hFile, 0, NULL, FILE_END);
		}
		while(DebugQ.size())
		{
			DebugCriticalSectionLock();
			DebugWriteData de = DebugQ.front();
			DebugQ.pop();
			DebugCriticalSectionUnlock(); 
			char buf[MAX_COMMANDDATA];
			memset(&buf[0], 0, MAX_COMMANDDATA);
			_stprintf_s(buf,MAX_COMMANDDATA ,_T("%s%s\r\n"), de.inout, CTypeChangHelp::byteToHexbyteValuespace(de.data, de.datalen));
			size_t dwFileSize = strlen(buf);
			WriteFile(hFile, buf, dwFileSize,&dwWritten,NULL);
			de.deletedata();
		}
		CloseHandle(hFile);
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::CommandLogFunc(CString _strtime, byte* CommandData, int CommandDatalen)
{
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(_strtime, CommandData, CommandDatalen));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::RespLogFunc(CString _strtime, byte* CommandData, int CommandDatalen)
{
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(_strtime, CommandData, CommandDatalen));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::ModeLogFunc(CString _strtime)
{
	CString strtime=_T("");
	strtime.Format(_T("=%s="),_strtime);
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(strtime, NULL, 0));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::CommandStringFunc(CString _strtime)
{
	CString strtime=_T("");
	strtime.Format(_T(">>CMD : "),_strtime);
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(_strtime, NULL, 0));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::EventLogFunc(CString _strtime)
{
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(_strtime, NULL, 0));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::AQErrorCodeLogFunc(CString _strtime)
{
	CString strtime=_T("");
	strtime.Format(_T(">>AQErrorCode String : <<%s<<"),_strtime);
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(strtime, NULL, 0));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::ModeSettingAreaLogFunc()
{
	CString strtime=_T("");
	strtime.Format(_T("**************Polling Start Mode Setting Call*************"));
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(strtime, NULL, 0));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::ModeStopAreaLogFunc()
{
	CString strtime=_T("");
	strtime.Format(_T("**************Polling Stop Mode Stop Complete*************"));
	DebugCriticalSectionLock(); 
	DebugQ.push(DebugWriteData(strtime, NULL, 0));
	DebugCriticalSectionUnlock(); 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::DebugCriticalSectionInit() 
{
	::InitializeCriticalSection(&m_debugsec);
}

void CDeviceCmd::DebugCriticalSectionTerm() 
{
	::DeleteCriticalSection(&m_debugsec);
}

void CDeviceCmd::DebugCriticalSectionLock() 
{
	::EnterCriticalSection(&m_debugsec);
}

void CDeviceCmd::DebugCriticalSectionUnlock() 
{
	::LeaveCriticalSection(&m_debugsec);
}
#endif
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::EventCriticalSectionInit() 
{
	if(m_eventsec==NULL)
	{
		m_eventsec = new CRITICAL_SECTION;
		::InitializeCriticalSection(m_eventsec);
	}
}

void CDeviceCmd::EventCriticalSectionTerm() 
{
	if(m_eventsec)
	{
		::DeleteCriticalSection(m_eventsec);
		delete m_eventsec; m_eventsec=NULL;
	}
}

void CDeviceCmd::EventCriticalSectionLock() 
{
	if(m_eventsec)
	{
		::EnterCriticalSection(m_eventsec);
	}
}

void CDeviceCmd::EventCriticalSectionUnlock() 
{
	if(m_eventsec)
	{
		::LeaveCriticalSection(m_eventsec);
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::SerialCriticalSectionInit() 
{
	if(m_serialsec==NULL)
	{
		m_serialsec = new CRITICAL_SECTION;
		::InitializeCriticalSection(m_serialsec);
	}
}

void CDeviceCmd::SerialCriticalSectionTerm() 
{
	if(m_serialsec)
	{
		::DeleteCriticalSection(m_serialsec);
		delete m_serialsec; m_serialsec=NULL;
	}
}

void CDeviceCmd::SerialCriticalSectionLock() 
{
	if(m_serialsec)
	{
		::EnterCriticalSection(m_serialsec);
	}
}

void CDeviceCmd::SerialCriticalSectionUnlock() 
{
	if(m_serialsec)
	{
		::LeaveCriticalSection(m_serialsec);
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::CommandCriticalSectionInit() 
{
	if(m_commandsec==NULL)
	{
		m_commandsec = new CRITICAL_SECTION;
		::InitializeCriticalSection(m_commandsec);
	}
}

void CDeviceCmd::CommandCriticalSectionTerm() 
{
	if(m_commandsec)
	{
		::DeleteCriticalSection(m_commandsec);
		delete m_commandsec; m_commandsec=NULL;
	}
}

void CDeviceCmd::CommandCriticalSectionLock() 
{
	if(m_commandsec)
	{
		::EnterCriticalSection(m_commandsec);
	}
}

void CDeviceCmd::CommandCriticalSectionUnlock() 
{
	if(m_commandsec)
	{
		::LeaveCriticalSection(m_commandsec);
	}
}
//
AQErrorCode::Enum CDeviceCmd::AQNfcOpenState()
{
	return shOpenState;
}
//
AQErrorCode::Enum CDeviceCmd::CreateAQNfcShared(LPVOID lpThreadParameter, SHAREDEVENTFUNC_ROUTINE _sharedfunc)
{
	if(shOpenState==AQErrorCode::Any_Ok)
	{
		//콜백 함수
		sharedfunc=_sharedfunc;
		lpSharedEventTaget=lpThreadParameter;
		//스래드 작동
		NfcSharedThread.Create(NfcSharedThreadProcess, (LPVOID)this);

		//Event 공유 메모리 동기화 객체
		SharedEventMutexInit();
		//Cmd 공유 메모리 동기화 객체
		SharedCmdMutexInit(); 
		//Shared Call Command Status
		SharedCmd = SharedCmdCall::spy;
		//
		sharedrecvcmdkind=AQCmdKind::None;
		//이벤트 객체
		SharedRespEvent.Create();
		return AQErrorCode::Any_Ok;
	}
	return AQErrorCode::Any_E_Resp;
}
//
AQErrorCode::Enum CDeviceCmd::ReleaseAQNfcShared()
{
	if(SharedCmd != SharedCmdCall::none)
	{
		if(NfcSharedThread.IsRunning())
		{
			NfcSharedThread.Release();
		}
		lpSharedEventTaget=NULL;
		SharedCmd = SharedCmdCall::none;
		//이벤트 객체
		SharedRespEvent.Close();
		return AQErrorCode::Any_Ok;
	}
	return AQErrorCode::Any_E_Resp;
}
//
BOOL CDeviceCmd::AQNfcSharedEventStting(byte cmdkind, byte errorcode, byte* _ev, int _evlen)
{
	BOOL b = FALSE;
	switch(SharedCmd)
	{
	case SharedCmdCall::resp:
		{
			SharedEventMutexLock();
			sharedrevccmd[0]=ASCIICode::SYN;
			sharedrevccmd[1]=ASCIICode::SYN;
			sharedrevccmd[2]=cmdkind;
			memcpy(&sharedrevccmd[3], &_evlen, 4);
			sharedrevccmd[7]=errorcode;
			memcpy(&sharedrevccmd[8], _ev, _evlen);
			SharedEventMutexUnlock();
			//공유 CMD(명령) 과 같으면 TRUE
			if(sharedsendcmdkind ==cmdkind)
			{
				SharedCmd = SharedCmdCall::spy;
				b=TRUE;
			}
		}break;
	case SharedCmdCall::spy:
		{
			SharedEventMutexLock();
			sharedrevccmd[0]=ASCIICode::SYN;
			sharedrevccmd[1]=ASCIICode::SYN;
			sharedrevccmd[2]=cmdkind;
			memcpy(&sharedrevccmd[3], &_evlen, 4);
			sharedrevccmd[7]=errorcode;
			memcpy(&sharedrevccmd[8], _ev, _evlen);
			SharedEventMutexUnlock();
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::NfcSharedThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	while (aqdevice->NfcSharedThread.IsRunning()&& aqdevice->NfcSharedThread.WaitForThread(SHAREDEVENTTHREAD_LOOPTIME)==FALSE)
	{
		aqdevice->NfcSharedLoop();
	}
	aqdevice->NfcSharedThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::NfcSharedLoop()
{
	SharedEventMutexLock();
	if(sharedrevccmd[0]==ASCIICode::SYN && sharedrevccmd[1]==ASCIICode::SYN)
	{
		sharedrevccmd[0]=ASCIICode::NUL;
		sharedrevccmd[1]=ASCIICode::NUL;
		sharedrecvcmdkind = (AQCmdKind::Enum)sharedrevccmd[2];
		sharedrevccmd[2]=AQCmdKind::None;

		sharedcmdresplen=0;
		memset(&sharedcmdresp[0], 0, MAX_COMMANDDATA);
		memcpy(&sharedcmdresplen, &sharedrevccmd[3], 4);
		sharedcmdresplen++;
		memcpy(&sharedcmdresp[0], &sharedrevccmd[7], sharedcmdresplen);

		switch(sharedrecvcmdkind)
		{
		case AQCmdKind::NfcOpen:
		case AQCmdKind::NfcClose:
		case AQCmdKind::PollingLoopStart:
		case AQCmdKind::PollingLoopStop:
		case AQCmdKind::SessionClose:
		case AQCmdKind::NdefDataWrite:
		case AQCmdKind::Iso7816Open:
		case AQCmdKind::Iso7816Close:
		case AQCmdKind::NfcIp1Send:
		case AQCmdKind::NppServer:
		case AQCmdKind::NppClient:
		case AQCmdKind::MifareAuth:
		case AQCmdKind::MifareWrite:
		case AQCmdKind::FwUpdateRequest:
		case AQCmdKind::SerialNumberWrite:
		case AQCmdKind::SoftReset:
		case AQCmdKind::LedControl:
			{
				if(sharedfunc!=NULL)
				{
					sharedfunc(lpSharedEventTaget, SharedFuncType::cmd_nonevalue, sharedrecvcmdkind, &sharedcmdresp[0], sharedcmdresplen);
				}
				SharedRespEvent.PulseEvent();
			}break;
		case AQCmdKind::ReadReaderVersion:
		case AQCmdKind::NdefDataRead:
		case AQCmdKind::NfcApduCmdResp:
		case AQCmdKind::Iso7816ApduCmdResp:
		case AQCmdKind::FelicaCmdResp:
		case AQCmdKind::JewelTopazCmdResp:
		case AQCmdKind::Iso15693CmdResp:
		case AQCmdKind::MifareRead:
		case AQCmdKind::SerialNumberRead:
		case AQCmdKind::AqSamInit:
		case AQCmdKind::AqSamVerify:
			{
				if(sharedfunc!=NULL)
				{
					sharedfunc(lpSharedEventTaget, SharedFuncType::cmd_value, sharedrecvcmdkind, &sharedcmdresp[0], sharedcmdresplen);
				}
				SharedRespEvent.PulseEvent();
			}break;
		case AQCmdKind::EventData:
			{
				switch(sharedcmdresp[1])
				{
				case AQPollingEventMode::PollingEventType_Reader:
					{
						AQEventReaderKind::Enum readkind = (AQEventReaderKind::Enum)sharedcmdresp[2];
						if(sharedfunc!=NULL)
						{
							sharedfunc(lpSharedEventTaget, SharedFuncType::event_reader, readkind, &sharedcmdresp[3], sharedcmdresplen-3);
						}
					}break;
				case AQPollingEventMode::PollingEventType_P2p:
					{
						AQEventP2PKind::Enum p2pkind = (AQEventP2PKind::Enum)sharedcmdresp[2];
						if(sharedfunc!=NULL)
						{
							sharedfunc(lpSharedEventTaget, SharedFuncType::event_p2p, p2pkind, &sharedcmdresp[3], sharedcmdresplen-3);
						}
					}break;
				case AQPollingEventMode::PollingEventType_Card:
					{
						AQEventCardKind::Enum cardkind = (AQEventCardKind::Enum)sharedcmdresp[2];
						if(sharedfunc!=NULL)
						{
							sharedfunc(lpSharedEventTaget, SharedFuncType::event_card, cardkind, &sharedcmdresp[3], sharedcmdresplen-3);
						}
					}break;
				}
			}break;
		}
	}
	SharedEventMutexUnlock();
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::SharedEventMutexInit() 
{
	if(hsharedMutex == NULL)
	{
		hsharedMutex = CreateMutex(NULL,FALSE,"AQShared Mutex");
	}
}
void CDeviceCmd::SharedEventMutexLock() 
{
	if(hsharedMutex != NULL)
	{
		WaitForSingleObject(hsharedMutex, INFINITE);
	}
}

void CDeviceCmd::SharedEventMutexUnlock() 
{
	if(hsharedMutex != NULL)
	{
		ReleaseMutex(hsharedMutex);
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::AQNfcSharedCmdThread()
{
	switch(SharedCmd)
	{
	case SharedCmdCall::cmd:
		{
			//스래드 생성
			NfcSharedCmdThread.Create(NfcSharedCmdThreadProcess, (LPVOID)this);
			DWORD dwCode = 0;
			NfcSharedCmdThread.GetExitCode(&dwCode);
			if(dwCode == STILL_ACTIVE)
			{
				SharedCmd=SharedCmdCall::resp;
			}
		}break;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::NfcSharedCmdThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	aqdevice->NfcSharedCmdLoop();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::NfcSharedCmdLoop()
{
	SharedCmdMutexLock();
	if(sharedsendcmd[0]==ASCIICode::SYN && sharedsendcmd[1]==ASCIICode::SYN)
	{
		int datalen=0;
		byte data[MAX_COMMANDDATA]={0,};
		byte CommandData[MAX_COMMANDDATA];
		int  CommandDatalen=MAX_COMMANDDATA;

		sharedsendcmd[0]=ASCIICode::NUL;
		sharedsendcmd[1]=ASCIICode::NUL;
		sharedsendcmdkind = (AQCmdKind::Enum)sharedsendcmd[2];
		sharedsendcmd[2]=AQCmdKind::None;
		switch(sharedsendcmdkind)
		{
		case AQCmdKind::SessionClose:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SessionClose, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>SessionClose");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::NdefDataWrite:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NdefDataWrite, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>NdefDataWrite");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::Iso7816Open:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816Open, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>Iso7816Open");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::Iso7816Close:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816Close, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>Iso7816Close");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::NppServer:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NppServer, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>NppServer");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::NppClient:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NppClient, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>NppClient");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::MifareAuth:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareAuth, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>MifareAuth");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::MifareWrite:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareWrite, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>MifareWrite");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::SerialNumberWrite:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SerialNumberWrite, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>SerialNumberWrite");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::SoftReset:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SoftReset, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>SoftReset");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::NdefDataRead:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NdefDataRead, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>NdefDataRead");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::NfcApduCmdResp:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcApduCmdResp, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>NfcApduCmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::Iso7816ApduCmdResp:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816ApduCmdResp, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>Iso7816ApduCmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::FelicaCmdResp:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::FelicaCmdResp, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>FelicaCmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::JewelTopazCmdResp:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::JewelTopazCmdResp, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>JewelTopazCmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::Iso15693CmdResp:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso15693CmdResp, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>Iso15693CmdResp");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::MifareRead:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareRead, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>MifareRead");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::SerialNumberRead:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SerialNumberRead, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>SerialNumberRead");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::AqSamInit:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::AqSamInit, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>AqSamInit");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		case AQCmdKind::AqSamVerify:
			{
				memcpy(&datalen, &sharedsendcmd[3], 4);
				memcpy(&data[0], &sharedsendcmd[7], datalen);
				makeCommandData(AQStxE::stx_aqformat, AQCmdKind::AqSamVerify, data, datalen, &CommandData[0], CommandDatalen);
#ifdef _STRINGLOG
				CommandStringFunc("@SHAREDCMDNAME>>AqSamVerify");
#endif //_STRINGLOG
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
				nfcserial->sendData(CommandData, CommandDatalen);
			}break;
		}
	}
	SharedCmdMutexUnlock();
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::SharedCmdMutexInit() 
{
	if(hsharedcmdMutex == NULL)
	{
		hsharedcmdMutex = CreateMutex(NULL,FALSE,"AQSharedCmd Mutex");
	}
}
void CDeviceCmd::SharedCmdMutexLock() 
{
	if(hsharedcmdMutex != NULL)
	{
		WaitForSingleObject(hsharedcmdMutex, INFINITE);
	}
}

void CDeviceCmd::SharedCmdMutexUnlock() 
{
	if(hsharedcmdMutex != NULL)
	{
		ReleaseMutex(hsharedcmdMutex);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SharedCommand(AQCmdKind::Enum cmd, byte* senddata, int senddatalen, byte* respdata, int& respdatalen)
{
	AQErrorCode::Enum returnvalue = AQErrorCode::Any_E_Timeout;
	SharedCmdMutexLock();
	sharedsendcmd[0]=ASCIICode::SYN;
	sharedsendcmd[1]=ASCIICode::SYN;
	sharedsendcmd[2]=cmd;

	memcpy(&sharedsendcmd[3], &senddatalen, 4);
	memcpy(&sharedsendcmd[7], &senddata[0], senddatalen);
	SharedCmd=SharedCmdCall::cmd;
	SharedCmdMutexUnlock();

	SharedRespEvent.WaitForEvent(SHAREDCMDRESP_WAITTIMEOUT);
	if(cmd==sharedrecvcmdkind)
	{
		respdatalen=sharedcmdresplen-1;
		memcpy(&respdata[0], &sharedcmdresp[1], respdatalen);
		sharedrecvcmdkind=AQCmdKind::None;
		returnvalue = (AQErrorCode::Enum)sharedcmdresp[0];
	}
	return returnvalue;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SharedCommand(AQCmdKind::Enum cmd, byte* senddata, int senddatalen)
{
	int datalen=0;
	byte data[MAX_COMMANDDATA]={0,};
	return SharedCommand(cmd, senddata, senddatalen, data, datalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SharedCommandResp(AQCmdKind::Enum cmd, byte* senddata, int senddatalen, byte* respdata, int& respdatalen)
{
	return SharedCommand(cmd, senddata, senddatalen, respdata, respdatalen);
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816Openshared(byte samIndex)
{
#ifdef _LOGFILE
	SharedDebugWriteFile(_T("ISO7816Openshared"));
#endif
	int resplen=0;
	byte respdata[MAX_COMMANDDATA]={0,};
	AQErrorCode::Enum error = SharedCommand(AQCmdKind::Iso7816Open, &samIndex, 1, respdata, resplen);
	if(error == AQErrorCode::Any_Ok)
	{
		// 오픈 fd 값 저장
		memcpy(&Iso7816Opendata[0], &respdata[1], 2);
		bISO7816Open=TRUE;
	}
	return error;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816CmdRespShared(byte* cmddata, int len, byte* respdata, int& resplen)
{
#ifdef _LOGFILE
	SharedDebugWriteFile(_T("ISO7816CmdRespShared"));
#endif

	return SharedCommand(AQCmdKind::Iso7816ApduCmdResp, cmddata, len, respdata, resplen);
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816CloseShared()
{
#ifdef _LOGFILE
	SharedDebugWriteFile(_T("ISO7816CloseShared"));
#endif

	int resplen=0;
	byte respdata[MAX_COMMANDDATA]={0,};
	bISO7816Open=FALSE;
	return SharedCommand(AQCmdKind::Iso7816Close, &Iso7816Opendata[1], 1, respdata, resplen);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
//byte samselect[13]={0x00, 0xA4, 0x04, 0x00, 0x08, 0xD4, 0x10, 0x09, 0x31, 0x37, 0x00, 0x00, 0x01};
CString samslectStr = _T("00A4040008D410093137000001");
//byte samcount[5]={0x00, 0xCA, 0x00, 0x02, 0x04};
CString samcountStr = _T("00CA000204");
//byte websend32[] = {0x00, 0x92, 0x00, 0x00, 0x20};
CString websend32Str = _T("0092000020");
//byte resp61[] = {0x00, 0xC0, 0x00, 0x00};
CString resp61Str =  _T("00C00000");
//byte websend16[] = {0x00, 0x94, 0x00, 0x00, 0x10};
CString websend16Str = _T("0094000010");
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetWebLicenseSend32Data(byte samNum, byte* _resp, int& _resplen)
{
	AQErrorCode::Enum error=AQErrorCode::Any_E_Resp;
	if(ISO7816Openshared(samNum)==AQErrorCode::Any_Ok)
	{
		byte sendData[MAX_COMMANDDATA];
		int  sendDatalen=MAX_COMMANDDATA;
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		sendDatalen = CTypeChangHelp::ChangeHexCord(samslectStr, sendData, sendDatalen);
		if(ISO7816CmdRespShared(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			CString str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
#ifdef _LOGFILE
			SharedDebugWriteFile(str9000);
#endif
			CString str61 = str9000.Right(4);
			if(str61.Left(2).Compare(_T("61"))==0)
			{
				sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
				if(ISO7816CmdRespShared(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
				{
					str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
#ifdef _LOGFILE
					SharedDebugWriteFile(str9000);
#endif
				}
			}
			if(str9000.Right(4).Compare(_T("9000"))==0)
			{
				sendDatalen = CTypeChangHelp::ChangeHexCord(websend32Str, sendData, sendDatalen);
				if(ISO7816CmdRespShared(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
				{
					str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
#ifdef _LOGFILE
					SharedDebugWriteFile(str9000);
#endif
					str61 = str9000.Right(4);
					if(str61.Left(2).Compare(_T("61"))==0)
					{
						sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
						if(ISO7816CmdRespShared(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
						{
							str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
#ifdef _LOGFILE
							SharedDebugWriteFile(str9000);
#endif
						}
					}
					if(str9000.Right(4).Compare(_T("9000"))==0)
					{
						_resplen = RespDatalen-3;
						memcpy(&_resp[0], &RespData[1], _resplen); //복사

						CString sendt = CTypeChangHelp::byteToHexbyteValue(_resp, _resplen);
#ifdef _LOGFILE
						SharedDebugWriteFile(sendt);
#endif

						error=AQErrorCode::Any_Ok;
					}

				}
			}
		}
	}
	return error;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetWebLicenseSend16Data(byte* _data, int _len)
{
	AQErrorCode::Enum error=AQErrorCode::Any_E_Resp;
	if(bISO7816Open)
	{
		byte sendData[MAX_COMMANDDATA];
		int  sendDatalen=MAX_COMMANDDATA;
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		sendDatalen = CTypeChangHelp::ChangeHexCord(websend16Str, sendData, sendDatalen);
		memcpy(&sendData[sendDatalen], _data, _len);
		sendDatalen+=_len;
		if(ISO7816CmdRespShared(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			CString str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
#ifdef _LOGFILE
			SharedDebugWriteFile(str9000);
#endif
			CString str61 = str9000.Right(4);
			if(str61.Left(2).Compare(_T("61"))==0)
			{
				sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
				if(ISO7816CmdRespShared(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
				{
					str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
#ifdef _LOGFILE
					SharedDebugWriteFile(str9000);
#endif
				}
			}
			if(str9000.Right(4).Compare(_T("9000"))==0)
			{
				error=AQErrorCode::Any_Ok;
			}
		}
		ISO7816CloseShared();
	}
	return error;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::SharedDebugWriteFile(CString DebugString)
{
	GAFileStream::FolderMake(_T("AQNFCSharedLog"));
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("AQNFCSharedLog/SharedLog-%02d-%02d-%02d.log"),dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour());
	CString Data;
	Data.Format(_T("%02d,%02d,%s\r\n"), dateTime.GetMinute(), dateTime.GetSecond(), DebugString);
	GAFileStream::CreateWriteFile(strtime.GetBuffer(0),(BYTE*)Data.GetBuffer(0), Data.GetLength(), FILE_END);
}