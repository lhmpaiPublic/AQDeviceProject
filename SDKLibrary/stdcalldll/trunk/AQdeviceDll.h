// AQdeviceDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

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
	Any_E_NotSerialPort=0xF2,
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
//Parameter
enum GetParameterCmdType{
	getparametercmdreader_typea_dataratemax=0x1301,
	getparametercmdreader_typea_uid=0x1302,
	getparametercmdreader_typea_sak=0x1303,
	getparametercmdreader_typea_atqa=0x1304,
	getparametercmdreader_typea_aplicationdata=0x1305,
	getparametercmdreader_typea_fwisfgt=0x1306,
	getparametercmdreader_typeb_higherlayerresponse=0x1101,
	getparametercmdreader_typeb_afi=0x1102,
	getparametercmdreader_typeb_pup=0x1103,
	getparametercmdreader_typeb_applicationdata=0x1104,
	getparametercmdreader_typeb_higherlayerdata=0x1105,
	getparametercmdreader_pelica_systemcode=0x1401,
	getparametercmdreader_pelica_polreqsyscode=0x1402,
	getparametercmdreader_pelica_currentidm=0x1404,
	getparametercmdreader_pelica_currentpmm=0x1405
};
//Parameter
enum SetParameterCmdType{
	setparametercmdreader_typea_dataratemax=0x1301,
	setparametercmdreader_typeb_afi=0x1102,
	setparametercmdreader_typeb_higherlayerdata=0x1105,
	setparametercmdreader_relica_polreqsyscode=1402,
	setparametercmdcard_sak=0x2303,
	setparametercmdcard_atqa=0x2304,
	setparametercmdcard_applicationdata=0x2305
};
// 
extern "C" __declspec(dllimport) void*  _stdcall getInstance(void);
extern "C" __declspec(dllimport) void  _stdcall ReleaseInstance(void);
//디바이스 초기화
extern "C" __declspec(dllimport) AQErrorCode  _stdcall initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc);

//Card Mode 처음 세팅 함수
extern "C" __declspec(dllimport) void  _stdcall SetFirstNFCCardModeSetting(AQPollingCardType cardmode);
//Reader Mode 처음 세팅 함수
extern "C" __declspec(dllimport) void  _stdcall SetFirstNFCReaderModeSetting(AQPollingReaderType readermode);
//P2P Mode 처음 세팅 함수
extern "C" __declspec(dllimport) void  _stdcall SetFirstNFCP2PModeSetting(AQPollingP2PType p2pmode);

//디바이스 다시 초기화(시리얼 포트까지 초기화)
extern "C" __declspec(dllimport) BOOL  _stdcall ModeReset_init();
//
extern "C" __declspec(dllimport) BOOL  _stdcall GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen);

//NFC 함수
//Polling Start
extern "C" __declspec(dllimport) AQErrorCode  _stdcall PollingStart(byte reader, byte p2p, byte card);
//Polling ReStart
extern "C" __declspec(dllimport) AQErrorCode  _stdcall PollingReStart();
//Polling Stop
extern "C" __declspec(dllimport) AQErrorCode  _stdcall PollingStop();
//Session close
extern "C" __declspec(dllimport) AQErrorCode  _stdcall SESSIONClose();
//SetParameter
extern "C" __declspec(dllimport) AQErrorCode  _stdcall SetParameter(SetParameterCmdType param, byte* data, int datalen);
//GetPrameter
extern "C" __declspec(dllimport) AQErrorCode  _stdcall GetParameter(GetParameterCmdType param, byte* respdata, int& resplen);
//디바이스 버전 채크
extern "C" __declspec(dllimport) AQErrorCode  _stdcall AQDeviceVersion();
//Apdu cmdresp
extern "C" __declspec(dllimport) AQErrorCode  _stdcall NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
//Ndef data Write
extern "C" __declspec(dllimport) AQErrorCode  _stdcall NDEFDataWrite(byte* Ndefdata, int len);
//Ndef data Read
extern "C" __declspec(dllimport) AQErrorCode  _stdcall NDEFDataRead(byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall ISO7816Open(byte samIndex);
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall ISO7816Close();
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
//P2p 구현 함수
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall NFCIp1Send(byte mi, byte* _data, int len);
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall NPPServer();
//
extern "C" __declspec(dllimport) AQErrorCode  _stdcall NPPClient(byte* _data, int len);
//Mifare
//키 인증 함수
extern "C" __declspec(dllimport) AQErrorCode  _stdcall MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
//Data Read 함수
extern "C" __declspec(dllimport) AQErrorCode  _stdcall MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
//Data Write 함수
extern "C" __declspec(dllimport) AQErrorCode  _stdcall MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);