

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

#include <Windows.h>
#include "NfcTnfMediaType.h"
//길이
#define MAX_COMMANDDATA 1026

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Header (SR 플래그가 1로 설정된 NDEF record)
static const byte NfcApp_Header[4]=
{
	0xD2, //full
	0x92, //first
	0x12, //middle
	0x52  //last
};
//
static const char* MimeType[2]=
{
	"text/",
	"application/"
};

//--------------------------------------------------------------
//|
//| Payload 만들기
//|
//---------------------------------------------------------------
void NfcTnfMediaType_makePayloadData(NfcHeader headertype, MediaMimetype mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//Mime Type String
	//"text/"+mime string or "Application/"+mime string
	byte MimeTypeString[MAX_COMMANDDATA];
	memset(MimeTypeString, NULL, MAX_COMMANDDATA);
	int MimeTypeStringlen = strlen(MimeType[mime]);
	memcpy(&MimeTypeString[0], MimeType[mime],  MimeTypeStringlen);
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
