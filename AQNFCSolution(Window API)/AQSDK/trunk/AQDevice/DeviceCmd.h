
#ifndef __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
/*
	AQ-Module Interface를 함수로 구성한 모듈
	1. 하드웨어인 AQ-Module과 통신하기 위한 Interface
	2. Interface를 이용한 통신 구성
	3. NFC 프로토콜 구성을 위한 작업 스래드
	3. AQ-Module NDEF형식으로 전달하기 위한 작업
	4. AQ-Module 응답에 대한 분석 작업
	5. AQ-Module과 외부 시스템과 연결, NFC 기능을 작동하기 위한 구성
*/
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//Event 응답을 외부로 전달하기 위한 콜백 함수
//Reader Event Func
typedef DWORD (WINAPI *READEREVENTFUNC)(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
typedef READEREVENTFUNC READEREVENTFUNC_ROUTINE;
//P2P Event Func
typedef DWORD (WINAPI *P2PEVENTFUNC)(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
typedef P2PEVENTFUNC P2PEVENTFUNC_ROUTINE;
//Card Event Func
typedef DWORD (WINAPI *CARDEVENTFUNC)(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
typedef CARDEVENTFUNC CARDEVENTFUNC_ROUTINE;
//Update Event Func
typedef DWORD (WINAPI *FIRMWAREUPDATEEVENTFUNC)(LPVOID lpThreadParameter, FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
typedef FIRMWAREUPDATEEVENTFUNC FIRMWAREUPDATEEVENTFUNC_ROUTINE;
//General Func
typedef DWORD (WINAPI *GENERALEVENTFUNC)(LPVOID lpThreadParameter, GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen);
typedef GENERALEVENTFUNC GENERALEVENTFUNC_ROUTINE;
//Shared Func MAKEWORD(a, b) , LOBYTE, HIBYTE
typedef DWORD (WINAPI *SHAREDEVENTFUNC)(LPVOID lpThreadParameter, byte mode, byte kind, byte* eventdata, int eventdatalen);
typedef SHAREDEVENTFUNC SHAREDEVENTFUNC_ROUTINE;
class CDeviceCmd
{
//////////////////////////////////////////////////////////////////////////////////////////
/////////////// event obj //////////////////////////////////////////////////////////////
private:
	struct EventData
	{
		EventData(byte* _data, int _len):
		data(NULL),
		datalen(0)
		{
			if(_data && _len > 0)
			{
				data = new byte[_len+1];
				if(data)
				{
					memset(data, 0, _len+1);
					memcpy(data, _data, _len);
					datalen = _len;
				}
			}
		}
		void deletedata()
		{
			if(data)
			{
				delete [] data; datalen = 0;
			}
		}
		byte* data;
		int datalen;
	};
	//nfc 이벤트 처리 Q
	queue<EventData> EventQ;
////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////// generic obj   ///////////////////////////////////////////////////
private:
	//싱글턴 객체
	static CDeviceCmd* AQdeviceSingle;

	//SDK Log File Name
	CString AQSDKLogFileName;

	//모듈 NFC Open 상태 설정
	AQErrorCode::Enum OpenState;
	//시리얼 통신 클래스
	Tserial_event *nfcserial;
	//시리얼 컴포트 저장
	CString ActiveComPort;
	//이벤트를 받을 클래스 객체
	LPVOID lpEventTaget;
	//
	SYSTEMTIME oleTime;
	//펌웨어 체크 타임
	BOOL bFirmCheck;
	//Zip Name backup
	CString ZipNamebackup;
	//Led 깜빡임 속도 
	byte Ledflickering;
	//
	BOOL bLedSet;
	//Device Check Time
	int checktime;
	//Reg Check Time
	int RegWriteCheckTime;
	//debug folder
	TCHAR DebugFolderPath[MAX_PATH];
/////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////// Log 구성 ///////////////////////////////////////////////////////
private:
#ifdef _LOGFILE
		struct DebugWriteData
		{
			DebugWriteData(CString _str, byte* _data, int _len):
			data(NULL),
			datalen(0),
			inout(_T(""))
			{
				if(_data && _len > 0)
				{
					data = new byte[_len+1];
					if(data)
					{
						memset(data, 0, _len+1);
						memcpy(data, _data, _len);
						datalen = _len;
					}
				}
				inout = _str;
			}
			void deletedata()
			{
				if(data)
				{
					delete [] data; datalen = 0;
				}
			}
			byte* data;
			int datalen;
			CString inout;
		};
	queue<DebugWriteData> DebugQ;
	//AQ Device 프로토콜(시리얼 통신 전송 및 수신) 데이터 출력
	CThread DebugWriteThread;
	//문서 출력을 위한 스래드 객체
	static  DWORD WINAPI DebugWriteProcess(LPVOID lpArg);
	//Debug Log 작성 함수
	void DebugTextWrite();
	//Command Log 함수
	void CommandLogFunc(CString _strtime, byte* CommandData, int CommandDatalen);
	//Response Log 함수
	void RespLogFunc(CString _strtime, byte* CommandData, int CommandDatalen);
	//Log string 함수
	void ModeLogFunc(CString _strtime);
	//Log 함수
	void CommandStringFunc(CString _strtime);
	//Log 함수
	void EventLogFunc(CString _strtime);
	//Log 함수
	void AQErrorCodeLogFunc(CString _strtime);
	//Log 함수
	void ModeSettingAreaLogFunc();
	//Log 함수
	void ModeStopAreaLogFunc();

	//디버그 logfile 동기화
	CRITICAL_SECTION m_debugsec;
	void DebugCriticalSectionInit();
	void DebugCriticalSectionTerm(); 
	void DebugCriticalSectionLock(); 
	void DebugCriticalSectionUnlock(); 
#endif//_LOGFILE

/////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////// synchronization //////////////////////////////////////////////
	//
	//모듈 Event 메시지 동기화
	CRITICAL_SECTION* m_eventsec;
	void EventCriticalSectionInit(); 
	void EventCriticalSectionTerm(); 
	void EventCriticalSectionLock(); 
	void EventCriticalSectionUnlock(); 

	//시리얼 통신 data load
	CRITICAL_SECTION* m_serialsec;
	void SerialCriticalSectionInit();
	void SerialCriticalSectionTerm(); 
	void SerialCriticalSectionLock(); 
	void SerialCriticalSectionUnlock(); 

	//명렁 처리 순서 동기화
	CRITICAL_SECTION* m_commandsec;
	void CommandCriticalSectionInit();
	void CommandCriticalSectionTerm(); 
	void CommandCriticalSectionLock(); 
	void CommandCriticalSectionUnlock(); 
////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////// nfc base obj //////////////////////////////////////////////
	//static const CString mau;
	//static const CString mode_w_cmd;
	//Reader Func
	READEREVENTFUNC_ROUTINE readfunc;
	//P2P Func
	P2PEVENTFUNC_ROUTINE p2pfunc;
	//Reader Func
	CARDEVENTFUNC_ROUTINE cardfunc;
	//PollingStartMode 상태 플래그
	AQPollingEventMode::Enum PollingMode;
	//NFC Open fd
	byte nfcopenfd;
	//Resp Func Code
	AQCmdKind::Enum RespFuncFlag;
	//받을 Func Code
	AQCmdKind::Enum RecvFuncFlag;
	//Resp Error Code
	AQErrorCode::Enum RespErrorCode;
	// AQ 모듈 Read 버퍼 데이터 읽기 버퍼
	byte NfcReceiveData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int NfcReceivelen;
	// Read 데이터를 파싱처리한 버퍼(command, event, firmware 분리)
	byte RespData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int Resplen;
	// 받은 데이터 길이
	byte RespErrorData[MAX_COMMANDDATA];
	int RespErrorlen;
	//Module version 저장 버퍼
	int Moduleversionlen;
	byte Moduleversion[MAX_FIRMWAREVERSION];
	//Resp 이벤트를 받기 위한 스래드
	//NFC Event thread에서 이벤트 사용(응답 이벤트 Open, 등등 함수 타입으로 만든 객체에서 대기 상황에서 호출)
	CEvent RespEvent;
	//NFC Event thread Command에 대한 모든 이벤트를 받는다
	CThread NfcThread;
	//AQ 디바이스에 Target 이 진입했을 때 이벤트 처리를 위한 스래드
	//NfcThread 스래드를 세우면 안되므로 독립적 스래드로 처리하기 위한 객체
	CThread CmdEventThread;
	//CmdEventThread 객체에서 사용하는 이벤트 객체
	CEvent EventRespEvent;

	//메시지 이벤트 윈도우 핸들
	//HWND hWnd;

	//AQ ndef 정의 파서 객체
	CAQNFCParser AQNDEFParser;
	static CAQNFCParser* AQNDEFParserSingle;
	
	//폴링 스타트 타입 저장(ReStart 때 세팅 값 사용)
	byte PollingStartCommand[POLLINGSTARTLEN+1];
	//
	//ISO 7816 Open
	BOOL bISO7816Open;
	//ISO 7816이 오픈 되었을 때 ID 값
	byte Iso7816Opendata[2];

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////// generic function ///////////////////////////////////////////////////////
	//시리얼 포트 찾기
	//
	static size_t GetFindRegKeyEnumValue(HKEY hRKey, TCHAR *pRegName, vector<CString>& valueString);
	//Crc c 코드
	unsigned short UpdateCrc(unsigned char ch, unsigned short* lpwCrc);
	void ComputeCrc(byte *Data, int Length, byte& TransmitFirst, byte& TransmitSecond);
	//Command Data
	UINT makeCommandData(byte stx, byte cmd, byte* data, int datalen, byte* CommandData, int& CommandDatalen);
	//실제 파서할 데이터 추출 함수
	AQErrorCode::Enum GetNfcLoddingData(byte* data, int& datalen);
	//이벤트 루프
	BOOL NfcLoop();
	//이벤트 루프
	BOOL NfcEventLoop();
	//Serial Polling Loop
	AQErrorCode::Enum NfcResponseLoop(AQCmdKind::Enum& func, byte* data, int readlen);
	//클래스 객체를 초기 상태로 복귀
	void Release(void);
	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
	//Event thread 함수
	static  DWORD WINAPI EventThreadProcess(LPVOID lpArg);
	//
	static  void SerialEventManager(uint32 object, uint32 event);
	void SerialCallback(uint32 object, uint32 event);
public:
/////////////////////////////////////////////////////////////////////////////////////
//////////////////  init ////////////////////////////////////////////////////////////
	//AQ device 클래스 인스턴스 생성
	static CDeviceCmd* getInstance();
	//AQ device 클래스 인스턴스 생성
	static CAQNFCParser* getParser();
	//AQ device 클래스 인스턴스 객체 소멸
	static void ReleaseInstance();
	//생성자
	CDeviceCmd(void);
	//소멸자
	~CDeviceCmd(void);
	//NFC 기능 생성 메니저
	AQErrorCode::Enum initAQNFC(LPVOID lpThreadParameter, LPTSTR lic);
	//
	static TCHAR ExternModuleName[MAX_PATH];
//////////////////////////////////////////////////////////////////////////////////////
/////////////////////// nfc base interface //////////////////////////////////////////
	//NFC 함수
	//NFC Open
	AQErrorCode::Enum NFCOpen();
	//NFC Close
	AQErrorCode::Enum NFCClose();
	//Polling Start
	AQErrorCode::Enum PollingSettingStart(byte reader, byte p2p, byte card);
	//Polling Start
	AQErrorCode::Enum PollingStart(byte reader, byte p2p, byte card);
	//Polling ReStart
	AQErrorCode::Enum PollingReStart();
	//Polling Stop
	AQErrorCode::Enum PollingStop();
	//Session close
	AQErrorCode::Enum SESSIONClose();
	//Paramter Set
	AQErrorCode::Enum SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen);
	//Parameter get
	AQErrorCode::Enum GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen);
	//디바이스 버전 채크
	AQErrorCode::Enum AQDeviceVersion(byte* version, int& resplen);
	//디바이스 버전 채크
	AQErrorCode::Enum GetFirmwareVersion(byte* version, int& resplen);
	//AQ Sam 인증값 초기화 함수
	AQErrorCode::Enum AQAuthSamInit(byte* SamAuth, int& SamAuthlen);
	//AQ Sam 서버 인증 확인
	AQErrorCode::Enum AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen);
	//Apdu cmdresp
	AQErrorCode::Enum NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
	//Apdu cmdresp(61 체크)
	AQErrorCode::Enum GetNfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
	//Card Mode 사용 함수
	//Ndef data Write
	AQErrorCode::Enum NDEFDataWrite(byte* Ndefdata, int len);
	//Ndef data Read
	AQErrorCode::Enum NDEFDataRead(byte* respdata, int& resplen);
	//Felica command
	AQErrorCode::Enum FELICACmdResp(FelicaCmdType::Enum _cmdtype, byte* _data, int len, byte* respdata, int& resplen);
	//Jewel command
	AQErrorCode::Enum JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen);
	//ISO15693 command
	AQErrorCode::Enum ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen);
	//ISO7816 open
	AQErrorCode::Enum ISO7816Open(byte samIndex);
	//ISO7816 close
	AQErrorCode::Enum ISO7816Close();
	//ISO7816 command
	AQErrorCode::Enum ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	//ISO 7816 command에 대한 처리 2중처리(61 처리)
	AQErrorCode::Enum GetISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	//P2p 구현 함수
	//
	AQErrorCode::Enum NFCIp1Send(byte mi, byte* _data, int len);
	//Server Mode
	AQErrorCode::Enum NPPServer();
	//Client Mode
	AQErrorCode::Enum NPPClient(byte* _data, int len);
	//Mifare
	//키 인증 함수
	AQErrorCode::Enum MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
	//Data Read 함수
	AQErrorCode::Enum MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
	//Data Write 함수
	AQErrorCode::Enum MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);
	//Led Control sm : 깜빡임 속도 인자값 * 100ms, 0이면 내부 자동(랜덤)
	AQErrorCode::Enum LEDControl(LedFParam::Enum fparam, byte ms);
	//Soft Reset
	AQErrorCode::Enum SOFTReset();
	//Serial Number Write
	AQErrorCode::Enum SERIALNumberWrite(byte* number, int numberlen);
	//Serial Number Read
	AQErrorCode::Enum SERIALNumberRead(byte* number, int& numberlen);
//////////////////////////////////////////////////////////////////////////////////////////////
///////////////// nfc custom interface //////////////////////////////////////////////////////
	//Card Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype);
	//Reader Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte readermode);
	//P2P Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype);
	//Sam count 확인
	AQErrorCode::Enum GetSamCount(byte samIndex, int& _count);
	//NDEF를 구성하기 위한 함수
	AQErrorCode::Enum CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
	//NDEF를 구성 및 Write
	AQErrorCode::Enum AQDeviceNFCData(char* strData, int maxbuflen);
	//카드 모드 NFC Write 함수
	AQErrorCode::Enum AQDeviceNFCDataCardWrite(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype);
	//P2P 모드 NFC Write 함수
	AQErrorCode::Enum AQDeviceNFCDataP2PWrite(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype);
	//P2P 모드 NFC Server 함수
	AQErrorCode::Enum AQDeviceNFCDataP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype);
	// NDEF 파싱 함수
	AQErrorCode::Enum NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen);
//////////////////////////////////////////////////////////////////////////////////////////////
///////////////// firmware update  //////////////////////////////////////////////////////////
private:
	//펌웨어 업데이트 준비가 완료 되었을 때(파일 및 스래드, 객체 생성이 완료된 상태에서)
	FWUpdateCmdEvent::Enum ReadyState;
	//
	char FirmwareFileName[MAX_PATH];
	//Reader Func
	FIRMWAREUPDATEEVENTFUNC_ROUTINE firmwareupdatefunc;
	//Resp Func Code
	FWUpdateCmdEvent::Enum RespFirmUpdateFlag;
	//
	FWUpdateCmdEvent::Enum recvFirmUpdateFlag;
	//Firmware update 스래드
	CThread FirmwareUpdateThread;
	//Firware update 이벤트
	CEvent FirmwareUpdateRespEvent;
	//Firmware Update thread 함수
	static  DWORD WINAPI FirmwareUpdateThreadProcess(LPVOID lpArg);
	//Firmware Response Loop
	AQErrorCode::Enum FirmwareResponseLoop(FWUpdateCmdEvent::Enum& func, byte* data, int readlen);
	//
	AQErrorCode::Enum GetFirmwareUpdateLoddingData(byte* data, int& datalen);
	//이벤트 루프
	void FirmwareUpdateLoop();
	//firmware update Crc c 코드
	void FirmwareUpdateComputeCrc(byte *Data, int Length, byte& crcdate);
	//firmware update command data
	UINT makeFirmwareUpdateCommandData(byte stx, byte cmd, byte* data, int datalen, byte ext, byte* CommandData, int& CommandDatalen);

public:
	//Firmware Update 세팅 함수
	AQErrorCode::Enum SetFirmwareUpdateMode(FIRMWAREUPDATEEVENTFUNC_ROUTINE _firmwareupdatefunc, char* filename, int filenamelen);
	//Firmware Update 요청 함수
	AQErrorCode::Enum FWUpdateRequest();
	//Firmware Update Start
	AQErrorCode::Enum FWUpdateStart();
	//Firmware Update Run(데이터를 계속 전달)
	AQErrorCode::Enum FWUpdateRun(byte* data, int len);
	//Firmware Update Stop
	AQErrorCode::Enum FWUpdateStop();
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////// Shared obj ///////////////////////////////////////////////////////
private:
	//모듈 Shared cmd 메시지 동기화
	HANDLE hsharedcmdMutex;
	void SharedCmdMutexInit(); 
	void SharedCmdMutexLock(); 
	void SharedCmdMutexUnlock(); 
	//모듈 Shared Event 메시지 동기화
	HANDLE hsharedMutex;
	void SharedEventMutexInit(); 
	void SharedEventMutexLock(); 
	void SharedEventMutexUnlock(); 
	//NFC Shared Event
	CEvent SharedRespEvent;
	//
	AQCmdKind::Enum sharedrecvcmdkind;
	//
	AQCmdKind::Enum sharedsendcmdkind;
	//
	int sharedcmdresplen;
	byte sharedcmdresp[MAX_COMMANDDATA];
	//공유 메모리 변수
	//받기 위한 메모리
	static byte sharedrevccmd[MAX_COMMANDDATA];
	//AQ Device 연결 상태 플래그
	static AQErrorCode::Enum shOpenState;
	//Shared cmd call flage
	static SharedCmdCall::Enum SharedCmd;
	//보내기 위한 메모리
	static byte sharedsendcmd[MAX_COMMANDDATA];
	//자신
	LPVOID lpSharedEventTaget;
	SHAREDEVENTFUNC_ROUTINE sharedfunc;
	//Nfc shared 스래드(받기 위한 메모리 스래드)
	CThread NfcSharedThread;
	//Nfc Shared thread 함수
	static  DWORD WINAPI NfcSharedThreadProcess(LPVOID lpArg);
	//루프
	void NfcSharedLoop();
	//
	BOOL AQNfcSharedEventStting(byte cmdkind, byte errorcode, byte* _ev, int _evlen);
	//
	//Nfc Shared Command 스래드
	CThread NfcSharedCmdThread;
	//Nfc Shared thread 함수
	static  DWORD WINAPI NfcSharedCmdThreadProcess(LPVOID lpArg);
	//루프
	void NfcSharedCmdLoop();
	//Shared Cmd Thread Make Call
	void AQNfcSharedCmdThread();
	//
	AQErrorCode::Enum SharedCommand(AQCmdKind::Enum cmd, byte* senddata, int senddatalen, byte* respdata, int& respdatalen);
public:
/////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////// Shared interface ////////////////////////////////////////////
	//
	AQErrorCode::Enum AQNfcOpenState();
	//
	AQErrorCode::Enum CreateAQNfcShared(LPVOID lpThreadParameter, SHAREDEVENTFUNC_ROUTINE _sharedfunc);
	//
	AQErrorCode::Enum ReleaseAQNfcShared();
	//
	AQErrorCode::Enum SharedCommand(AQCmdKind::Enum cmd, byte* senddata, int senddatalen);
	//
	AQErrorCode::Enum SharedCommandResp(AQCmdKind::Enum cmd, byte* senddata, int senddatalen, byte* respdata, int& respdatalen);
	//
	AQErrorCode::Enum ISO7816Openshared(byte samIndex);
	//
	AQErrorCode::Enum ISO7816CmdRespShared(byte* cmddata, int len, byte* respdata, int& resplen);
	//
	AQErrorCode::Enum ISO7816CloseShared();
	//
	AQErrorCode::Enum GetWebLicenseSend32Data(byte samNum, byte* _resp, int& _resplen);
	//
	AQErrorCode::Enum GetWebLicenseSend16Data(byte* _data, int _len);
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////// Delay ///////////////////////////////////////////////////////////
private:
	struct NfcDelayData
	{
		NfcDelayData(NfcDelayCode::Enum _code, P2PEVENTFUNC_ROUTINE _p2pfunc, byte _settype, char* _data, int _len, int _delay):
		data(NULL),
		datalen(0),
		code(NfcDelayCode::nfcdelaycode_none),
		p2pfunc(NULL),
		cardfunc(NULL),
		readfunc(NULL),
		genfunc(NULL),
		settype(0),
		lpEventTaget(NULL)
		{
			if(_data && _len > 0)
			{
				data = new char[_len+1];
				if(data)
				{
					memset(data, 0, _len+1);
					memcpy(data, _data, _len);
					datalen = _len;
				}
			}
			delalyTime=_delay;
			code=_code;
			p2pfunc=_p2pfunc;
			settype=_settype;
		}
		NfcDelayData(NfcDelayCode::Enum _code, CARDEVENTFUNC_ROUTINE _cardfunc, byte _settype, char* _data, int _len, int _delay):
		data(NULL),
		datalen(0),
		code(NfcDelayCode::nfcdelaycode_none),
		p2pfunc(NULL),
		cardfunc(NULL),
		readfunc(NULL),
		genfunc(NULL),
		settype(0),
		lpEventTaget(NULL)
		{
			if(_data && _len > 0)
			{
				data = new char[_len+1];
				if(data)
				{
					memset(data, 0, _len+1);
					memcpy(data, _data, _len);
					datalen = _len;
				}
			}
			delalyTime=_delay;
			code=_code;
			cardfunc=_cardfunc;
			settype=_settype;
		}
		NfcDelayData(NfcDelayCode::Enum _code, READEREVENTFUNC_ROUTINE _readfunc, byte _settype, int _delay):
		data(NULL),
		datalen(0),
		code(NfcDelayCode::nfcdelaycode_none),
		p2pfunc(NULL),
		cardfunc(NULL),
		readfunc(NULL),
		genfunc(NULL),
		settype(0),
		lpEventTaget(NULL)
		{
			delalyTime=_delay;
			code=_code;
			readfunc=_readfunc;
			settype=_settype;
		}
		NfcDelayData(NfcDelayCode::Enum _code, GENERALEVENTFUNC_ROUTINE _genfunc, byte _settype, int _delay):
		data(NULL),
		datalen(0),
		code(NfcDelayCode::nfcdelaycode_none),
		p2pfunc(NULL),
		cardfunc(NULL),
		readfunc(NULL),
		genfunc(NULL),
		settype(0),
		lpEventTaget(NULL)
		{
			delalyTime=_delay;
			code=_code;
			genfunc=_genfunc;
		}
		NfcDelayData(NfcDelayCode::Enum _code, LPVOID _lpEventTaget, GENERALEVENTFUNC_ROUTINE _genfunc, byte _settype, int _delay):
		data(NULL),
		datalen(0),
		code(NfcDelayCode::nfcdelaycode_none),
		p2pfunc(NULL),
		cardfunc(NULL),
		readfunc(NULL),
		genfunc(NULL),
		settype(0),
		lpEventTaget(NULL)
		{
			delalyTime=_delay;
			code=_code;
			genfunc=_genfunc;
			lpEventTaget=_lpEventTaget;
		}
		NfcDelayData(NfcDelayCode::Enum _code, GENERALEVENTFUNC_ROUTINE _genfunc, char* _data, int _len, int _delay):
		data(NULL),
		datalen(0),
		code(NfcDelayCode::nfcdelaycode_none),
		p2pfunc(NULL),
		cardfunc(NULL),
		readfunc(NULL),
		genfunc(NULL),
		settype(0),
		lpEventTaget(NULL)
		{
			if(_data && _len > 0)
			{
				data = new char[_len+1];
				if(data)
				{
					memset(data, 0, _len+1);
					memcpy(data, _data, _len);
					datalen = _len;
				}
			}
			delalyTime=_delay;
			code=_code;
			genfunc=_genfunc;
		}
		void deletedata()
		{
			if(data)
			{
				delete [] data; data=NULL; datalen = 0;
			}
			code=NfcDelayCode::nfcdelaycode_none;
			delalyTime=0;
			p2pfunc=NULL;
			cardfunc=NULL;
			readfunc=NULL;
			genfunc=NULL;
			settype=0;
			lpEventTaget=NULL;
		}
		//mode type
		NfcDelayCode::Enum code;
		//delay time
		DWORD delalyTime;
		//
		P2PEVENTFUNC_ROUTINE p2pfunc;
		//
		CARDEVENTFUNC_ROUTINE cardfunc;
		//
		READEREVENTFUNC_ROUTINE readfunc;
		//
		GENERALEVENTFUNC_ROUTINE genfunc;
		//write data
		char* data;
		int datalen;
		//type
		byte settype;
		//parent point
		LPVOID lpEventTaget;
	};
	//Nfc delay 스래드
	CThread NfcDelayThread;
	//data
	NfcDelayData* nfcdelaydata;
	//NfcDelay thread 함수
	static  DWORD WINAPI NfcDelayThreadProcess(LPVOID lpArg);
	//루프
	void NfcDelayLoop();
public:
////////////////////////////////////////////////////////////////////////////////////
////////////////////////// delay interface ////////////////////////////////////////
////////////////////전에 보낸 command와 시간차를 주기 위한 함수 //////////////////
	//P2P서버 설정
	AQErrorCode::Enum AQNfcDelayP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay);
	//P2P 클라이언트 설정
	AQErrorCode::Enum AQNfcDelayP2PClient(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay);
	//Card Mode 설정
	AQErrorCode::Enum AQNfcDelayCard(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype, int delay);
	//Read Mode 설정
	AQErrorCode::Enum AQNfcDelayReader(READEREVENTFUNC_ROUTINE _readerfunc, byte readertype, int delay);
	//Polling Stop 설정
	AQErrorCode::Enum AQNfcDelayPollingStop(GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
	//NFC 기능 생성 메니저
	AQErrorCode::Enum initDelayAQNFC(LPVOID lpThreadParameter, LPTSTR lic, GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
	//Zip 설정
	AQErrorCode::Enum AQNfcDelayLogZip(char* strData, int maxbuflen, GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
	// strData[0] : LedFParam 값    , strData[1] : ms 단위 시간(깜빡이는 시간)
	AQErrorCode::Enum AQNfcDelayLed(char* strData, int maxbuflen, GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
	//NFC Open
	AQErrorCode::Enum AQNfcDelayNfcOpen(GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
///////////////////////임시 디버그 Log 생성/////////////////////////////////////////////////////////////
	static void SharedDebugWriteFile(CString DebugString);
};
#endif// __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__