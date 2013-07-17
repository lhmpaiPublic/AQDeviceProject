#include "stdAfx.h"

#define MAX_COMMANDDATA 1026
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
void CNfcTnfMediaType::makePayloadData(NfcHeader headertype, MediaMimetype mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//Mime Type String
	//"text/"+mime string or "Application/"+mime string
	byte MimeTypeString[MAX_COMMANDDATA];
	memset(MimeTypeString, NULL, MAX_COMMANDDATA);
	int MimeTypeStringlen = MimeType[mime].GetLength();
	CString Mime = MimeType[mime];
	memcpy(&MimeTypeString[0], Mime.GetBuffer(), MimeTypeStringlen) ;
	//
	memcpy(&MimeTypeString[MimeTypeStringlen], MimeString, MimeStringlen) ;
	MimeTypeStringlen+=MimeStringlen;

	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	//transfer nfc data len
	NfcParserDatalen=0;
	//Ndef Header
	NfcParserData[NfcParserDatalen++]=NfcApp_Header[headertype];
	//type len
	NfcParserData[NfcParserDatalen++]=MimeTypeStringlen&0xFF;
	//id len
	//empty
	//payload len
	NfcParserData[NfcParserDatalen++]=payloaddatalen&0xFF;
	//type(mime type)
	memcpy(&NfcParserData[NfcParserDatalen], MimeTypeString, MimeTypeStringlen);
	NfcParserDatalen+=MimeTypeStringlen;
	//id
	//empty
	//payload
	memcpy(&NfcParserData[NfcParserDatalen], payloaddata, payloaddatalen);
	NfcParserDatalen += payloaddatalen;
}
