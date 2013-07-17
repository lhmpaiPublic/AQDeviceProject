
#ifndef __AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

static enum AQStxE{
	stx_aqformat = 0x02
};

static enum AQNFCWriteType{
	NFCWrite_NdefDataWrite = 0x20,
	NFCWrite_MifareWrite = 0x32,
	NFCWrite_NppClient = 0x53,
	NFCWrite_None = 0xFF
};
//NFC Mode 타입
static enum AQPollingEventMode{
	PollingEventType_Composite = 0x00,
	PollingEventType_Reader = 0x01,
	PollingEventType_P2p = 0x02,
	PollingEventType_Card = 0x03,
	PollingEventType_None = 0xFF
};
//NFC Polling P2P 타입
static enum AQPollingP2PType{
	P2P_None = 0x00,
	P2P_106Kpassive = 0x01,
	P2P_212Kpassive = 0x02,
	P2P_424Kpassive = 0x04,
	P2P_106Kactive = 0x08,
	P2P_212Kactive = 0x10,
	P2P_424Kactive = 0x20
};
//NFC Polling Card 타입
static enum AQPollingCardType{
	//Card Emulation Mode Setting
	Card_None = 0x00,
	Card_Hostcard = 0x01,
	Card_Swpcard = 0x02,
	Card_Wicard = 0x04
};
//NFC AQ Parameter 
static enum AQDeviceParameter{
	//Reader Mode
	ReaderParameter_base = 0x01,
	//P2P Mode
	P2PParameter_base = 0x02,
	//Card Mode
	CardParameter_base = 0x04
};


//NFC ReaderMode Event Discovered TargetType
static enum P2pNfcActivatedMode{
	PassiveMode=0x00,
	ActiveMode=0x01
};
//처리 루틴 호출 정의
//PostMessage로 Window 호출
static enum MyCmdWindowCall{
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
//
//Command Data Format
static enum NfcDataFormat{
	CmdFormat_None=0x00,
	CmdFormat_Ndef=0x01,
	CmdFormat_Apdu=0x02
};

#endif //__AQCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__

