
#ifndef __AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__
/*
	AQ Device Interface 규격 정의
	Interface HEX값에 대한 정의 파일
*/
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//AQ 시작 
namespace AQStxE
{
	enum Enum{
		stx_aqformat = 0x02
	};
}
//Firmware Upate 프로토콜 시작 및 끝
namespace FWUpdateStxExt
{
	enum Enum{
		pkt_stx = 0x02,
		pkt_ext = 0x03
	};
}
//펌웨어 업데이트 진행 상태 값
namespace FWUpdateCmd
{
	enum Enum{
		None = 0x00,
		Fwupdatestart = 0x01,
		Fwupdaterun = 0x02,
		Fwupdatestop = 0x03,
	};
}
//AQ-Module Event 정의
namespace FWUpdateCmdEvent
{
	enum Enum{
		None = 0x00,
		Fwupdatestart = 0xA1,
		Fwupdaterun = 0xA2,
		Fwupdatestop = 0xA3,
		FwUpdateReadyEvent = 0xA4,
		FwUpdateNxpMode = 0xB1
	};
}
//Firmware Event 종류를 구분하기 위한 정의
namespace FirmUpdateEventKind
{
	enum Enum{
		FirmUpate_None = 0x00,
		FirmUpate_Start = 0x01,
		FirmUpate_Run = 0x02,
		FirmUpate_Stop = 0x03,
		FirmUpate_BinFileLoad = 0x04,
		FirmUpate_Success = 0x05,
		FirmUpate_FileSizeZero = 0x06,
		FirmUpate_UpdateComplet = 0x07,
		FirmUpate_NFCOpen = 0x08
	};
}
//AQ-Module command 정의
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
//
namespace AQNFCWriteType
{
	enum Enum{
		NFCWrite_NdefDataWrite = 0x20,
		NFCWrite_MifareWrite = 0x32,
		NFCWrite_NppClient = 0x53,
		NFCWrite_None = 0xFF
	};
}
//AQ-Module 응답에 대한 Error Code 정의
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
		Any_E_Iso7816Open = 0x40,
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
//AQ-Module이 작동 상태(Card Mode, P2P Mode, Reader Mode 상태)
namespace AQPollingEventMode
{
	//NFC Mode 타입
	enum Enum{
		PollingEventType_Composite = 0x00,
		PollingEventType_Reader = 0x01,
		PollingEventType_P2p = 0x02,
		PollingEventType_Card = 0x03,
		PollingEventType_FirmwareUpdate = 0x04,
		PollingEventType_None = 0xFF
	};
}
//Reader Type 종류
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
//P2P Mode Type 종류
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
		P2P_424Kactive = 0x20
	};
}
//Card Mode Type 종류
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

namespace AQDeviceParameter
{
	//NFC AQ Parameter 
	enum Enum{
		//Reader Mode
		ReaderParameter_base = 0x01,
		//P2P Mode
		P2PParameter_base = 0x02,
		//Card Mode
		CardParameter_base = 0x04
	};
}
//Reader Event 종류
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
//P2P Event 종류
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
//Card Event 종류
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
//외부 명령 상태 체크
namespace GeneralEventKind
{
	enum Enum{
		PollingStopMsg = 0x01,
		NFCOpenMsg = 0x02,
		LogZipMakeMsg = 0x03,
		LedOnMsg = 0x04
	};
}
//Card Mode 카드의 종류 확인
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
//P2P Mode 종류
namespace P2pNfcActivatedMode
{
	//NFC ReaderMode Event Discovered TargetType
	enum Enum{
		PassiveMode=0x00,
		ActiveMode=0x01
	};
}
/*
//
namespace MyCmdWindowCall
{
	//처리 루틴 호출 정의
	//PostMessage로 Window 호출
	enum Enum{
		//상황에 따라서 NDEF 데이터를 변경을 해야할 때 호출
		NdefDataChange = 0x01,
		//카드 off
		FiledOffMsg = 0x02,
		//Card Mode에서 필드 On 후 일정시간 지나면 원상태로 돌아간다
		FiledOnTimeOut=0x03,
		//P2P 모드에서 데이터 변경해야할 때
		P2PNdefDataChange = 0x04,
		//P2P 전송 후 일정시간 후 NPP 호출(전송 준비)
		P2PTimeOut = 0x05
	};
}
namespace NfcDataFormat
{
	//
	//Command Data Format
	enum Enum{
		CmdFormat_None=0x00,
		CmdFormat_Ndef=0x01,
		CmdFormat_Apdu=0x02
	};
}
*/
//NDEF를 위한 정의들
//Nfc Header index
namespace NfcHeader
{
	enum Enum{
		header_full=0x00,
		header_first=0x01,
		header_middle=0x02,
		header_last=0x03,
		header4l_full=0x04,
		header4l_first=0x05,
		header4l_middle=0x06,
		header4l_last=0x07
	};
}
//Ndef mime type
namespace MediaMimetype
{
	//Media Mime Type
	enum Enum{
		mime_text=0x00,
		mime_application=0x01
	};
}
//Felica cmd type
namespace FelicaCmdType
{
	//Filica cmd type
	enum Enum{
		felicacmd_cmd=0x00,
		felicacmd_raw=0x01
	};
}
//
namespace GetParameterCmdType
{
	//Parameter
	enum Enum{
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
}
namespace SetParameterCmdType
{
	//Parameter
	enum Enum{
		setparametercmdreader_typea_dataratemax=0x1301,
		setparametercmdreader_typeb_afi=0x1102,
		setparametercmdreader_typeb_higherlayerdata=0x1105,
		setparametercmdreader_relica_polreqsyscode=1402,
		setparametercmdcard_sak=0x2303,
		setparametercmdcard_atqa=0x2304,
		setparametercmdcard_applicationdata=0x2305
	};
}
//Led lemp 상태 정의
namespace LedFParam
{
	//Led 작동 상태값
	enum Enum{
		ledfparam_off=0x00,
		ledfparam_blink=0xF0,
		ledfparam_on=0xFF
	};
}
//
namespace NfcDelayCode
{
	//Led 작동 상태값
	enum Enum{
		nfcdelaycode_none=0x00,
		nfcdelaycode_card=0x01,
		nfcdelaycode_p2pclient=0x02,
		nfcdelaycode_p2pserver=0x03,
		nfcdelaycode_readeratype=0x04,
		nfcdelaycode_pollingstop=0x05,
		nfcdelaycode_initnfcopen=0x06,
		nfcdelaycode_logzipmake=0x07,
		nfcdelaycode_led=0x08,
		nfcdelaycode_nfcopen=0x09
	};
}
//ASCII Code 정의
namespace ASCIICode
{
	enum Enum{
		NUL = 0x00,
		STX = 0x02,
		ETX = 0x03,
		ACK = 0x06,
		NAK = 0x15,
		SYN = 0x16
	};
}
//공유 Memory 인터페이스 정의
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
namespace SharedCmdCall
{
	//NFC Mode 타입
	enum Enum{
		none = 0x00,
		cmd = 0x01,
		resp = 0x02,
		spy = 0xFF
	};
}
#endif //__AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__

