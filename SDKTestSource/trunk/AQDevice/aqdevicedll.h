// AQdeviceDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

enum AQNFCWriteType{
	NFCWrite_NdefDataWrite = 0x20,
	NFCWrite_MifareWrite = 0x32,
	NFCWrite_NppClient = 0x53,
	NFCWrite_None = 0xFF
};
enum AQErrorCode{
	Any_Ok =  0x00,
	Any_E_NotConnected=0x01,
	Any_E_CmdParUnknown=0x02,
	Any_E_Nok=0x03,
	Any_E_NoPipeAvailable=0x04,
	Any_E_RegParUnknown=0x05,
	Any_E_PipeNotOpened=0x06,
	Any_E_CmdNotSupported=0x07,
	Any_E_Inhibited=0x08,
	Any_E_Timeout=0x09,
	Any_E_RegAccessDenied=0x0A,
	Any_E_PipeAccessDenied=0x0B,
	Any_E_CrcError=0x80,
	Any_E_NotNfcOpen=0xF1,
	Any_E_NotNfc7816Open=0xF2,
	Any_E_NotSerialPort=0xF3,
	Any_E_NotLoadLib=0xF4,
	Any_E_None=0xFF
};
//NFC Polling Reader 타입
enum AQPollingReaderType{
	//Reader Mode Setting
	Reader_None = 0x00,
	Reader_TypeA = 0x01,
	Reader_TypeB = 0x02,
	Reader_Felica212 = 0x04,
	Reader_Felica424 = 0x08,
	Reader_Iso15693 = 0x10
};
//NFC Polling P2P 타입
enum AQPollingP2PType{
	P2P_None = 0x00,
	P2P_106Kpassive = 0x01,
	P2P_212Kpassive = 0x02,
	P2P_424Kpassive = 0x04,
	P2P_106Kactive = 0x08,
	P2P_212Kactive = 0x10,
	P2P_424Kactive = 0x20
};
//NFC Polling Card 타입
enum AQPollingCardType{
	//Card Emulation Mode Setting
	Card_None = 0x00,
	Card_Hostcard = 0x01,
	Card_Swpcard = 0x02,
	Card_Wicard = 0x04
};
//NFC ReaderMode Event Discovered TargetType
 enum ReaderModeDiscovered{
	TypeA=0x01,
	MifareEtcTag=0x02,
	Mifare1k4k=0x04,
	TypeB=0x08,
	Felica=0x10,
	JewelTopaz=0x20,
	Iso15693=0x40
};
//NFC ReaderMode Event Discovered TargetType
enum P2pNfcActivatedMode{
	PassiveMode=0x00,
	ActiveMode=0x01
};
//NFC ReaderMode Event Kind
enum AQEventReaderKind{
	TargetDiscovered = 0x10,
	TargetEventLost = 0x11
};
//NFC P2PMode Event Kind
enum AQEventP2PKind{
	NfcActivated=0x10,
	NfcDeactivated=0x11,
	NfcReciveData=0x12,
	NfcNppData=0x13,
	Llcp_Activated=0x14,
	Llcp_DeActivated=0x15
};
//NFC CardMode Event Kind
enum AQEventCardKind{
	FieldOn = 0x11,
	CardDeactivated = 0x12,
	CardActivated = 0x13,
	FieldOff = 0x14,
	Transaction = 0x15
};
//Reader Event Func
typedef DWORD (WINAPI *READEREVENTFUNC)(LPVOID lpThreadParameter, AQEventReaderKind readkind, byte* eventdata, int eventdatalen);
typedef READEREVENTFUNC READEREVENTFUNC_ROUTINE;
//P2P Event Func
typedef DWORD (WINAPI *P2PEVENTFUNC)(LPVOID lpThreadParameter, AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen);
typedef P2PEVENTFUNC P2PEVENTFUNC_ROUTINE;
//Card Event Func
typedef DWORD (WINAPI *CARDEVENTFUNC)(LPVOID lpThreadParameter, AQEventCardKind cardkind, byte* eventdata, int eventdatalen);
typedef CARDEVENTFUNC CARDEVENTFUNC_ROUTINE;

enum ComKind{
	Ok =  0x00,
	CrcError = 0x01,
	UnKnownCommand = 0x02,
	Timeout = 0x03,
	NfcOpen = 0x10,
	NfcClose = 0x11,
	PollingLoopStart = 0x12,
	PollingLoopStop = 0x13,
	SetParameter = 0x14,
	GetParameter = 0x15,
	NdefDataWrite = 0x20,
	NdefDataRead = 0x21,
	NfcApduCmdResp = 0x22,
	SessionClose = 0x23,
	MifareAuth = 0x30,
	MifareRead = 0x31,
	MifareWrite = 0x32,
	MifareInc = 0x33,
	MifareDec = 0x34,
	MifareTranser = 0x35,
	MifareRestore = 0x36,
	FelicaCmdResp = 0x37,
	JewelTopazCmdResp = 0x38,
	Iso15693CmdResp = 0x39,
	Iso7816Open = 0x40,
	Iso7816Close = 0x41,
	Iso7816ApduCmdResp = 0x42,
	NfcIp1Send = 0x50,
	NfcIp1Recv = 0x51,
	NppServer = 0x52,
	NppClient = 0x53,
	EventData = 0x80,
	ReadReaderVersion = 0x99,
	None = 0xFF
};
//NFC 상태 플래그
//폴링 스타트 Data
//Tyep Value
enum PollingEventMode{
	PollingEventType_Composite = 0x00,
	PollingEventType_Reader = 0x01,
	PollingEventType_P2p = 0x02,
	PollingEventType_Card = 0x03,
	PollingEventType_None = 0xFF
};
//Composite Mode Setting
enum CompositeType{
	Composite_None = 0x00,
	Composite_AutoModeChange = 0x01,
	Composite_CardModeDataChange = 0x02
};

//Mifare key
const byte NFCMIFAREKEY[3][6] = {{0xD3,0xF7,0xD3,0xF7,0xD3,0xF7},{0xFF,0xFF,0xFF,0xFF,0xFF,0xFF}, {0xA0,0xA1,0xA2,0xA3,0xA4,0xA5}};
const byte MIFAREKEY_NFC_FORUM = 0x00;
const byte MIFAREKEY_DEFAULT = 0x01;
const byte MIFAREKEY_MIFARE_APPLICATION_DIRECTORY = 0x02;

//Mifare key type
const byte MIFAREKEY_ATYPE=0x00;
const byte MIFAREKEY_BTYPE=0x01;
const byte MIFAREKEY_ABKEY[2]={0x80, 0x08};