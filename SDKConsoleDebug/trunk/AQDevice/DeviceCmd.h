
#ifndef __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//통신 Command 종류
static enum AQCmdKind{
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
//에러 종류
static enum AQErrorCode{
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
	Any_E_SamCount=0x81,
	Any_E_SamExpired=0x82,
	Any_E_SamLicense=0x83,
	Any_E_SamInvalid=0x84,
	Any_E_SamEmpty=0x85,
	Any_E_SamInvalidLicense=0x86,
	Any_E_NotNfcOpen=0xF1,
	Any_E_NotNfc7816Open=0xF2,
	Any_E_NotSerialPort=0xF3,
	Any_E_None=0xFF
};
//NFC ReaderMode Event Kind
static enum AQEventReaderKind{
	TargetDiscovered = 0x10,
	TargetEventLost = 0x11
};
//NFC P2PMode Event Kind
static enum AQEventP2PKind{
	NfcActivated=0x10,
	NfcDeactivated=0x11,
	NfcReciveData=0x12,
	NfcNppData=0x13,
	Llcp_Activated=0x14,
	Llcp_DeActivated=0x15
};
//NFC CardMode Event Kind
static enum AQEventCardKind{
	FieldOn = 0x11,
	CardDeactivated = 0x12,
	CardActivated = 0x13,
	FieldOff = 0x14,
	Transaction = 0x15
};
//NFC Polling Reader 타입
static enum AQPollingReaderType{
	//Reader Mode Setting
	Reader_None = 0x00,
	Reader_TypeA = 0x01,
	Reader_TypeB = 0x02,
	Reader_Felica212 = 0x04,
	Reader_Felica424 = 0x08,
	Reader_Iso15693 = 0x10
};
//NFC ReaderMode Event Discovered TargetType
static enum ReaderModeDiscovered{
	TypeA=0x01,
	MifareEtcTag=0x02,
	Mifare1k4k=0x04,
	TypeB=0x08,
	Felica=0x10,
	JewelTopaz=0x20,
	Iso15693=0x40
};
//Nfc Header index
static enum NfcHeader{
	header_full=0x00,
	header_first=0x01,
	header_middle=0x02,
	header_last=0x03
};
//Media Mime Type
static enum MediaMimetype{
	mime_text=0x00,
	mime_application=0x01
};
//Reader Event Func
typedef unsigned int (__stdcall *READEREVENTFUNC)(void* lpThreadParameter, AQEventReaderKind readkind, unsigned char* eventdata, int eventdatalen);
typedef READEREVENTFUNC READEREVENTFUNC_ROUTINE;
//P2P Event Func
typedef unsigned int (__stdcall *P2PEVENTFUNC)(void* lpThreadParameter, AQEventP2PKind p2pkind, unsigned char* eventdata, int eventdatalen);
typedef P2PEVENTFUNC P2PEVENTFUNC_ROUTINE;
//Card Event Func
typedef unsigned int (__stdcall *CARDEVENTFUNC)(void* lpThreadParameter, AQEventCardKind cardkind, unsigned char* eventdata, int eventdatalen);
typedef CARDEVENTFUNC CARDEVENTFUNC_ROUTINE;


//NFC 기능 생성 메니저
AQErrorCode initAQNFC(char* nPort, void* lpThreadParameter=NULL);
//NFC 기능 종료 함수
void AQCmd_Release(void);
//Card Mode 처음 세팅 함수
AQErrorCode SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc);
//Reader Mode 처음 세팅 함수
AQErrorCode SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, AQPollingReaderType readermode);
//P2P Mode 처음 세팅 함수
AQErrorCode SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc);

//에러 상태 체크 함수
bool GetNFCCommandErrorData(unsigned char* ErrorData, unsigned int& ErrorDatalen);

//NFC 함수

//디바이스 버전 채크
AQErrorCode AQDeviceVersion(unsigned char* version, int& resplen);
//Apdu cmdresp
AQErrorCode NfcApduCommand(unsigned char* Apdudata, int len, unsigned char* respdata, int& resplen);
//Card Mode 사용 함수
//Ndef data Write
AQErrorCode NDEFDataWrite(unsigned char* Ndefdata, int len);
//Ndef data Read
AQErrorCode NDEFDataRead(unsigned char* respdata, int& resplen);
//
AQErrorCode JEWELTOPAZCmdResp(unsigned char _cmd, unsigned char* _data, int len, unsigned char* respdata, int& resplen);
//
AQErrorCode ISO15693CmdResp(unsigned char _cmd, unsigned char* payload, int len, unsigned char* respdata, int& resplen);
//
AQErrorCode ISO7816Open(unsigned char samIndex);
//
AQErrorCode ISO7816Close();
//
AQErrorCode ISO7816CmdResp(unsigned char* cmddata, int len, unsigned char* respdata, int& resplen);
//P2p 구현 함수
//
AQErrorCode NFCIp1Send(unsigned char mi, unsigned char* _data, int len);
//
AQErrorCode NPPServer();
//
AQErrorCode NPPClient(unsigned char* _data, int len);
//Mifare
//키 인증 함수
AQErrorCode MIFAREAuth(unsigned char sector, unsigned char keykind, unsigned char* keydata, int len);
//Data Read 함수
AQErrorCode MIFARERead(unsigned char sector, unsigned char blocknum, unsigned char* respdata, int& resplen);
//Data Write 함수
AQErrorCode MIFAREWrite(unsigned char sector, unsigned char blocknum, unsigned char* _data, int len);
//Sam count 확인
AQErrorCode GetSamCount(unsigned char samIndex, int& _count);
// Ndef data Write
AQErrorCode ActiveUriDataWrite(NfcHeader headertype, byte* _uridata, int uridatalen);
// Ndef Mifare data Write
AQErrorCode ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen);
// Ndef Media "text/" data Write
AQErrorCode ActiveMediaTextDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
// Ndef Media "application/" data Write
AQErrorCode ActiveMediaApplicationDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
#endif// __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
