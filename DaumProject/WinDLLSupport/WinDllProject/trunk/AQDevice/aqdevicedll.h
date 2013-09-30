//

#include "stdafx.h"
/*
	AQ SDK 에서 AQ-Module Interface를 정의한 값을 외부로 전달 시 사용하기 위한 값
*/
//Polling 설정값
namespace AQNfcStartMode
{
	enum Enum{
		Mode_None = 0x00,
		ReaderMode = 0x10,
		ReaderMode_TypeA = 0x11,
		ReaderMode_TypeB = 0x12,
		ReaderMode_Felica212 = 0x13,
		ReaderMode_Felica424 = 0x14,
		ReaderMode_Iso15693 = 0x15,
		P2PMode = 0x40,
		P2PMode_106Kpassive = 0x41,
		P2PMode_212Kpassive = 0x42,
		P2PMode_424Kpassive = 0x43,
		P2PMode_106Kactive = 0x44,
		P2PMode_212Kactive = 0x45,
		P2PMode_424Kactive = 0x46,
		CardMode = 0x80,
		CardMode_Hostcard = 0x81,
		CardMode_Swpcard = 0x82,
		CardMode_Wicard = 0x83
	};
}
namespace P2PSettingType
{
	enum Enum{
		P2pset_Client = 0x01,
		P2pset_Server = 0x02,
		P2pset_None = 0xFF
	};
}

namespace AQNFCWriteType
{
	enum Enum{
		NFCWrite_NdefDataWrite = 0x20,
		NFCWrite_MifareWrite = 0x32,
		NFCWrite_NppClient = 0x53,
		NFCWrite_None = 0xFF
	};
}
namespace AQCmdKind
{
	enum Enum{
		None = 0x00,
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
		AqSamInit = 0x60,
		AqSamVerify = 0x61,
		EventData = 0x80,
		LedControl = 0x90,
		ReadReaderVersion = 0x99,
		FwUpdateRequest = 0xA0,
		SerialNumberWrite = 0xF0,
		SerialNumberRead = 0xF1,
		SoftReset = 0xFA
	};
}
namespace AQErrorCode
{
	enum Enum{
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
		Any_E_FWUpdateReady = 0xA4,
		Any_E_Resp=0xFF
	};
}
//NFC Polling Reader 타입
namespace AQPollingReaderType
{
	//NFC Polling Reader 타입
	enum Enum{
		//Reader Mode Setting
		Reader_None = 0x00,
		Reader_TypeA = 0x01,
		Reader_TypeB = 0x02,
		Reader_Felica212 = 0x04,
		Reader_Felica424 = 0x08,
		Reader_Iso15693 = 0x10
	};
}
//NFC Polling P2P 타입
namespace AQPollingP2PType
{
	//NFC Polling P2P 타입
	enum Enum{
		P2P_None = 0x00,
		P2P_106Kpassive = 0x01,
		P2P_212Kpassive = 0x02,
		P2P_424Kpassive = 0x04,
		P2P_106Kactive = 0x08,
		P2P_212Kactive = 0x10,
		P2P_424Kactive = 0x20,
		P2P_All = P2P_106Kpassive|P2P_212Kpassive|P2P_424Kpassive|P2P_106Kactive|P2P_212Kactive|P2P_424Kactive
	};
}
//NFC Polling Card 타입
namespace AQPollingCardType
{
	//NFC Polling Card 타입
	enum Enum{
		//Card Emulation Mode Setting
		Card_None = 0x00,
		Card_Hostcard = 0x01,
		Card_Swpcard = 0x02,
		Card_Wicard = 0x04
	};
}
//NFC ReaderMode Event Discovered TargetType
namespace ReaderModeDiscovered
{
	//NFC ReaderMode Event Discovered TargetType
	enum Enum{
		TypeA=0x01,
		MifareEtcTag=0x02,
		Mifare1k4k=0x04,
		TypeB=0x08,
		Felica=0x10,
		JewelTopaz=0x20,
		Iso15693=0x40
	};
}
//NFC ReaderMode Event Discovered TargetType
namespace P2pNfcActivatedMode
{
	//NFC ReaderMode Event Discovered TargetType
	enum Enum{
		PassiveMode=0x00,
		ActiveMode=0x01
	};
}
//NFC ReaderMode Event Kind
namespace AQEventReaderKind
{
	//NFC ReaderMode Event Kind
	enum Enum{
		TargetDiscovered = 0x10,
		TargetEventLost = 0x11,
		DelayConnectSuccess = 0xF0,
		DelayConnectFailed = 0xF1
	};
}
//NFC P2PMode Event Kind
namespace AQEventP2PKind
{
	//NFC P2PMode Event Kind
	enum Enum{
		NfcActivated=0x10,
		NfcDeactivated=0x11,
		NfcReciveData=0x12,
		NfcNppData=0x13,
		Llcp_Activated=0x14,
		Llcp_DeActivated=0x15,
		DelayConnectSuccess = 0xF0,
		DelayConnectFailed = 0xF1
	};
}
//NFC CardMode Event Kind
namespace AQEventCardKind
{
	//NFC CardMode Event Kind
	enum Enum{
		FieldOn = 0x11,
		CardDeactivated = 0x12,
		CardActivated = 0x13,
		FieldOff = 0x14,
		Transaction = 0x15,
		LicenseError = 0x20,
		DelayConnectSuccess = 0xF0,
		DelayConnectFailed = 0xF1
	};
}
namespace GeneralEventKind
{
	enum Enum{
		PollingStopMsg = 0x01,
		NFCOpenMsg = 0x02
	};
}
//Nfc Header index
namespace NfcHeader
{
	enum Enum{
		header_full=0x00,
		header_first=0x01,
		header_middle=0x02,
		header_last=0x03
	};
}
//Media Mime Type
namespace MediaMimetype
{
	enum Enum{
		mime_text=0x00,
		mime_application=0x01
	};
}
namespace FirmUpdateEventKind
{
	enum Enum{
		//Card Emulation Mode Setting
		FirmUpate_None = 0x00,
		FirmUpate_Start = 0x01,
		FirmUpate_Run = 0x02,
		FirmUpate_Stop = 0x03,
		FirmUpate_BinFileLoad = 0x04,
		FirmUpate_Success = 0x05,
		FirmUpate_FileSizeZero = 0x06,
		FirmUpate_UpdateComplet = 0x07
	};
}
//LED Param
namespace LedFParam
{
	//Led 작동 상태값
	enum Enum{
		ledfparam_off=0x00,
		ledfparam_blink=0xF0,
		ledfparam_on=0xFF
	};
}
namespace SharedFuncType
{
	//NFC Mode 타입
	enum Enum{
		cmd_nonevalue = 0x00,
		cmd_value = 0x01,
		event_reader = 0x02,
		event_p2p = 0x03,
		event_card = 0x04
	};
}
namespace TrafficCard
{
	enum Enum{
		nonecard = 0xF0000000,
		tmoney_datahtml = 0x00000001,
		tmoney_balancehtml = 0x00000002,
		tmoney_data = 0xF0000011,
		tmoney_balance = 0xF0000012,
		tmoney_dataparser = 0xF0000021,
		tmoney_balanceparser = 0xF0000022,
		tmoney_combiMifare = 0xF00000F1,
		tmoney_nottmoneycard = 0xF00000F2,
		end = 0xF0000001
	};
}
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
