
#ifndef __AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__

#ifdef __cplusplus
	extern "C" {
#endif

typedef enum {
	stx_aqformat = 0x02
}AQStxE;

typedef enum {
	NFCWrite_NdefDataWrite = 0x20,
	NFCWrite_MifareWrite = 0x32,
	NFCWrite_NppClient = 0x53,
	NFCWrite_None = 0xFF
}AQNFCWriteType;
//NFC Mode 타입
typedef  enum {
	PollingEventType_Composite = 0x00,
	PollingEventType_Reader = 0x01,
	PollingEventType_P2p = 0x02,
	PollingEventType_Card = 0x03,
	PollingEventType_None = 0xFF
}AQPollingEventMode;
//NFC Polling P2P 타입
typedef enum {
	P2P_None = 0x00,
	P2P_106Kpassive = 0x01,
	P2P_212Kpassive = 0x02,
	P2P_424Kpassive = 0x04,
	P2P_106Kactive = 0x08,
	P2P_212Kactive = 0x10,
	P2P_424Kactive = 0x20
}AQPollingP2PType;
//NFC Polling Card 타입
typedef enum {
	//Card Emulation Mode Setting
	Card_None = 0x00,
	Card_Hostcard = 0x01,
	Card_Swpcard = 0x02,
	Card_Wicard = 0x04
}AQPollingCardType;
//NFC AQ Parameter 
typedef enum {
	//Reader Mode
	ReaderParameter_base = 0x01,
	//P2P Mode
	P2PParameter_base = 0x02,
	//Card Mode
	CardParameter_base = 0x04
}AQDeviceParameter;


//NFC ReaderMode Event Discovered TargetType
typedef enum P2pNfcActivatedMode{
	PassiveMode=0x00,
	ActiveMode=0x01
}P2pNfcActivatedMode;
//처리 루틴 호출 정의
//PostMessage로 Window 호출
typedef enum {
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
}MyCmdWindowCall;
//
//Command Data Format
typedef enum{
	CmdFormat_None=0x00,
	CmdFormat_Ndef=0x01,
	CmdFormat_Apdu=0x02
}NfcDataFormat;
//Nfc Header index
typedef enum{
	header_full=0x00,
	header_first=0x01,
	header_middle=0x02,
	header_last=0x03
}NfcHeader;
//Media Mime Type
typedef enum {
	mime_text=0x00,
	mime_application=0x01
}MediaMimetype;

#ifdef __cplusplus
	}
#endif	
#endif //__AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__

