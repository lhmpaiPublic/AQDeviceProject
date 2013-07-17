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
	Any_E_SamCount=0x81,
	Any_E_SamExpired=0x82,
	Any_E_SamLicense=0x83,
	Any_E_SamInvalid=0x84,
	Any_E_SamEmpty=0x85,
	Any_E_SamInvalidLicense=0x86,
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
//Nfc Header index
enum NfcHeader{
	header_full=0x00,
	header_first=0x01,
	header_middle=0x02,
	header_last=0x03
};
//Media Mime Type
enum MediaMimetype{
	mime_text=0x00,
	mime_application=0x01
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

//Mifare key type
enum MifareKeyType{
	MIFAREKEY_ATYPE=0x80,
	MIFAREKEY_BTYPE=0x08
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