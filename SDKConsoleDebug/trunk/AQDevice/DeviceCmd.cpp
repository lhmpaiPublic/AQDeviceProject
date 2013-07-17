
#include <stdio.h>
#include <Windows.h>
#include <string.h>
#include "AQCmdformat.h"
#include "DeviceCmd.h"
#include "../Serial/Serial.h"
#include "../BaseClass/GenericThread.h"
#include "../BaseClass/Synchronization.h"
#include "../NfcDataParser/NfcTnfMediaType.h"
#include "../NfcDataParser/NfcUriRecord.h"

#define MAX_COMMANDDATA 1026
#define POLLINGSTARTLEN 3
//스래드 루프 타임
#define THREAD_LOOPTIME 200
//샘카운트 추출할 command 값
//샘선택 명령
unsigned char samselect[13]={0x00, 0xA4, 0x04, 0x00, 0x08, 0xD4, 0x10, 0x09, 0x31, 0x37, 0x00, 0x00, 0x01};
//샘 Get count 명령
unsigned char samcount[5]={0x00, 0xCA, 0x00, 0x02, 0x04};

typedef struct _DeviceMember{
	//Reader Func
	READEREVENTFUNC_ROUTINE readfunc;
	//P2P Func
	P2PEVENTFUNC_ROUTINE p2pfunc;
	//Reader Func
	CARDEVENTFUNC_ROUTINE cardfunc;
	//이벤트를 받을 클래스 객체
	void* lpEventTaget;

	//PollingStartMode 상태 플래그
	AQPollingEventMode PollingMode;
	//NFC Open fd
	unsigned char nfcopenfd;
	//Resp Func Code
	AQCmdKind RespFuncFlag;
	//Resp Error Code
	AQErrorCode RespErrorCode;
	// 받은 데이터 길이
	unsigned char NfcReceiveData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int NfcReceivelen;
	// 받은 데이터 길이
	unsigned char RespData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int Resplen;
	// 받은 데이터 길이
	unsigned char RespErrorData[MAX_COMMANDDATA];
	int RespErrorlen;
	//시리얼 컴포트 저장
	char ActiveComPort[64];
	//폴링 스타트 타입 저장(ReStart 때 세팅 값 사용)
	unsigned char PollingStartCommand[POLLINGSTARTLEN+1];
	//NFC Open이 되어 있는가? 시리얼 포트를 연결하고 NFC Open한다
	bool bNFCOpen;
	//ISO 7816 Open
	bool bISO7816Open;
	//ISO 7816이 오픈 되었을 때 ID 값
	unsigned char Iso7816Opendata[2];
	//시리얼 포트 객체
	SerialMember GSerial;
	//Resp 이벤트를 받기 위한 스래드
	//NFC Event thread에서 이벤트 사용(응답 이벤트 Open, 등등 함수 타입으로 만든 객체에서 대기 상황에서 호출)
	HANDLE RespEvent;
	//NFC Event thread Command에 대한 모든 이벤트를 받는다
	GenericThreadMember NfcThread;
	//AQ 디바이스에 Target 이 진입했을 때 이벤트 처리를 위한 스래드
	//NfcThread 스래드를 세우면 안되므로 독립적 스래드로 처리하기 위한 객체
	GenericThreadMember CmdEventThread;
	//CmdEventThread 객체에서 사용하는 이벤트 객체
	HANDLE EventRespEvent;

}DeviceMember;

typedef struct _NFCBufferd{
	//NFC Open
	unsigned char senddata[MAX_COMMANDDATA];
	unsigned char CommandData[MAX_COMMANDDATA];
	int  sendlen;
	int  CommandDatalen;
}NFCBufferd;

static DeviceMember AQDevice;
static NFCBufferd LocalBuff;
//--------------------------------------------------------------
//|
//|내부 함수
//|
//---------------------------------------------------------------
//Crc c 코드
unsigned short UpdateCrc(unsigned char ch, unsigned short* lpwCrc);
void ComputeCrc(unsigned char *Data, int Length, unsigned char& TransmitFirst, unsigned char& TransmitSecond);

//Command Data
unsigned int makeCommandData(unsigned char stx, unsigned char cmd, unsigned char* data, int datalen, unsigned char* CommandData, int& CommandDatalen);
//실제 파서할 데이터 추출 함수
int GetNfcLoddingData(unsigned char* data, int& datalen);
//이벤트 루프
bool NfcLoop();
//이벤트 루프
bool NfcEventLoop(HANDLE hEvent=NULL);
//Serial Polling Loop
AQErrorCode NfcResponseLoop(AQCmdKind& func, unsigned char* data, int readlen);

//클래스 객체를 초기 상태로 복귀
void Release(void);

//NFC Open
AQErrorCode NFCOpen();
//NFC Close
AQErrorCode NFCClose();
//Polling Start
AQErrorCode PollingSettingStart(unsigned char reader, unsigned char p2p, unsigned char card);
//Polling Start
AQErrorCode PollingStart(unsigned char reader, unsigned char p2p, unsigned char card);
//Polling ReStart
AQErrorCode PollingReStart();
//Polling Stop
AQErrorCode PollingStop();
//Session close
AQErrorCode SESSIONClose();
//thread 함수
static unsigned int __stdcall ThreadProcess(void* lpArg);
//Event thread 함수
static  unsigned int __stdcall EventThreadProcess(void* lpArg);

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void AQCmd_Release(void)
{
	//스래드 닫기
	Thread_Release(&AQDevice.NfcThread);
	Thread_Release(&AQDevice.CmdEventThread);
	//이벤트 닫기
	GEvent_Close(AQDevice.RespEvent);
	GEvent_Close(AQDevice.EventRespEvent);

	if(AQDevice.bNFCOpen==TRUE)
	{
		//전역 객체 초기화
		memset(&AQDevice, 0, sizeof(DeviceMember));
		AQDevice.RespFuncFlag=None;
		AQDevice.PollingMode=PollingEventType_None;
		AQDevice.RespEvent=INVALID_HANDLE_VALUE;
		AQDevice.EventRespEvent=INVALID_HANDLE_VALUE;
		//
		memset(&LocalBuff, 0, sizeof(NFCBufferd));
	}
	//시리얼 포트 닫기
	Serial_Close(&AQDevice.GSerial);
}
//--------------------------------------------------------------
//|
//|NFC 기능 생성 메니저
//|
//---------------------------------------------------------------
AQErrorCode initAQNFC(char* nPort, void* lpThreadParameter)
{

	AQErrorCode ErrorCode = Any_E_None;
	if(AQDevice.bNFCOpen==TRUE)
	{
		ErrorCode = Any_Ok; return ErrorCode;;
	}
	memset(&AQDevice, 0, sizeof(DeviceMember));
	AQDevice.RespFuncFlag=None;
	AQDevice.PollingMode=PollingEventType_None;
	AQDevice.RespEvent=INVALID_HANDLE_VALUE;
	AQDevice.EventRespEvent=INVALID_HANDLE_VALUE;
	//
	memset(&LocalBuff, 0, sizeof(NFCBufferd));

 	AQDevice.lpEventTaget=lpThreadParameter;
// 	//COM 포트 레지스트리 검색
// 	//에러 출력 데이터 버퍼
 	memset(&AQDevice.RespErrorData[0], NULL, MAX_COMMANDDATA);
 	AQDevice.RespErrorlen=0;
	//시리얼 포트 저장
 	memcpy(&AQDevice.ActiveComPort[0], &nPort[0], strlen(nPort));
 	ErrorCode=Any_E_NotSerialPort;
	//시리얼 통신
	if(Serial_Open(&AQDevice.GSerial, AQDevice.ActiveComPort))
	{
		//스래드 작동
		Thread_Creat(&AQDevice.NfcThread, (LPTHREAD_START_ROUTINE)ThreadProcess, (LPVOID)&AQDevice.NfcThread, THREAD_PRIORITY_NORMAL);
		Thread_Creat(&AQDevice.CmdEventThread, (LPTHREAD_START_ROUTINE)EventThreadProcess, (LPVOID)&AQDevice.CmdEventThread, THREAD_PRIORITY_NORMAL);
		GEvent_Create(AQDevice.RespEvent);
		GEvent_Create(AQDevice.EventRespEvent);
		//NFC Open
		ErrorCode=Any_E_NotNfcOpen;
		if(NFCOpen()==Any_Ok)
		{
			ErrorCode=Any_Ok;
		}
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
bool GetNFCCommandErrorData(unsigned char* ErrorData, unsigned int& ErrorDatalen)
{
	bool b=false;
	memset(&ErrorData[0], 0, ErrorDatalen);
	if(AQDevice.Resplen>0)
	{
		//보낼 데이터(Tag data
		memcpy(&ErrorData[4], &AQDevice.RespErrorData[0], AQDevice.RespErrorlen);
		ErrorDatalen=AQDevice.RespErrorlen;
		b=true;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc)
{
	AQErrorCode ErrorCode=Any_E_None;
	if(AQDevice.PollingMode!=PollingEventType_None)
	{
		PollingStop();AQDevice.PollingMode=PollingEventType_None;
	}
	//Card 콜백함수
	AQDevice.cardfunc=_cardfunc;
	ErrorCode = PollingSettingStart(Reader_None, P2P_None,	Card_Hostcard);
	//카드 NDEF 데이터를 바꿔야 하기 때문에 넘버가 틀릴 때 Card에 Write 하도록 구성(스래드 안에서 감지)
	if(ErrorCode==Any_Ok)
	{
		AQDevice.PollingMode=PollingEventType_Card;
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, AQPollingReaderType readermode)
{
	AQErrorCode ErrorCode=Any_E_None;
	if(AQDevice.PollingMode!=PollingEventType_None)
	{
		PollingStop();AQDevice.PollingMode=PollingEventType_None;
	}
	//Reader 콜백함수
	AQDevice.readfunc=_readfunc;
	ErrorCode = PollingSettingStart(readermode, P2P_None,	Card_None);
	if(ErrorCode==Any_Ok)
	{
		AQDevice.PollingMode=PollingEventType_Reader;
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc)
{
	AQErrorCode ErrorCode=Any_E_None;
	if(AQDevice.PollingMode!=PollingEventType_None)
	{
		PollingStop();AQDevice.PollingMode=PollingEventType_None;
	}
	//P2p 콜백 함수
	AQDevice.p2pfunc=_p2pfunc;
	ErrorCode = PollingSettingStart(Reader_None, P2P_424Kactive, Card_None);
	if(ErrorCode==Any_Ok)
	{
		AQDevice.PollingMode=PollingEventType_P2p;
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode AQDeviceVersion(unsigned char* version, int& resplen)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	LocalBuff.sendlen=0;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	//NFC Verson
	makeCommandData(stx_aqformat, ReadReaderVersion, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==ReadReaderVersion)
	{
		AQDevice.RespFuncFlag=None;
		//Resp version Data 초기화
		memset(version, NULL, resplen);
		resplen=0;
		if(AQDevice.RespData[0]<='9')
		{
			memcpy(&version[0], &AQDevice.RespData[0], AQDevice.Resplen);
			resplen=AQDevice.Resplen;
		}
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode NFCOpen()
{
	//NFC Open
	LocalBuff.sendlen=0;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	makeCommandData(stx_aqformat, NfcOpen, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);

	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NfcOpen)
	{
		// 오픈 fd 값 저장
		AQDevice.nfcopenfd = AQDevice.RespData[0];
		AQDevice.bNFCOpen=true;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode NFCClose()
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//NFC Close
	LocalBuff.senddata[0]=AQDevice.nfcopenfd;
	LocalBuff.sendlen=1;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(stx_aqformat, NfcClose, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);

	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NfcClose)
	{
		AQDevice.RespFuncFlag=None;
		AQDevice.bNFCOpen=false;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode ISO7816Open(unsigned char samIndex)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//ISO7816 Open
	LocalBuff.senddata[0]=samIndex;
	LocalBuff.sendlen=1;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	//NFC ISO7816Open
	makeCommandData(stx_aqformat, Iso7816Open, LocalBuff.senddata, LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==Iso7816Open)
	{
		// 오픈 fd 값 저장
		memcpy(&AQDevice.Iso7816Opendata[0], &AQDevice.RespData[0], 2);
		AQDevice.bISO7816Open=true;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}

// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode ISO7816Close()
{
	if(AQDevice.bISO7816Open==false)
	{
		return Any_E_NotNfc7816Open;
	}
	//fd
	LocalBuff.senddata[0]=AQDevice.Iso7816Opendata[1];
	LocalBuff.sendlen=1;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(stx_aqformat, Iso7816Close, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==Iso7816Close)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 type을 저장 후 스타트(PollingReStart 호출 시 사용)
//|
//---------------------------------------------------------------
AQErrorCode PollingSettingStart(unsigned char reader, unsigned char p2p, unsigned char card)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.senddata[0]=reader;
	LocalBuff.senddata[1]=p2p;
	LocalBuff.senddata[2]=card;
	LocalBuff.sendlen=POLLINGSTARTLEN;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;

	AQDevice.PollingStartCommand[0]=reader;
	AQDevice.PollingStartCommand[1]=p2p;
	AQDevice.PollingStartCommand[2]=card;
	makeCommandData(stx_aqformat, PollingLoopStart, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==PollingLoopStart)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 타입 저장 안함
//|
//---------------------------------------------------------------
AQErrorCode PollingStart(unsigned char reader, unsigned char p2p, unsigned char card)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	//
	LocalBuff.senddata[0]=reader;
	LocalBuff.senddata[1]=p2p;
	LocalBuff.senddata[2]=card;
	LocalBuff.sendlen=POLLINGSTARTLEN;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(stx_aqformat, PollingLoopStart, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==PollingLoopStart)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode PollingReStart()
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.senddata[0]=AQDevice.PollingStartCommand[0];
	LocalBuff.senddata[1]=AQDevice.PollingStartCommand[1];
	LocalBuff.senddata[2]=AQDevice.PollingStartCommand[2];
	LocalBuff.sendlen=POLLINGSTARTLEN;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(stx_aqformat, PollingLoopStart, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==PollingLoopStart)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode PollingStop()
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//NFC Stop
	LocalBuff.sendlen=0;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(stx_aqformat, PollingLoopStop, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);

	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==PollingLoopStop)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode SESSIONClose()
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.sendlen=0;
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(stx_aqformat, SessionClose, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==SessionClose)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode NfcApduCommand(unsigned char* Apdudata, int len, unsigned char* respdata, int& resplen)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;
	//Apdu data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &Apdudata[0], len);
	//Apdu 길이
	LocalBuff.sendlen=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(stx_aqformat, NfcApduCmdResp, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NfcApduCmdResp)
	{
		memcpy(&respdata[0], &AQDevice.RespData[0], AQDevice.Resplen);
		resplen=AQDevice.Resplen;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode JEWELTOPAZCmdResp(unsigned char _cmd, unsigned char* _data, int len, unsigned char* respdata, int& resplen)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;
	//cmd
	LocalBuff.senddata[0] = _cmd;
	//cmd 길이
	LocalBuff.sendlen=1;
	//payload data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &_data[0], len);
	//payload 길이
	LocalBuff.sendlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;
	makeCommandData(stx_aqformat, JewelTopazCmdResp, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==JewelTopazCmdResp)
	{
		memcpy(&respdata[0], &AQDevice.RespData[0], AQDevice.Resplen);
		resplen=AQDevice.Resplen;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode ISO15693CmdResp(unsigned char _cmd, unsigned char* payload, int len, unsigned char* respdata, int& resplen)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//cmd
	LocalBuff.senddata[0] = _cmd;
	//cmd 길이
	LocalBuff.sendlen=1;
	//payload data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &payload[0], len);
	//payload 길이
	LocalBuff.sendlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(stx_aqformat, Iso15693CmdResp, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==Iso15693CmdResp)
	{
		memcpy(&respdata[0], &AQDevice.RespData[0], AQDevice.Resplen);
		resplen=AQDevice.Resplen;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode ISO7816CmdResp(unsigned char* cmddata, int len, unsigned char* respdata, int& resplen)
{
	if(AQDevice.bISO7816Open==false)
	{
		return Any_E_NotNfc7816Open;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//fd
	LocalBuff.senddata[0] = AQDevice.Iso7816Opendata[1];
	//fd 길이
	LocalBuff.sendlen=1;
	//cmddata n Apdu data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &cmddata[0], len);
	//cmddata 길이
	LocalBuff.sendlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(stx_aqformat, Iso7816ApduCmdResp, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==Iso7816ApduCmdResp)
	{
		memcpy(&respdata[0], &AQDevice.RespData[0], AQDevice.Resplen);
		resplen=AQDevice.Resplen;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode NDEFDataWrite(unsigned char* Ndefdata, int len)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//ndef data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &Ndefdata[0], len);
	//ndef 길이
	LocalBuff.sendlen+=len;

	makeCommandData(stx_aqformat, NdefDataWrite, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NdefDataWrite)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode NDEFDataRead(unsigned char* respdata, int& resplen)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;
	//NDEf Data Read
	makeCommandData(stx_aqformat, NdefDataRead, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NdefDataRead)
	{
		memcpy(&respdata[0], &AQDevice.RespData[0], AQDevice.Resplen);
		resplen=AQDevice.Resplen;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode NFCIp1Send(unsigned char mi, unsigned char* _data, int len)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//fd
	LocalBuff.senddata[0] = mi;
	//fd 길이
	LocalBuff.sendlen=1;
	//cmddata n Apdu data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &_data[0], len);
	//cmddata 길이
	LocalBuff.sendlen+=len;

	makeCommandData(stx_aqformat, NfcIp1Send, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NfcIp1Send)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode NPPServer()
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	//
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	makeCommandData(stx_aqformat, NppServer, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NppServer)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode NPPClient(unsigned char* _data, int len)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//길이 카피
	LocalBuff.senddata[0] = (unsigned char) ((len >> 24) & 0xFF);
	LocalBuff.senddata[1] = (unsigned char) ((len >> 16) & 0xFF);
	LocalBuff.senddata[2] = (unsigned char) ((len >> 8) & 0xFF);
	LocalBuff.senddata[3] = (unsigned char) (len & 0xFF);
	//길이의 길이 값
	LocalBuff.sendlen=4;

	//cmddata n Apdu data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &_data[0], len);
	//+ NFC NDEF data 길이
	LocalBuff.sendlen+=len;

	makeCommandData(stx_aqformat, NppClient, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==NppClient)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode MIFAREAuth(unsigned char sector, unsigned char keykind, unsigned char* keydata, int len)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//Sector Number
	LocalBuff.senddata[0] = sector;
	//키 종류 (A key or B key)
	LocalBuff.senddata[1] = keykind;
	//sector, keykind 데이터 길이
	LocalBuff.sendlen=2;

	//cmddata n Apdu data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &keydata[0], len);
	LocalBuff.sendlen+=len;

	makeCommandData(stx_aqformat, MifareAuth, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==MifareAuth)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode MIFARERead(unsigned char sector, unsigned char blocknum, unsigned char* respdata, int& resplen)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//Sector Number
	LocalBuff.senddata[0] = sector;
	//block Number
	LocalBuff.senddata[1] = blocknum;
	//sector, blocknum 데이터 길이
	LocalBuff.sendlen=2;

	makeCommandData(stx_aqformat, MifareRead, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==MifareRead)
	{
		memcpy(&respdata[0], &AQDevice.RespData[0], AQDevice.Resplen);
		resplen=AQDevice.Resplen;
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode MIFAREWrite(unsigned char sector, unsigned char blocknum, unsigned char* _data, int len)
{
	if(AQDevice.bNFCOpen==false)
	{
		return Any_E_NotNfcOpen;
	}
	LocalBuff.CommandDatalen=MAX_COMMANDDATA;
	LocalBuff.sendlen=0;

	//Sector Number
	LocalBuff.senddata[0] = sector;
	//block Number
	LocalBuff.senddata[1] = blocknum;
	//sector, blocknum 데이터 길이
	LocalBuff.sendlen=2;

	//Mifare Card 포맷 data
	memcpy(&LocalBuff.senddata[LocalBuff.sendlen], &_data[0], len);
	//Mifare data 길이 +
	LocalBuff.sendlen+=len;

	makeCommandData(stx_aqformat, MifareWrite, &LocalBuff.senddata[0], LocalBuff.sendlen, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	Serial_SendData(AQDevice.GSerial, &LocalBuff.CommandData[0], LocalBuff.CommandDatalen);
	//1초 대기
	GEvent_WaitForEvent(AQDevice.RespEvent, 500);
	if(AQDevice.RespFuncFlag==MifareWrite)
	{
		AQDevice.RespFuncFlag=None;
		return AQDevice.RespErrorCode;
	}
	return Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
unsigned short UpdateCrc(unsigned char ch, unsigned short* lpwCrc)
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
void ComputeCrc(unsigned char *Data, int Length, unsigned char& TransmitFirst, unsigned char& TransmitSecond)
{
	unsigned char chBlock;
	unsigned short wCrc;
	wCrc = 0xFFFF; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	do {
		chBlock = *Data++;
		UpdateCrc(chBlock, &wCrc);
	} while (--Length);
	wCrc = ~wCrc; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	TransmitFirst = (unsigned char) (wCrc & 0xFF);
	TransmitSecond = (unsigned char) ((wCrc >> 8) & 0xFF);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Command Data
unsigned int makeCommandData(unsigned char stx, unsigned char cmd, unsigned char* data, int datalen, unsigned char* CommandData, int& CommandDatalen)
{
		//검증 코드
	unsigned char first, second;
	memset(CommandData, NULL, CommandDatalen);
	//cmd len + data len
	CommandDatalen = (1+datalen)&0xFFFF;
	CommandData[0]=stx;
	//길이 카피
	CommandData[1] = (unsigned char) ((CommandDatalen >> 8) & 0xFF);
	CommandData[2] = (unsigned char) (CommandDatalen & 0xFF);

	//memcpy(&CommandData[1], &CommandDatalen, 2);
	//명령
	CommandData[3]=cmd;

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
int GetNfcLoddingData(unsigned char* data, int& datalen)
{
	if(AQDevice.NfcReceivelen>0)
	{
		memset(&data[0], NULL, datalen);
		//Resp 데이터 길이
		unsigned char lenth[2];
		lenth[0]=AQDevice.NfcReceiveData[2];
		lenth[1]=AQDevice.NfcReceiveData[1];
		//데이터 길이 
		memcpy(&datalen, &lenth[0], 2);
		//stx len + len len 2 +  Crc len 추가
		datalen+=5;
		if(AQDevice.NfcReceivelen>=datalen)
		{
			memcpy(&data[0], &AQDevice.NfcReceiveData[0], datalen);
			//
			//남은 데이터 조정
			AQDevice.NfcReceivelen-=datalen;
			if(AQDevice.NfcReceivelen<4) AQDevice.NfcReceivelen=0;
			if(AQDevice.NfcReceivelen>0)
			{
				unsigned char backdata[MAX_COMMANDDATA];
				memcpy(&backdata[0], &AQDevice.NfcReceiveData[datalen], AQDevice.NfcReceivelen);
				//조정 데이터 저장
				memcpy(&AQDevice.NfcReceiveData[0], &backdata[0], AQDevice.NfcReceivelen);
			}
			return datalen;
		}
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
bool NfcLoop()
{
	if(AQDevice.NfcReceivelen==0)
	{
		if(Serial_IsOpened(AQDevice.GSerial))
		{
			memset(&AQDevice.NfcReceiveData[0], NULL, MAX_COMMANDDATA);
			AQDevice.NfcReceivelen=MAX_COMMANDDATA;
			AQDevice.NfcReceivelen = Serial_ReadData(AQDevice.GSerial, AQDevice.NfcReceiveData, AQDevice.NfcReceivelen);
		}
	}
	// 받은 데이터 길이
	int datalen=MAX_COMMANDDATA;
	unsigned char data[MAX_COMMANDDATA];
	datalen = GetNfcLoddingData(&data[0], datalen);
	if(datalen>0)
	{
		AQDevice.RespErrorCode = NfcResponseLoop(AQDevice.RespFuncFlag, data, datalen);
		switch(AQDevice.RespFuncFlag)
		{
		case NfcOpen:
		case NfcClose:
		case PollingLoopStart:
		case PollingLoopStop:
		case NfcApduCmdResp:
		case SessionClose:
		case NdefDataWrite:
		case NdefDataRead:
		case JewelTopazCmdResp:
		case Iso15693CmdResp:
		case Iso7816Open:
		case Iso7816Close:
		case Iso7816ApduCmdResp:
		case NfcIp1Send:
		case NppServer:
		case NppClient:
		case ReadReaderVersion:
		case MifareAuth:
		case MifareRead:
		case MifareWrite:
			{
				GEvent_SetEvent(AQDevice.RespEvent);
			}break;
		case EventData:
			{
				GEvent_SetEvent(AQDevice.EventRespEvent);
			}break;
		default:
			{

			}break;
		}
	}
	return false;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Serial Polling Loop
AQErrorCode NfcResponseLoop(AQCmdKind& func, unsigned char* data, int readlen)
{
	//crc 데이터 추출
	unsigned char crc[2];
	//검증 코드
	unsigned char first, second;
	//
	//Resp 데이터 길이 값을 알기 위해서
	unsigned char lenth[2];
	//Resp data buffer 초기화
	AQDevice.Resplen=MAX_COMMANDDATA;
	memset(AQDevice.RespData, NULL, AQDevice.Resplen);

	//Crc 검증 코드 stx len Crc len 빼기
	ComputeCrc(&data[1], readlen-3, first, second);
	//Crc 코드 추출
	memcpy(&crc, &data[readlen-2], 2);
	//Crc 검증 코드 확인
	if(crc[0]==first && crc[1]==second)
	{
		//Resp data 길이
		lenth[0]=data[2];
		lenth[1]=data[1];
		memcpy(&AQDevice.Resplen, &lenth[0], 2);
		//Response command
		func=(AQCmdKind)data[3];
		//순수 데이터 길이 cmd len , Resp len 데이터 길이 빼기
		AQDevice.Resplen-=2;
		memcpy(&AQDevice.RespData[0], &data[5], AQDevice.Resplen);
	}
	if(data[4]==Any_Ok)
	{
		return (AQErrorCode)data[4];
	}
	//에러 코드가 발생할 때 데이터를 모두 출력하게 한다
	memcpy(&AQDevice.RespErrorData[0], &data[0], readlen);
	AQDevice.RespErrorlen=readlen;
	return (AQErrorCode)data[4];
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
bool NfcEventLoop(HANDLE hEvent)
{
	GEvent_WaitForEvent(hEvent, 500);
	if(AQDevice.bNFCOpen==false)
	{
		return false;
	}
	if(AQDevice.RespFuncFlag==EventData)
	{
		int datalen = AQDevice.Resplen-2;
		unsigned char* data=NULL;
		if(datalen>0)
		{
			data=&AQDevice.RespData[2];
		}
		switch(AQDevice.RespData[0])
		{
		case PollingEventType_Reader:
			{
				AQEventReaderKind readkind = (AQEventReaderKind)AQDevice.RespData[1];
				AQDevice.readfunc(AQDevice.lpEventTaget, readkind, &data[0], datalen);
				if(TargetDiscovered==readkind)
					SESSIONClose();
				else if(TargetEventLost==readkind)
					PollingReStart();
			}break;
		case PollingEventType_P2p:
			{
				AQEventP2PKind p2pkind = (AQEventP2PKind)AQDevice.RespData[1];
				AQDevice.p2pfunc(AQDevice.lpEventTaget, p2pkind, &data[0], datalen);
			}break;
		case PollingEventType_Card:
			{
				AQEventCardKind cardkind = (AQEventCardKind)AQDevice.RespData[1];
				AQDevice.cardfunc(AQDevice.lpEventTaget, cardkind, &data[0], datalen);
			}break;
		}
		AQDevice.RespFuncFlag=None;
		return true;
	}
	return false;
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
unsigned int __stdcall ThreadProcess(void* lpArg)
{
	GenericThreadMember *th = (GenericThreadMember *)lpArg;
	while (Thread_IsRunning(*th) && Thread_WaitForThread(*th, THREAD_LOOPTIME)==false)
	{
		NfcLoop();
	}
	GEvent_SetEvent(th->m_hCloseEvent);
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
unsigned int __stdcall EventThreadProcess(void* lpArg)
{
	GenericThreadMember *th = (GenericThreadMember *)lpArg;
	while (Thread_IsRunning(*th) && Thread_WaitForThread(*th, THREAD_LOOPTIME)==false)
	{
		NfcEventLoop();
	}
	GEvent_SetEvent(th->m_hCloseEvent);
	return 0;
}
//--------------------------------------------------------------
//|
//| Sam count 확인
//|
//---------------------------------------------------------------
AQErrorCode GetSamCount(unsigned char samIndex, int& _count)
{
	bool b=false;
	//받을 Sam 카운트 버퍼
	unsigned char RespData[MAX_COMMANDDATA];
	//받을 데이터 길이
	int  RespDatalen=MAX_COMMANDDATA;
	//빅엔트 리틀 엔트 형식 변환을 위해서
	unsigned char count[4];
	if(ISO7816Open(samIndex)==Any_Ok)
	{
		if(ISO7816CmdResp(samselect, 13, RespData, RespDatalen)==Any_Ok)
		{
			if(ISO7816CmdResp(samcount, 5, RespData, RespDatalen)==Any_Ok)
			{
				count[0]=RespData[4];
				count[1]=RespData[3];
				count[2]=RespData[2];
				count[3]=RespData[1];
				memcpy(&_count, count, 4);
				b=true;
			}
		}
		ISO7816Close();
	}
	if(b)
		return Any_Ok;
	return Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| Ndef data Write
//|
//---------------------------------------------------------------
AQErrorCode ActiveUriDataWrite(NfcHeader headertype, byte* _uridata, int uridatalen)
{
	if(AQDevice.PollingMode==PollingEventType_Card||AQDevice.PollingMode==PollingEventType_Card)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		NfcUriRecord_makePayloadData(headertype, _uridata, uridatalen, Ndefdata, Ndefdatalen);
		switch(AQDevice.PollingMode)
		{
		case PollingEventType_Card:
			{
				return NDEFDataWrite(Ndefdata, Ndefdatalen);
			}
			break;
		case PollingEventType_P2p:
			{

				return NPPClient(Ndefdata, Ndefdatalen);
			}
			break;
		}
	}
	return Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| Ndef Mifare data Write
//|
//---------------------------------------------------------------
AQErrorCode ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen)
{
	//마이패어 Write
	if(AQDevice.PollingMode==PollingEventType_Reader)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		NfcUriRecord_makeMifareWriteData(_uridata, uridatalen, Ndefdata, Ndefdatalen);
		return MIFAREWrite(sector, blocknum, Ndefdata, Ndefdatalen);
	}
	return Any_E_NotConnected;
}

//--------------------------------------------------------------
//|
//| Ndef Media "text/" data Write
//|
//---------------------------------------------------------------
AQErrorCode ActiveMediaTextDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(AQDevice.PollingMode==PollingEventType_Card||AQDevice.PollingMode==PollingEventType_Card)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		NfcTnfMediaType_makePayloadData(headertype, mime_text, MimeString, MimeStringlen, payloaddata, payloaddatalen, Ndefdata, Ndefdatalen);
		switch(AQDevice.PollingMode)
		{
		case PollingEventType_Card:
			{
				return NDEFDataWrite(Ndefdata, Ndefdatalen);
			}
			break;
		case PollingEventType_P2p:
			{

				return NPPClient(Ndefdata, Ndefdatalen);
			}
			break;
		}
	}
	return Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| Ndef Media "application/" data Write
//|
//---------------------------------------------------------------
AQErrorCode ActiveMediaApplicationDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(AQDevice.PollingMode==PollingEventType_Card||AQDevice.PollingMode==PollingEventType_Card)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		NfcTnfMediaType_makePayloadData(headertype, mime_application, MimeString, MimeStringlen, payloaddata, payloaddatalen, Ndefdata, Ndefdatalen);
		switch(AQDevice.PollingMode)
		{
		case PollingEventType_Card:
			{
				return NDEFDataWrite(Ndefdata, Ndefdatalen);
			}
			break;
		case PollingEventType_P2p:
			{

				return NPPClient(Ndefdata, Ndefdatalen);
			}
			break;
		}
	}
	return Any_E_NotConnected;
}