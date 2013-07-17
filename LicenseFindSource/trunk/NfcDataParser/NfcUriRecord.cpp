#include "stdAfx.h"
#define MAX_COMMANDDATA 1026
//--------------------------------------------------------------
//|
//|//생성자
//|
//---------------------------------------------------------------
CNfcUriRecord::CNfcUriRecord(void)
{
	AddData((byte) 0x01, "http://www.");
	AddData((byte) 0x02, "https://www.");
	AddData((byte) 0x03, "http://");
	AddData((byte) 0x04, "https://");
	AddData((byte) 0x05, "tel:");
	AddData((byte) 0x06, "mailto:");
	AddData((byte) 0x07, "ftp://anonymous:anonymous@");
	AddData((byte) 0x08, "ftp://ftp.");
	AddData((byte) 0x09, "ftps://");
	AddData((byte) 0x0A, "sftp://");
	AddData((byte) 0x0B, "smb://");
	AddData((byte) 0x0C, "nfs://");
	AddData((byte) 0x0D, "ftp://");
	AddData((byte) 0x0E, "dav://");
	AddData((byte) 0x0F, "news:");
	AddData((byte) 0x10, "telnet://");
	AddData((byte) 0x11, "imap:");
	AddData((byte) 0x12, "rtsp://");
	AddData((byte) 0x13, "urn:");
	AddData((byte) 0x14, "pop:");
	AddData((byte) 0x15, "sip:");
	AddData((byte) 0x16, "sips:");
	AddData((byte) 0x17, "tftp:");
	AddData((byte) 0x18, "btspp://");
	AddData((byte) 0x19, "btl2cap://");
	AddData((byte) 0x1A, "btgoep://");
	AddData((byte) 0x1B, "tcpobex://");
	AddData((byte) 0x1C, "irdaobex://");
	AddData((byte) 0x1D, "file://");
	AddData((byte) 0x1E, "urn:epc:id:");
	AddData((byte) 0x1F, "urn:epc:tag:");
	AddData((byte) 0x20, "urn:epc:pat:");
	AddData((byte) 0x21, "urn:epc:raw:");
	AddData((byte) 0x22, "urn:epc:");
	AddData((byte) 0x23, "urn:nfc:");
}

//--------------------------------------------------------------
//|
//|//소멸자
//|
//---------------------------------------------------------------
CNfcUriRecord::~CNfcUriRecord(void)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Uri
CAtlList<CNfcUriRecord::mItem,CNfcUriRecord::MyTraits> CNfcUriRecord::storage;
//Payload Type "U"
const byte CNfcUriRecord::Rtd_Uri_PayloadType[1]={0x55}; //

//Mifare 정의
//Data Start
const byte CNfcUriRecord::MifareUri_Start=0x03;
//Data End 
const byte CNfcUriRecord::MifareUri_End=0xFE;

//Header (SR 플래그가 1로 설정된 NDEF record)
const byte CNfcUriRecord::Well_Known_Header[4]=
{
	0xD1, //full
	0x91, //first
	0x11, //middle
	0x51  //last
};
//--------------------------------------------------------------
//|
//| Payload 만들기
//|
//---------------------------------------------------------------
byte* CNfcUriRecord::makePayloadData(NfcAppHeader headertype, CString mimetype, CString key, CString uridata, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//Uri find
	byte _cmd;
	GetCmd(key, _cmd);
	//
	NfcParserData[NfcParserDatalen++]=Well_Known_Header[headertype];
	//type 0x55 "U" 길이
	NfcParserData[NfcParserDatalen++]=mimetype.GetLength()&0xFF;
	//키 변환Uri
	int payloadlen;
	int uridatapoint=0;
	//key가 있을 때
	if(_cmd)
	{
		payloadlen = uridata.GetLength()-key.GetLength();
		uridatapoint = key.GetLength();
	}
	else
	{
		payloadlen = uridata.GetLength();
		uridatapoint = 0;
	}
	//URI 1byte, payload len
	NfcParserData[NfcParserDatalen++]=(payloadlen+1)&0xFF;
	//"U" RTD_URI type
	memcpy(&NfcParserData[NfcParserDatalen], mimetype.GetBuffer(), mimetype.GetLength());
	NfcParserDatalen+=mimetype.GetLength();
	//URI cmd byte 값으로 대체
	NfcParserData[NfcParserDatalen++]=_cmd;
	//
	memcpy(&NfcParserData[NfcParserDatalen], uridata.GetBuffer()+uridatapoint, payloadlen);
	NfcParserDatalen += payloadlen;
	return NfcParserData;
}
//--------------------------------------------------------------
//|
//| Payload 만들기
//|
//---------------------------------------------------------------
byte* CNfcUriRecord::makePayloadData(NfcAppHeader headertype, CString mimetype, CString uridata, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//Uri find
	byte _cmd;
	CString key;
	KeyFindCmd(uridata, key, _cmd);
	//
	NfcParserData[NfcParserDatalen++]=Well_Known_Header[headertype];
	//type 0x55 "U" 길이
	NfcParserData[NfcParserDatalen++]=mimetype.GetLength()&0xFF;
	//키 변환Uri
	int payloadlen;
	int uridatapoint=0;
	//key가 있을 때
	if(_cmd)
	{
		payloadlen = uridata.GetLength()-key.GetLength();
		uridatapoint = key.GetLength();
	}
	else
	{
		payloadlen = uridata.GetLength();
		uridatapoint = 0;
	}
	//URI 1byte, payload len
	NfcParserData[NfcParserDatalen++]=(payloadlen+1)&0xFF;
	//"U" RTD_URI type
	memcpy(&NfcParserData[NfcParserDatalen], mimetype.GetBuffer(), mimetype.GetLength());
	NfcParserDatalen+=mimetype.GetLength();
	//URI cmd byte 값으로 대체
	NfcParserData[NfcParserDatalen++]=_cmd;
	//
	memcpy(&NfcParserData[NfcParserDatalen], uridata.GetBuffer()+uridatapoint, payloadlen);
	NfcParserDatalen += payloadlen;
	return NfcParserData;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CNfcUriRecord::AddData(int _cmd, CString _cmdName)
{
	BOOL b=FALSE;
	mItem add_teim;
	add_teim.cmd=_cmd&0xFF;
	add_teim.cmdName=_cmdName;
	storage.AddTail(add_teim);
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CNfcUriRecord::GetCmd(CString _cmdName, byte& _cmd)
{
	BOOL b=FALSE;
	mItem search_item;
	search_item.cmd=_cmd;
	search_item.cmdName=_cmdName;
	POSITION pos =  storage.Find(search_item);
	if(pos!=NULL)
	{
		_cmd = storage.GetAt(pos).cmd;
		b=TRUE;
	}	
	else{_cmd=0x00;}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CNfcUriRecord::KeyFindCmd(CString uridata, CString& _cmdName, byte& _cmd)
{
	BOOL b=FALSE;
	mItem search_item;
	POSITION pos = storage.GetHeadPosition();
	while(pos)
	{
		search_item = storage.GetAt(pos);
		if(search_item.cmdName.Compare(uridata.Left(search_item.cmdName.GetLength())))
		{
			_cmdName = search_item.cmdName;
			_cmd = search_item.cmd;
			b = TRUE; break;
		}
		storage.GetNext(pos);
	}
	if(b==FALSE)
	{
		_cmdName = "";
		_cmd = 0x00;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| Mifare Data 만들기
//|
//---------------------------------------------------------------
int CNfcUriRecord::makeMifareWriteData(CString uridata, byte* NfcParserData, int& NfcParserDatalen)
{
	byte apdu[MAX_COMMANDDATA];
	int apdulen = MAX_COMMANDDATA;
	makePayloadData(uriheader_full, "U", uridata, apdu, apdulen);
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	NfcParserData[NfcParserDatalen++]=MifareUri_Start;
	NfcParserData[NfcParserDatalen++]=apdulen&0xFF;
	memcpy(&NfcParserData[NfcParserDatalen], &apdu[0], apdulen);
	NfcParserDatalen += apdulen;
	NfcParserData[NfcParserDatalen++]=MifareUri_End; //Mifare 끝
	return NfcParserDatalen;
}