
#include "stdAfx.h"
#include <tchar.h>
#define  MAX_REGDATA 4096
#define  MAX_REGDATABIG 65536
#define  RESP_WAITTIMEOUT 1000
#define  RESPSTOP_WAITTIMEOUT 2000
#define  SOFTRESET_WAITTIMEOUT 3000
#define  RESPAGAIN_WAITTIMEOUT 20000
#define  FWUpdatePolling_WAITTIMEOUT 20000
//Loop 체크 출력 타임 설정
#define SDKCHECKTIME 5000
//Serial Data 받을 크기
#define SERIALMAXDATA 256

//AQ NFC Tag 체크
//#define _AQNFCTAGCHECK

//공유 메모리 정의
// #pragma  data_seg(".shared")
// 
// #pragma data_seg()
// #pragma comment(linker,"/SECTION:.shared,RWS")

//싱글턴 객체
CDeviceCmd* CDeviceCmd::AQdeviceSingle=NULL;
CAQNFCParser* CDeviceCmd::AQNDEFParserSingle=NULL;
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
OpenState(AQErrorCode::Any_E_NotNfcOpen),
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
firmwareupdatefunc(NULL),
FirmUpdateState(FWUpdateCmdEvent::None)
,nfcserial(NULL)
{
	//타임 공유
	GetLocalTime(&oleTime);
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
	SerialCriticalSectionTerm();
	RespFuncFlag=AQCmdKind::None;
	RecvFuncFlag=AQCmdKind::None;
	//컴포트 닫기
	//nfcserial.Close();
	if (nfcserial!=NULL)
	{
		// ------------------
		nfcserial->disconnect();

		// ------------------
		delete nfcserial;
		nfcserial = NULL;
	}
#ifdef _LOGFILE
	if(DebugWriteThread.IsRunning())
	{
		DebugWriteThread.Release();
	}
	DebugCriticalSectionTerm();
#endif
}
//--------------------------------------------------------------
//|
//|NFC 기능 생성 메니저
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::initAQNFC(LPVOID lpThreadParameter)
{
	if(OpenState==AQErrorCode::Any_Ok)
	{
#ifdef _LOGFILE
		ModeLogFunc("NFC Open State!!");
#endif
		return OpenState;
	}
	AQErrorCode::Enum ErrorCode = AQErrorCode::Any_E_NFCParserLoad;
	if(AQNDEFParser.initAQNFCParser((HWND)lpThreadParameter, _T("NFCParser.dll"))==FALSE)
	{
#ifdef _LOGFILE
		EventLogFunc("NFC Parser Load Error!!");
#endif
		return ErrorCode;
	}
	//시리얼포트 생성
	nfcserial = new Tserial_event();
	if (nfcserial!=NULL)
	{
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
		//Ndef Data 저장 버퍼
		memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
		MakeNdefdatalen=0;
		//펌웨어버전 저장 버퍼
		memset(&Moduleversion[0], NULL, MAX_FIRMWAREVERSION);
		Moduleversionlen = 0;
		//COM 포트 레지스트리 검색
		vector<CString> valueString;
		GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
		ActiveComPort="";
		ErrorCode=AQErrorCode::Any_E_NotSerialPort;
		//스래드 작동
		NfcThread.Create(ThreadProcess, (LPVOID)this);
		//이벤트 동기화
		EventCriticalSectionInit(); 
		//
		SerialCriticalSectionInit();
		CmdEventThread.Create(EventThreadProcess, (LPVOID)this);
		RespEvent.Create();
		EventRespEvent.Create();
#ifdef _LOGFILE
		//디버그 출력 스래드
		DebugWriteThread.Create(DebugWriteProcess, (LPVOID)this);
		GAFileStream::FolderMake(_T("AQDeviceLogFile"));
		DebugCriticalSectionInit();
#endif //
		for (int i = (int) valueString.size()-1; i >=0; i--)
		{
			if(valueString[i].Compare(_T("COM1"))!=0&&valueString[i].Compare(_T("COM2"))!=0)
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
					else
					{
						PollingMode=AQPollingEventMode::PollingEventType_FirmwareUpdate;
						FirmUpdatePollingEvent.Create();
						DWORD dw = FirmUpdatePollingEvent.WaitForEvent(FWUpdatePolling_WAITTIMEOUT);
						FirmUpdatePollingEvent.Close();
						if(FirmUpdateState!=FWUpdateCmdEvent::FwUpdateReadyEvent )
						{
							PollingMode=AQPollingEventMode::PollingEventType_None;
							if(NFCAgainOpen()==AQErrorCode::Any_Ok)
							{
								ErrorCode=AQErrorCode::Any_Ok;
								break;
							}
							else
							{
#ifdef _LOGFILE
								AQErrorCodeLogFunc(_T("ERROR! NFC Module Load"));
#endif
							}
						}
						else
						{
#ifdef _LOGFILE
							ModeLogFunc("FW Update Ready");
#endif
							ErrorCode=AQErrorCode::Any_FWUpdateReady;
						}	
					}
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
AQErrorCode::Enum CDeviceCmd::initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc)
{
	if(OpenState==AQErrorCode::Any_Ok)
	{
#ifdef _LOGFILE
		ModeLogFunc("NFC Open State!!");
#endif
		return OpenState;
	}
	AQErrorCode::Enum ErrorCode = AQErrorCode::Any_E_NFCParserLoad;
	if(AQNDEFParser.initAQNFCParser((HWND)lpThreadParameter, _T("NFCParser.dll"))==FALSE)
	{
#ifdef _LOGFILE
		EventLogFunc("NFC Parser Load Error!!");
#endif
		return ErrorCode;
	}
	//시리얼포트 생성
	nfcserial = new Tserial_event();
	if (nfcserial!=NULL)
	{
		nfcserial->setManager(SerialEventManager);
		nfcserial->owner = (void *) this;

		lpEventTaget=lpThreadParameter;
		readfunc=_readfunc;
		p2pfunc=_p2pfunc;
		cardfunc=_cardfunc;
		//AQ 모듈 Read 버퍼 데이터 읽기 버퍼
		memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
		NfcReceivelen=0;
		//Read 데이터를 파싱처리한 버퍼(command, event, firmware 분리)
		memset(&RespData[0], NULL, MAX_COMMANDDATA);
		Resplen=0;
		//에러 출력 데이터 버퍼
		memset(&RespErrorData[0], NULL, MAX_COMMANDDATA);
		RespErrorlen=0;
		//Ndef Data 저장 버퍼
		memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
		MakeNdefdatalen=0;
		//펌웨어버전 저장 버퍼
		memset(&Moduleversion[0], NULL, MAX_FIRMWAREVERSION);
		Moduleversionlen = 0;
		//COM 포트 레지스트리 검색
		vector<CString> valueString;
		GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
		ActiveComPort="";
		ErrorCode=AQErrorCode::Any_E_NotSerialPort;
		//스래드 작동
		NfcThread.Create(ThreadProcess, (LPVOID)this);
		//이벤트 동기화
		EventCriticalSectionInit(); 
		//
		SerialCriticalSectionInit();
		CmdEventThread.Create(EventThreadProcess, (LPVOID)this);
		RespEvent.Create();
		EventRespEvent.Create();
#ifdef _LOGFILE
		//디버그 출력 스래드
		DebugWriteThread.Create(DebugWriteProcess, (LPVOID)this);
		GAFileStream::FolderMake(_T("AQDeviceLogFile"));
		DebugCriticalSectionInit();
#endif //
		for (int i = (int) valueString.size()-1; i >=0; i--)
		{
			if(valueString[i].Compare(_T("COM1"))!=0&&valueString[i].Compare(_T("COM2"))!=0)
			{
				//시리얼 통신
				CString comport = valueString[i];
				int erreur = nfcserial->connect(comport.GetBuffer(0), 115200, SERIAL_PARITY_NONE, 8, true);
				if (!erreur)
				{
					ActiveComPort=valueString[i];
					//NFC Open
					ErrorCode=NFCOpen();
					if(ErrorCode==AQErrorCode::Any_Ok)
					{
						break;
					}
					else
					{
						PollingMode=AQPollingEventMode::PollingEventType_FirmwareUpdate;
						FirmUpdatePollingEvent.Create();
						DWORD dw = FirmUpdatePollingEvent.WaitForEvent(FWUpdatePolling_WAITTIMEOUT);
						FirmUpdatePollingEvent.Close();
						if(FirmUpdateState!=FWUpdateCmdEvent::FwUpdateReadyEvent )
						{
							PollingMode=AQPollingEventMode::PollingEventType_None;
							if(NFCAgainOpen()==AQErrorCode::Any_Ok)
							{
								ErrorCode=AQErrorCode::Any_Ok;
								break;
							}
							else
							{
#ifdef _LOGFILE
								AQErrorCodeLogFunc(_T("ERROR! NFC Module Load"));
#endif
							}
						}
						else
						{
#ifdef _LOGFILE
							ModeLogFunc("FW Update Ready");
#endif
							ErrorCode=AQErrorCode::Any_FWUpdateReady;
						}		
					}
				}
			}
		}
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen)
{
	BOOL b=FALSE;
	memset(&ErrorData[0], 0, ErrorDatalen);
	if(RespErrorlen>0)
	{
		//보낼 데이터(Tag data)
		memcpy(&ErrorData[4], &RespErrorData[0], RespErrorlen);
		ErrorDatalen=RespErrorlen;
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetFirstNFCCardModeSetting(AQPollingCardType::Enum cardmode)
{
	if(FirmUpdateState==FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update Ready");
#endif
		return AQErrorCode::Any_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		if(stop!=AQErrorCode::Any_E_SoftReset)
		{
			return stop;
		}
	}

	//카드 NDEF 데이터를 바꿔야 하기 때문에 넘버가 틀릴 때 Card에 Write 하도록 구성(스래드 안에서 감지)
	AQErrorCode::Enum ErrorCode = PollingSettingStart(AQPollingReaderType::Reader_None, AQPollingP2PType::P2P_None,	cardmode);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Card;
#ifdef _LOGFILE
		ModeLogFunc("Card Mode");
#endif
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
AQErrorCode::Enum CDeviceCmd::SetFirstNFCReaderModeSetting(AQPollingReaderType::Enum readermode)
{
	if(FirmUpdateState==FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update Ready");
#endif
		return AQErrorCode::Any_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		if(stop!=AQErrorCode::Any_E_SoftReset)
		{
			return stop;
		}
	}

	AQErrorCode::Enum ErrorCode = PollingSettingStart(readermode, AQPollingP2PType::P2P_None,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Reader;
#ifdef _LOGFILE
		ModeLogFunc("Reader Mode");
#endif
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
AQErrorCode::Enum CDeviceCmd::SetFirstNFCP2PModeSetting(AQPollingP2PType::Enum p2pmode)
{
	if(FirmUpdateState==FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update Ready");
#endif
		return AQErrorCode::Any_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		if(stop!=AQErrorCode::Any_E_SoftReset)
		{
			return stop;
		}
	}

	AQErrorCode::Enum ErrorCode = PollingSettingStart(AQPollingReaderType::Reader_None, p2pmode,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_P2p;
#ifdef _LOGFILE
		ModeLogFunc("P2P Mode");
#endif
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
AQErrorCode::Enum CDeviceCmd::SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype)
{
	if(FirmUpdateState==FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update Ready");
#endif
		return AQErrorCode::Any_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		if(stop!=AQErrorCode::Any_E_SoftReset)
		{
			return stop;
		}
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
#ifdef _LOGFILE
		ModeLogFunc("Card Mode");
#endif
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
	if(FirmUpdateState==FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update Ready");
#endif
		return AQErrorCode::Any_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		if(stop!=AQErrorCode::Any_E_SoftReset)
		{
			return stop;
		}
	}

	//Reader 콜백함수
	readfunc=_readfunc;
	p2pfunc=NULL;
	cardfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(readermode, AQPollingP2PType::P2P_None,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Reader;
#ifdef _LOGFILE
		ModeLogFunc("Reader Mode");
#endif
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
	if(FirmUpdateState==FWUpdateCmdEvent::FwUpdateReadyEvent)
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update Ready");
#endif
		return AQErrorCode::Any_FWUpdateReady;
	}
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		if(stop!=AQErrorCode::Any_E_SoftReset)
		{
			return stop;
		}
	}

	//P2p 콜백 함수
	p2pfunc=_p2pfunc;
	readfunc=NULL;
	cardfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(AQPollingReaderType::Reader_None, p2ptype,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_P2p;
#ifdef _LOGFILE
		ModeLogFunc("P2P Mode");
#endif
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
AQErrorCode::Enum CDeviceCmd::ModeReset_init()
{
	//먼저 모든 커멘트의 진입 막기
	OpenState=AQErrorCode::Any_E_NotNfcOpen;
	PollingStop();
	NFCClose();
	//컴포트 닫기
	if(nfcserial)
	{
		nfcserial->disconnect();
		// ------------------
		delete nfcserial;
		nfcserial = NULL;
	}
	//
	RespFuncFlag=AQCmdKind::None;
	RecvFuncFlag=AQCmdKind::None;
	//AQ 모듈 Read 버퍼 데이터 읽기 버퍼
	memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
	NfcReceivelen=0;
	//Read 데이터를 파싱처리한 버퍼(command, event, firmware 분리)
	memset(&RespData[0], NULL, MAX_COMMANDDATA);
	Resplen=0;
	memset(&RespErrorData[0], NULL, MAX_COMMANDDATA);
	RespErrorlen=0;
	//펌웨어버전 저장 버퍼
	memset(&Moduleversion[0], NULL, MAX_FIRMWAREVERSION);
	Moduleversionlen = 0;

	AQErrorCode::Enum ErrorCode=AQErrorCode::Any_E_NotSerialPort;
	//COM 포트 레지스트리 검색
	vector<CString> valueString;
	GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
	for (int i = (int) valueString.size()-1; i >=0; i--)
	{
		if(valueString[i].Compare(_T("COM1"))!=0&&valueString[i].Compare(_T("COM2"))!=0)
		{
			//시리얼 통신
			CString comport = valueString[i];
			int erreur = nfcserial->connect(comport.GetBuffer(0), 115200, SERIAL_PARITY_NONE, 8, true);
			if (!erreur)
			{
				ActiveComPort=valueString[i];
				//NFC Open
				ErrorCode=NFCAgainOpen();
				if(ErrorCode==AQErrorCode::Any_Ok)
				{
					break;
				}
			}
		}
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ModeReStart()
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	AQErrorCode::Enum ErrorCode=AQErrorCode::Any_E_NotPolling;
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		ErrorCode = PollingReStart();
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceVersion(byte* version, int& resplen)
{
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
	nfcserial->sendData(&CommandData[0], CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>AQDeviceVersion");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::ReadReaderVersion;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::ReadReaderVersion)
	{
		RespFuncFlag=AQCmdKind::None;
		resplen=0;
		if(RespData[0]<='9')
		{
			memset(&version[0], 0, resplen);
			//펌웨어버전 저장 버퍼
			memset(&Moduleversion[0], NULL, MAX_FIRMWAREVERSION);
			memcpy(&version[0], &RespData[0], Resplen);
			memcpy(&Moduleversion[0], &RespData[0], Resplen);
			resplen=Resplen;
			Moduleversionlen = Resplen;
		}
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetFirmwareVersion(byte* version, int& resplen)
{
	if(Moduleversionlen > 0)
	{
#ifdef _LOGFILE
		CommandStringFunc("@CMDNAME>>GetFirmwareVersion");
#endif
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
	nfcserial->sendData(&CommandData[0], CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>AQAuthSamInit");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::AqSamInit;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>AQAuthVerify");
	CommandLogFunc("CMD", CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::AqSamVerify;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCOpen()
{
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Open
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcOpen, data, 0, &CommandData[0], CommandDatalen);
	nfcserial->sendData(&CommandData[0], CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NFCOpen");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NfcOpen;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::NfcOpen)
	{
		// 오픈 fd 값 저장
		nfcopenfd = RespData[0];
		RespFuncFlag=AQCmdKind::None;
		OpenState = RespErrorCode;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCAgainOpen()
{
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Open
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcOpen, data, 0, &CommandData[0], CommandDatalen);
	nfcserial->sendData(&CommandData[0], CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NFCAgainOpen");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NfcOpen;
	RespEvent.WaitForEvent(RESPAGAIN_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::NfcOpen)
	{
		// 오픈 fd 값 저장
		nfcopenfd = RespData[0];
		RespFuncFlag=AQCmdKind::None;
		OpenState = RespErrorCode;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCClose()
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Close
	data[0]=nfcopenfd;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcClose, data, 1, &CommandData[0], CommandDatalen);
	nfcserial->sendData(&CommandData[0], CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NFCClose");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NfcClose;
	RespEvent.WaitForEvent(RESPSTOP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::NfcClose)
	{
		RespFuncFlag=AQCmdKind::None;
		OpenState = AQErrorCode::Any_E_NotNfcOpen;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen)
{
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
			return AQErrorCode::Any_E_ReqInterface;
		}
		break;
	default:return AQErrorCode::Any_E_ReqInterface;
	}
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SetParameter, senddata, sendcmdlen, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>SetParameter");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::SetParameter;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen)
{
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
			return AQErrorCode::Any_E_ReqInterface;
		}
		break;
	case AQPollingEventMode::PollingEventType_P2p:
		{
			return AQErrorCode::Any_E_ReqInterface;
		}
		break;
	default:return AQErrorCode::Any_E_ReqInterface;
	}
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::GetParameter, senddata, sendcmdlen, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>GetParameter");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::GetParameter;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816Open(byte samIndex)
{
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
	nfcserial->sendData(&CommandData[0], CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>ISO7816Open");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::GetParameter;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	return AQErrorCode::Any_RespTimeout;
}

// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816Close()
{
	if(bISO7816Open==FALSE)
	{
		return AQErrorCode::Any_E_NotNfc7816Open;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &Iso7816Opendata[1], sendcmdlen);

	//NFC Close
	data[0]=nfcopenfd;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816Close, data, sendcmdlen, &CommandData[0], CommandDatalen);
	nfcserial->sendData(&CommandData[0], CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>ISO7816Close");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::Iso7816Close;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::Iso7816Close)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 type을 저장 후 스타트(PollingReStart 호출 시 사용)
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingSettingStart(byte reader, byte p2p, byte card)
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	if(p2p!=0)
	{
#ifdef _LOGFILE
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
#endif
		return AQErrorCode::Any_Ok;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	PollingStartCommand[0]=reader;
	PollingStartCommand[1]=p2p;
	PollingStartCommand[2]=card;
	PollingStartCommand[3]=0;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	ModeSettingAreaLogFunc();
	CommandStringFunc("@CMDNAME>>PollingLoopStart");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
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
#endif
	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStart;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 타입 저장 안함
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingStart(byte reader, byte p2p, byte card)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	ModeSettingAreaLogFunc();
	ModeLogFunc("PollingLoopStart");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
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
#endif
	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStart;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingReStart()
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	ModeSettingAreaLogFunc();
	ModeLogFunc("PollingReStart");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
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
#endif

	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStart;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
#ifdef _LOGFILE
	CString Errorstrtime=_T("");
	Errorstrtime.Format(_T("ERROR! Response Wait Timeout::%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	AQErrorCodeLogFunc(Errorstrtime);
#endif
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingStop()
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	if(PollingMode==AQPollingEventMode::PollingEventType_None)
	{
		return AQErrorCode::Any_Ok;
	}
	PollingMode=AQPollingEventMode::PollingEventType_None;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStop, data, 0, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>PollingStop");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::PollingLoopStop;
	RespEvent.WaitForEvent(RESPSTOP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	if(RespFuncFlag==AQCmdKind::PollingLoopStop)
	{
		RespFuncFlag=AQCmdKind::None;
		if(RespErrorCode==AQErrorCode::Any_Ok)
		{
#ifdef _LOGFILE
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SESSIONClose()
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SessionClose, data, 0, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>SESSIONClose");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::SessionClose;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FELICACmdResp(FelicaCmdType::Enum _cmdtype, byte* _data, int len, byte* respdata, int& resplen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>FELICACmdResp");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::FelicaCmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NfcApduCommand");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif	
	//대기
	RecvFuncFlag=AQCmdKind::NfcApduCmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>JEWELTOPAZCmdResp");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::JewelTopazCmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>ISO15693CmdResp");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::Iso15693CmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	if(bISO7816Open==FALSE)
	{
		return AQErrorCode::Any_E_NotNfc7816Open;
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>ISO7816CmdResp");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::Iso7816ApduCmdResp;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NDEFDataWrite(byte* Ndefdata, int len)
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NdefDataWrite, Ndefdata, len, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NDEFDataWrite");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NdefDataWrite;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NDEFDataRead(byte* respdata, int& resplen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NDEFDataRead");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NdefDataRead;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCIp1Send(byte mi, byte* _data, int len)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NFCIp1Send");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NfcIp1Send;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NPPServer()
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NppServer, data, 0, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NPPServer");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NppServer;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NPPClient(byte* _data, int len)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>NPPClient");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::NppClient;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>MIFAREAuth");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::MifareAuth;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>MIFARERead");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::MifareRead;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>MIFAREWrite");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::MifareWrite;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::LEDControl(LedFParam::Enum fparam, byte ms)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>LEDControl");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::LedControl;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SOFTReset()
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	//먼저 모든 커멘트의 진입 막기
	OpenState=AQErrorCode::Any_E_NotNfcOpen;
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SoftReset, data, 0, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>SOFTReset");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::SoftReset;
	RespEvent.WaitForEvent(SOFTRESET_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
	//먼저 모든 커멘트의 진입 막기 - 복구
	OpenState=AQErrorCode::Any_Ok;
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
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SERIALNumberWrite(byte* number, int numberlen)
{
	if(OpenState!=AQErrorCode::Any_Ok)
	{
		return OpenState;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SerialNumberWrite, number, numberlen, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>SERIALNumberWrite");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::SerialNumberWrite;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SERIALNumberRead(byte* number, int& numberlen)
{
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
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>SERIALNumberRead");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::SerialNumberRead;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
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
int CDeviceCmd::GetNfcLoddingData(byte* data, int& datalen)
{
	//AQ 프로토콜 첫번째 시작값 확인
	if(NfcReceiveData[0]!=AQStxE::stx_aqformat)
	{
		SerialCriticalSectionLock();
		memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
		NfcReceivelen=0;
		SerialCriticalSectionUnlock();
		return 0;
	}
	if(NfcReceivelen>5)
	{
		//가져갈 데이터 버퍼 초기화
		memset(&data[0], NULL, datalen);
		datalen=0;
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
			return datalen;
		}
		else
		{
#ifdef _LOGFILE
			CString strtime=_T("");
			strtime.Format(_T("LESS! DATA:%d/%d>%02d:%02d:%02d<<"),datalen, NfcReceivelen,oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
			RespLogFunc(strtime, NfcReceiveData, NfcReceivelen);
#endif
			Sleep(0);
		}
	}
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

#ifdef _LOGFILE
	static int checktime = 0;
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
			while(NfcReceivelen)
			{
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("<nfcdatalen:%d>%02d:%02d:%02d>>"),NfcReceivelen, oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				ModeLogFunc(strtime);
#endif
				// 받은 데이터 길이
				int datalen=MAX_COMMANDDATA;
				byte data[MAX_COMMANDDATA];
				datalen = GetNfcLoddingData(&data[0], datalen);
				if(datalen>0)
				{
					RespErrorCode = NfcResponseLoop(RespFuncFlag, data, datalen);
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
#endif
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

			// 받은 데이터 길이
			int datalen=MAX_COMMANDDATA;
			byte data[MAX_COMMANDDATA];
			datalen = GetFirmwareUpdateLoddingData(&data[0], datalen);
			if(datalen>0)
			{
				RespErrorCode = FirmwareResponseLoop(RespFirmUpdateFlag, data, datalen);
				switch (RespFirmUpdateFlag)
				{
				case FWUpdateCmdEvent::Fwupdatestart:
				case FWUpdateCmdEvent::Fwupdaterun:
				case FWUpdateCmdEvent::Fwupdatestop:
					{
#ifdef _LOGFILE
						CString strtime=_T("");
						strtime.Format(_T("FIRMRES>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
						RespLogFunc(strtime, data, datalen);
#endif
						FirmwareUpdateRespEvent.PulseEvent();
					}break;
				case FWUpdateCmdEvent::FwUpdateReadyEvent:
					{
#ifdef _LOGFILE
						CString strtime=_T("");
						strtime.Format(_T("FIRMEVENT>%02d:%02d:%02d<<"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
						RespLogFunc(strtime, data, datalen);
						ModeLogFunc("FW Update Ready");
#endif
						FirmUpdateState = FWUpdateCmdEvent::FwUpdateReadyEvent;
						FirmUpdatePollingEvent.PulseEvent();
						FirmwareUpdateRespEvent.PulseEvent();
					}break;
				case FWUpdateCmdEvent::FwUpdateNxpMode:
					{
#ifdef _LOGFILE
						ModeLogFunc("FW Update Ready");
#endif
						FirmUpdateState = FWUpdateCmdEvent::FwUpdateReadyEvent;
						FirmUpdatePollingEvent.PulseEvent();
					}break;
				}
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
			return AQErrorCode::Any_E_ReqInterface;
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
	return (AQErrorCode::Enum)data[4];
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcEventLoop()
{
	BOOL b = FALSE;
	if(OpenState==AQErrorCode::Any_Ok)
	{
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
#ifdef _LOGFILE
									AQErrorCodeLogFunc(_T("Reader ReStart Error"));
#endif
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
			case AQPollingEventMode::PollingEventType_FirmwareUpdate:
				{
					FirmUpdateEventKind::Enum firmkind = (FirmUpdateEventKind::Enum)ev.data[1];
					if(firmwareupdatefunc!=NULL)
					{
						firmwareupdatefunc(lpEventTaget, firmkind, &ev.data[2], ev.datalen-2);
					}
				}break;
			}
			ev.deletedata();
			b = TRUE;
		}
	}
	return b;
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
const CString CDeviceCmd::mau = "00A404000BD4100000004151436F0001";
const CString CDeviceCmd::mode_w_cmd = "00F10100020202";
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
					delete Data; Data = NULL;
				}
				if(lpOutput)
				{
					delete lpOutput; lpOutput=NULL;
				}
			}
		} 
		RegCloseKey(key);
	}
	return valueString.size();
}
//--------------------------------------------------------------
//|
//| Ndef data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveUriDataWrite(NfcHeader::Enum headertype, byte* _uridata, int uridatalen)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_NotConnected;
	if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcUriRecordmakePayloadData(headertype, _uridata, uridatalen, Ndefdata, Ndefdatalen);

		switch(headertype)
		{
		case NfcHeader::header_first:
		case NfcHeader::header4l_first:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_middle:
		case NfcHeader::header4l_middle:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;
			}
			break;
		case NfcHeader::header_full:
		case NfcHeader::header4l_full:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_last:
		case NfcHeader::header4l_last:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;

				switch(PollingMode)
				{
				case AQPollingEventMode::PollingEventType_Card:
					{
						Error = NDEFDataWrite(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				case AQPollingEventMode::PollingEventType_P2p:
					{

						Error = NPPClient(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				}
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
			break;
		}
	}
	return Error;
}
//--------------------------------------------------------------
//|
//| Ndef Mifare data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen)
{
	//마이패어 Write
	if(PollingMode==AQPollingEventMode::PollingEventType_Reader)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcUriRecordmakeMifareWriteData(_uridata, uridatalen, Ndefdata, Ndefdatalen);
		return MIFAREWrite(sector, blocknum, Ndefdata, Ndefdatalen);
	}
	return AQErrorCode::Any_E_NotConnected;
}

//--------------------------------------------------------------
//|
//| Ndef Media "text/" data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveMediaTextDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_NotConnected;
	if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcTnfMediaTypemakePayloadData(headertype, MediaMimetype::mime_text, MimeString, MimeStringlen, payloaddata, payloaddatalen, Ndefdata, Ndefdatalen);

		switch(headertype)
		{
		case NfcHeader::header_first:
		case NfcHeader::header4l_first:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_middle:
		case NfcHeader::header4l_middle:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;
			}
			break;
		case NfcHeader::header_full:
		case NfcHeader::header4l_full:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_last:
		case NfcHeader::header4l_last:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;

				switch(PollingMode)
				{
				case AQPollingEventMode::PollingEventType_Card:
					{
						Error = NDEFDataWrite(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				case AQPollingEventMode::PollingEventType_P2p:
					{

						Error = NPPClient(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				}
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
			break;
		}
	}
	return Error;
}
//--------------------------------------------------------------
//|
//| Ndef Media "Application/" data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveMediaApplicationDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_NotConnected;
	if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcTnfMediaTypemakePayloadData(headertype, MediaMimetype::mime_application, MimeString, MimeStringlen, payloaddata, payloaddatalen, Ndefdata, Ndefdatalen);

		switch(headertype)
		{
		case NfcHeader::header_first:
		case NfcHeader::header4l_first:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_middle:
		case NfcHeader::header4l_middle:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;
			}
			break;
		case NfcHeader::header_full:
		case NfcHeader::header4l_full:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_last:
		case NfcHeader::header4l_last:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;

				switch(PollingMode)
				{
				case AQPollingEventMode::PollingEventType_Card:
					{
						Error = NDEFDataWrite(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				case AQPollingEventMode::PollingEventType_P2p:
					{

						Error = NPPClient(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				}
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
			break;
		}
	}
	return Error;
}
//--------------------------------------------------------------
//|
//| External type
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveExternalDataWrite(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen)
{
	AQErrorCode::Enum Error = AQErrorCode::Any_E_NotConnected;
	if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcExternalRecordmakePayloadData(headertype, tyep, typelen,  payload, payloadlen, Ndefdata, Ndefdatalen);

		switch(headertype)
		{
		case NfcHeader::header_first:
		case NfcHeader::header4l_first:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_middle:
		case NfcHeader::header4l_middle:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;
			}
			break;
		case NfcHeader::header_full:
		case NfcHeader::header4l_full:
			{
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
		case NfcHeader::header_last:
		case NfcHeader::header4l_last:
			{
				//Ndef 데이터를 저장한다
				memcpy(&MakeNdefdata[MakeNdefdatalen], &Ndefdata[0], Ndefdatalen);
				MakeNdefdatalen += Ndefdatalen;

				switch(PollingMode)
				{
				case AQPollingEventMode::PollingEventType_Card:
					{
						Error = NDEFDataWrite(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				case AQPollingEventMode::PollingEventType_P2p:
					{

						Error = NPPClient(MakeNdefdata, MakeNdefdatalen);
					}
					break;
				}
				//Ndef Data 저장 버퍼
				memset(&MakeNdefdata[0], NULL, MAX_COMMANDDATA);
				MakeNdefdatalen=0;
			}
			break;
		}
	}
	return Error;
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
#ifdef _LOGFILE
	CommandStringFunc("@@FunctionName>>GetSamCount");
#endif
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
	return AQErrorCode::Any_E_NFCParserLoad;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceNFCData(char* strData, int maxbuflen) 
{ 
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{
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
	return AQErrorCode::Any_E_NFCParserLoad;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceNFCDataCardWrite(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype) 
{ 
#ifdef _LOGFILE
	CString f = _T("NfcData Hax : ");
	CommandStringFunc(f + strData);
#endif //
#ifdef _AQNFCTAGCHECK
	char* find = strstr(strData, "http://aqtouch.com");
	if(find == NULL)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("URL Check Error"));
#endif
		return AQErrorCode::Any_E_UrlCheck;
	}
#endif//_AQNFCTAGCHECK
	if(OpenState!=AQErrorCode::Any_Ok)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("ERROR! Not NFC Open"));
#endif
		return OpenState;
	}
#ifdef _LOGFILE
	CommandStringFunc("@@FunctionName>>AQDeviceNFCDataCardWrite");
#endif
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{

		if(PollingMode!=AQPollingEventMode::PollingEventType_Card)
		{
			AQErrorCode::Enum stop = PollingStop();
			if(stop!=AQErrorCode::Any_Ok)
			{
				if(stop!=AQErrorCode::Any_E_SoftReset)
				{
					return stop;
				}
			}

			char versionbuff[MAX_FIRMWAREVERSION]={0,};
			int versionlen = MAX_FIRMWAREVERSION;
			if(GetFirmwareVersion((byte*)&versionbuff[0], versionlen)==AQErrorCode::Any_Ok)
			{
				CString verstr(versionbuff, versionlen);
#ifdef _LOGFILE
				CString strtime=_T("");
				strtime.Format(_T("****Firmware_Version:%s>%02d:%02d:%02d*****"), verstr, oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
				EventLogFunc(strtime);
#endif
				//double verdouble = atof(verstr);
				//if(verdouble < 0.59)
				if(verstr.Compare(_T("0.59")) < 0)
				{
#ifdef _LOGFILE
					CommandStringFunc("version <- 0.59");
#endif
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
						AQErrorCode::Enum SoftResetCheck = SetNFCCardMode(_cardfunc, cardtype);
						if(SoftResetCheck==AQErrorCode::Any_E_SoftReset)
						{
							WriteCheck = NDEFDataWrite(Ndefdata, Ndefdatalen);
							switch(WriteCheck)
							{
							case AQErrorCode::Any_Ok:
								{
									//Call back Function Setting
									return SetNFCCardMode(_cardfunc, cardtype);
								}
							default:return WriteCheck;
							}
						}
					}
				}
			default:return WriteCheck;
			}
		}
	}
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! Not NFC Parser DLL Load"));
#endif
	return AQErrorCode::Any_E_NFCParserLoad;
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
		return AQErrorCode::Any_E_UrlCheck;
	}
#endif//_AQNFCTAGCHECK
	if(OpenState!=AQErrorCode::Any_Ok)
	{
#ifdef _LOGFILE
		AQErrorCodeLogFunc(_T("ERROR! Not NFC Open"));
#endif
		return OpenState;
	}
#ifdef _LOGFILE
	CommandStringFunc("@@FunctionName>>AQDeviceNFCDataP2PWrite");
#endif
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
	return AQErrorCode::Any_E_NFCParserLoad;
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
#ifdef _LOGFILE
	CommandStringFunc("@@FunctionName>>AQDeviceNFCDataP2PServer");
#endif
	if(PollingMode!=AQPollingEventMode::PollingEventType_P2p)
	{
		//Call back Function Setting
		AQErrorCode::Enum ErrCheck = SetNFCP2PMode(_p2pfunc, p2ptype);
		if(ErrCheck!=AQErrorCode::Any_Ok)
		{
			return ErrCheck;
		}
	}
	return NPPServer();
#ifdef _LOGFILE
	AQErrorCodeLogFunc(_T("ERROR! Not NFC Parser DLL Load"));
#endif
	return AQErrorCode::Any_E_NFCParserLoad;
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
	return AQErrorCode::Any_E_NFCParserLoad;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateRequest()
{
	if(FirmUpdateState==FWUpdateCmdEvent::FwUpdateReadyEvent )
	{
#ifdef _LOGFILE
		ModeLogFunc("FW Update Ready");
#endif
		return AQErrorCode::Any_Ok;
	}
	//
	byte data[MAX_FIRMWAREUPDATA];
	int datalen = 0;
	memset(data, NULL, MAX_FIRMWAREUPDATA);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::FwUpdateRequest, data, datalen, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>FWUpdateRequest");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//대기
	RecvFuncFlag=AQCmdKind::FwUpdateRequest;
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	RecvFuncFlag=AQCmdKind::None;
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
	if(SOFTReset()==AQErrorCode::Any_Ok)
	{
		return AQErrorCode::Any_E_SoftReset;
	}
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateStart()
{
	if(FirmUpdateState==FWUpdateCmdEvent::None )
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte firmdata[MAX_FIRMWAREDATA];
	int firmdatalen = MAX_FIRMWAREDATA;
	memset(firmdata, NULL, MAX_FIRMWAREDATA);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeFirmwareUpdateCommandData(FWUpdateStxExt::pkt_stx, FWUpdateCmd::Fwupdatestart, firmdata, firmdatalen, FWUpdateStxExt::pkt_ext, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>FWUpdateStart");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//1초 대기
	FirmwareUpdateRespEvent.WaitForEvent(RESP_WAITTIMEOUT);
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
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateRun(byte* data, int len)
{
	if(FirmUpdateState==FWUpdateCmdEvent::None )
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte firmdata[MAX_FIRMWAREDATA];
	int firmdatalen = MAX_FIRMWAREDATA;
	memset(firmdata, NULL, MAX_FIRMWAREDATA);

	//data 카피
	memcpy(&firmdata[0], &data[0], len);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeFirmwareUpdateCommandData(FWUpdateStxExt::pkt_stx, FWUpdateCmd::Fwupdaterun, firmdata, firmdatalen, FWUpdateStxExt::pkt_ext, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>FWUpdateRun");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//1초 대기
	FirmwareUpdateRespEvent.WaitForEvent(RESP_WAITTIMEOUT);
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
	return AQErrorCode::Any_RespTimeout;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FWUpdateStop()
{
	if(FirmUpdateState==FWUpdateCmdEvent::None )
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte firmdata[MAX_FIRMWAREDATA];
	int firmdatalen = MAX_FIRMWAREDATA;
	memset(firmdata, NULL, MAX_FIRMWAREDATA);

	byte CommandData[MAX_FIRMWAREUPDATA];
	int  CommandDatalen=MAX_FIRMWAREUPDATA;

	makeFirmwareUpdateCommandData(FWUpdateStxExt::pkt_stx, FWUpdateCmd::Fwupdatestop, firmdata, firmdatalen, FWUpdateStxExt::pkt_ext, &CommandData[0], CommandDatalen);
	nfcserial->sendData(CommandData, CommandDatalen);
#ifdef _LOGFILE
	CommandStringFunc("@CMDNAME>>FWUpdateStop");
	CString strtime=_T("");
	strtime.Format(_T("CMD>%02d:%02d:%02d>>"), oleTime.wMinute, oleTime.wSecond, oleTime.wMilliseconds/10);
	CommandLogFunc(strtime, CommandData, CommandDatalen);
#endif
	//1초 대기
	FirmwareUpdateRespEvent.WaitForEvent(RESP_WAITTIMEOUT);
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
	return AQErrorCode::Any_RespTimeout;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetFirmwareUpdateMode(FIRMWAREUPDATEEVENTFUNC_ROUTINE _firmwareupdatefunc, char* filename, int filenamelen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_FirmwareUpdate)
	{
		if(FirmUpdateState == FWUpdateCmdEvent::FwUpdateReadyEvent)
		{
			FirmwareUpdateThread.Release();
			FirmwareUpdateRespEvent.Close();
			//
			firmwareupdatefunc = _firmwareupdatefunc;
			memset(FirmwareFileName, NULL, MAX_PATH);
			memcpy(FirmwareFileName, filename, filenamelen);

			//펌웨어 업데이트 요청
			AQErrorCode::Enum ErrorCode = FWUpdateRequest();
			if(ErrorCode==AQErrorCode::Any_Ok)
			{
				PollingMode=AQPollingEventMode::PollingEventType_FirmwareUpdate;
				//펌웨어 업데이트 스래드 생성
				FirmwareUpdateThread.Create(FirmwareUpdateThreadProcess, (LPVOID)this);
				//펌웨어 업데이트 이벤트 생성
				FirmwareUpdateRespEvent.Create();
			}
			return ErrorCode;
		}
		else if(FirmUpdateState == FWUpdateCmdEvent::None)
		{
#ifdef _LOGFILE
			AQErrorCodeLogFunc(_T("ERROR! Firmware Update Request"));
#endif
			return AQErrorCode::Any_E_FWUpdate;
		}
		return AQErrorCode::Any_Ok;
	}
	char versionbuff[MAX_FIRMWAREVERSION];
	int versionlen = MAX_FIRMWAREVERSION;
	if(GetFirmwareVersion((byte*)&versionbuff[0], versionlen)==AQErrorCode::Any_Ok)
	{
		if(versionbuff[versionlen-2]==0 || (versionbuff[versionlen-2]%2)==0)
		{
#ifdef _LOGFILE
			AQErrorCodeLogFunc(_T("ERROR! Not FW Update Version"));
#endif
			return AQErrorCode::Any_E_FWUpdate;
		}
	}

	AQErrorCode::Enum stop = PollingStop();
	if(stop!=AQErrorCode::Any_Ok)
	{
		return stop;
	}

	FirmwareUpdateThread.Release();
	FirmwareUpdateRespEvent.Close();
	//
	firmwareupdatefunc = _firmwareupdatefunc;
	memset(FirmwareFileName, NULL, MAX_PATH);
	memcpy(FirmwareFileName, filename, filenamelen);

	//펌웨어 업데이트 요청
	AQErrorCode::Enum ErrorCode = FWUpdateRequest();
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_FirmwareUpdate;
		//펌웨어 업데이트 스래드 생성
		FirmwareUpdateThread.Create(FirmwareUpdateThreadProcess, (LPVOID)this);
		//펌웨어 업데이트 이벤트 생성
		FirmwareUpdateRespEvent.Create();
	}
	return ErrorCode;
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
	FirmwareUpdateRespEvent.WaitForEvent();
	HANDLE hFile;
	hFile = CreateFileA(FirmwareFileName,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	byte FirmwareEventMsg[MAX_COMMANDDATA];
	int FirmwareEventMsglen;
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
		FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_BinFileLoad;
		FirmwareEventMsglen = 2;
		EventQ.push(EventData(FirmwareEventMsg, FirmwareEventMsglen));
// 		if(firmwareupdatefunc)
// 		{
// 			firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_BinFileLoad, NULL, 0);
// 		}
		DWORD dwRead;
		byte firmdata[MAX_FIRMWAREDATA];
		DWORD firmdatalen;
		firmdatalen = GetFileSize(hFile, NULL);
		if(firmdatalen>0)
		{
			if(FWUpdateStart()==AQErrorCode::Any_Ok)
			{
				FirmUpdateState = FWUpdateCmdEvent::Fwupdatestart;
				FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
				FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_Start;
				FirmwareEventMsglen = 2;
				EventQ.push(EventData(FirmwareEventMsg, FirmwareEventMsglen));
// 				if(firmwareupdatefunc)
// 				{
// 					firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Start, NULL, 0);
// 				}
				UINT loop = 0;
				UINT len;
				FirmUpdateState = FWUpdateCmdEvent::Fwupdaterun;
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
						break;
#ifdef _LOGFILE
					DWORD FirmRunTimeF = GetTickCount();
#endif
					if(FWUpdateRun(&firmdata[0], len)==AQErrorCode::Any_Ok)
					{
						char respondata[MAX_FIRMWAREDATA];
						memset(respondata, NULL, MAX_FIRMWAREDATA);
						sprintf_s(respondata, MAX_FIRMWAREDATA, "Data%d byte to %d byte Upload", firmdatalen, loop);
						size_t respondatalen = strlen(respondata);

						
						memcpy(&FirmwareEventMsg[2], respondata, respondatalen);
						FirmwareEventMsglen=respondatalen+2;
						EventQ.push(EventData(FirmwareEventMsg, FirmwareEventMsglen));
// 						if(firmwareupdatefunc)
// 						{
// 							firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Run, (byte*)respondata, respondatalen);
// 						}
					}
#ifdef _LOGFILE
					DWORD FirmRunTimeL = GetTickCount();
					CString strtime=_T("");
					strtime.Format(_T("FirmRunTime>%d:%d>>"), FirmRunTimeF, FirmRunTimeL);
					CommandStringFunc(strtime);
#endif
				}			
				if(FWUpdateStop()==AQErrorCode::Any_Ok)
				{
					FirmUpdateState = FWUpdateCmdEvent::Fwupdatestop;
					FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
					FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_Stop;
					FirmwareEventMsglen = 2;
					EventQ.push(EventData(FirmwareEventMsg, FirmwareEventMsglen));
// 					if(firmwareupdatefunc)
// 					{
// 						firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Stop, NULL, 0);
// 					}
					//
					if(firmdatalen==loop)
					{
						FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
						FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_Success;
						FirmwareEventMsglen = 2;
						EventQ.push(EventData(FirmwareEventMsg, FirmwareEventMsglen));
// 						if(firmwareupdatefunc)
// 						{
// 							firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_Success, NULL, 0);
// 						}
					}
				}
			}
		}
		else
		{
			FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
			FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_FileSizeZero;
			FirmwareEventMsglen = 2;
			EventQ.push(EventData(FirmwareEventMsg, FirmwareEventMsglen));
// 			if(firmwareupdatefunc)
// 			{
// 				firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_FileSizeZero, NULL, 0);
// 			}
		}
		CloseHandle(hFile);
	}
	FirmUpdateState = FWUpdateCmdEvent::None;
	PollingMode=AQPollingEventMode::PollingEventType_None;
	FirmwareEventMsg[0]=(byte)AQPollingEventMode::PollingEventType_FirmwareUpdate;
	FirmwareEventMsg[1]=(byte)FirmUpdateEventKind::FirmUpate_UpdateComplet;
	FirmwareEventMsglen = 2;
	EventQ.push(EventData(FirmwareEventMsg, FirmwareEventMsglen));
// 	if(firmwareupdatefunc)
// 	{
// 		firmwareupdatefunc(lpEventTaget, FirmUpdateEventKind::FirmUpate_UpdateComplet, NULL, 0);
// 	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
int CDeviceCmd::GetFirmwareUpdateLoddingData(byte* data, int& datalen)
{
	if(NfcReceivelen>0)
	{
		memset(&data[0], NULL, datalen);
		datalen = 4;
		int pos = NfcReceivelen -4;
		SerialCriticalSectionLock();
		memcpy(&data[0], &NfcReceiveData[pos], datalen);
		NfcReceivelen = 0;
		SerialCriticalSectionUnlock();
		return datalen;
	}
	return 0;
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
	//Crc 검증 코드
	// 	byte crcdata = 0;
	// 	FirmwareUpdateComputeCrc(&data[0], readlen-1, crcdata);
	// 	if(data[readlen-1]==crcdata)
	// 	{
	func = (FWUpdateCmdEvent::Enum)data[1];
	return AQErrorCode::Any_Ok;
	//	}
	//에러 코드가 발생할 때 데이터를 모두 출력하게 한다
	memcpy(&RespErrorData[0], &data[0], readlen);
	RespErrorlen=readlen;
	return (AQErrorCode::Enum)AQErrorCode::Any_E_FWUpdate;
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
	CString strtime=_T("");
	strtime.Format(_T("AQDeviceLogFile/Debug-%02d-%02d-%02d.log"),oleTime.wMonth, oleTime.wDay, oleTime.wHour);
	TCHAR fullpath[MAX_PATH];
	memset(&fullpath[0], 0, MAX_PATH);
	_stprintf_s(fullpath,MAX_PATH ,_T("%s"), strtime);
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
			_stprintf_s(buf,MAX_COMMANDDATA ,_T("%s%s\r\n"), de.inout, CTypeChangHelp::byteToHexbyteValue(de.data, de.datalen));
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
	strtime.Format(_T("======================%s============================="),_strtime);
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
	::InitializeCriticalSection(&m_eventsec);
}

void CDeviceCmd::EventCriticalSectionTerm() 
{
	::DeleteCriticalSection(&m_eventsec);
}

void CDeviceCmd::EventCriticalSectionLock() 
{
	::EnterCriticalSection(&m_eventsec);
}

void CDeviceCmd::EventCriticalSectionUnlock() 
{
	::LeaveCriticalSection(&m_eventsec);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::SerialCriticalSectionInit() 
{
	::InitializeCriticalSection(&m_serialsec);
}

void CDeviceCmd::SerialCriticalSectionTerm() 
{
	::DeleteCriticalSection(&m_serialsec);
}

void CDeviceCmd::SerialCriticalSectionLock() 
{
	::EnterCriticalSection(&m_serialsec);
}

void CDeviceCmd::SerialCriticalSectionUnlock() 
{
	::LeaveCriticalSection(&m_serialsec);
}