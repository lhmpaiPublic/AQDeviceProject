#include "stdAfx.h"

//--------------------------------------------------------------
//|
//|//생성자
//|
//---------------------------------------------------------------
CNfcTnfMediaType::CNfcTnfMediaType(void)
{

}

//--------------------------------------------------------------
//|
//|//소멸자
//|
//---------------------------------------------------------------
CNfcTnfMediaType::~CNfcTnfMediaType(void)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Header (SR 플래그가 1로 설정된 NDEF record)
const byte CNfcTnfMediaType::NfcApp_Header[4]=
{
	0xD2, //full
	0x92, //first
	0x12, //middle
	0x52  //last
};
//
const CString CNfcTnfMediaType::MimeType[2]=
{
	"text/",
	"application/"
};

//--------------------------------------------------------------
//|
//| Payload 만들기
//|
//---------------------------------------------------------------
byte* CNfcTnfMediaType::makePayloadData(NfcAppHeader headertype, mimetype mime, CString MimeString, CString payloaddata, byte* NfcParserData, int& NfcParserDatalen)
{
	//Mime Type String
	//"text/"+mime string or "Application/"+mime string
	CString MimeTypeString = MimeType[mime]+MimeString;
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	//transfer nfc data len
	NfcParserDatalen=0;
	//Ndef Header
	NfcParserData[NfcParserDatalen++]=NfcApp_Header[headertype];
	//type len
	NfcParserData[NfcParserDatalen++]=MimeTypeString.GetLength()&0xFF;
	//id len
	//empty
	//payload len
	NfcParserData[NfcParserDatalen++]=payloaddata.GetLength()&0xFF;
	//type(mime type)
	memcpy(&NfcParserData[NfcParserDatalen], MimeTypeString.GetBuffer(), MimeTypeString.GetLength());
	NfcParserDatalen+=MimeTypeString.GetLength();
	//id
	//empty
	//payload
	memcpy(&NfcParserData[NfcParserDatalen], payloaddata.GetBuffer(), payloaddata.GetLength());
	NfcParserDatalen += payloaddata.GetLength();
	//ndef
	return NfcParserData;
}
