

//Nfc Header index
static enum NfcHeader{
	header_full=0x00,
	header_first=0x01,
	header_middle=0x02,
	header_last=0x03
};
#include <Windows.h>
#include "NfcUriRecord.h"
#define MAX_COMMANDDATA 1026

struct NfcUri{
	byte uribyte;
	const char* uristring;
};

//Uri 파서 객체
//--------------------------------------------------------------
//|
//|//생성자
//|
//---------------------------------------------------------------
static NfcUri NfcUriRecordData[36]=
{
	{(byte) 0x01, "http://www."},
	{(byte) 0x02, "https://www."},
	{(byte) 0x03, "http://"},
	{(byte) 0x04, "https://"},
	{(byte) 0x05, "tel:"},
	{(byte) 0x06, "mailto:"},
	{(byte) 0x07, "ftp://anonymous:anonymous@"},
	{(byte) 0x08, "ftp://ftp."},
	{(byte) 0x09, "ftps://"},
	{(byte) 0x0A, "sftp://"},
	{(byte) 0x0B, "smb://"},
	{(byte) 0x0C, "nfs://"},
	{(byte) 0x0D, "ftp://"},
	{(byte) 0x0E, "dav://"},
	{(byte) 0x0F, "news:"},
	{(byte) 0x10, "telnet://"},
	{(byte) 0x11, "imap:"},
	{(byte) 0x12, "rtsp://"},
	{(byte) 0x13, "urn:"},
	{(byte) 0x14, "pop:"},
	{(byte) 0x15, "sip:"},
	{(byte) 0x16, "sips:"},
	{(byte) 0x17, "tftp:"},
	{(byte) 0x18, "btspp://"},
	{(byte) 0x19, "btl2cap://"},
	{(byte) 0x1A, "btgoep://"},
	{(byte) 0x1B, "tcpobex://"},
	{(byte) 0x1C, "irdaobex://"},
	{(byte) 0x1D, "file://"},
	{(byte) 0x1E, "urn:epc:id:"},
	{(byte) 0x1F, "urn:epc:tag:"},
	{(byte) 0x20, "urn:epc:pat:"},
	{(byte) 0x21, "urn:epc:raw:"},
	{(byte) 0x22, "urn:epc:"},
	{(byte) 0x23, "urn:nfc:"},
	{(byte) 0x00, NULL}
};

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Payload Type "U"
const byte Rtd_Uri_PayloadType[1]={0x55}; //

//Mifare 정의
//Data Start
const byte MifareUri_Start=0x03;
//Data End 
const byte MifareUri_End=0xFE;

//Header (SR 플래그가 1로 설정된 NDEF record)
const byte Well_Known_Header[4]=
{
	0xD1, //full
	0x91, //first
	0x11, //middle
	0x51  //last
};
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GetCmd(char* _cmdName, byte* _cmd)
{
	BOOL b=FALSE;
	NfcUri* pos = &NfcUriRecordData[0];
	while(pos->uribyte)
	{
		if(strcmp(_cmdName, pos->uristring)==0)
		{
			b = TRUE; break;
		}
		pos++;
	}
	if(pos->uristring!=NULL)
	{
		*_cmd = pos->uribyte;
		b=TRUE;
	}	
	else{*_cmd=0x00;}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL KeyFindCmd(char* uridata, byte* _cmdName, int* _cmdNamelen, byte* _cmd)
{
	BOOL b=FALSE;
	NfcUri* pos = &NfcUriRecordData[0];
	while(pos->uribyte)
	{
		char cmpName[MAX_PATH];
		memset(cmpName,0,MAX_PATH);
		memcpy(cmpName, uridata, strlen(pos->uristring));
		if(strcmp(cmpName, pos->uristring)==0)
		{
			b = TRUE; break;
		}
		pos++;
	}
	if(pos->uristring!=NULL)
	{

		*_cmd = pos->uribyte;
		*_cmdNamelen = strlen(pos->uristring);
		memcpy(_cmdName, pos->uristring, *_cmdNamelen);
		b=TRUE;
	}	
	else{*_cmd=0x00;}
	return b;
}
//--------------------------------------------------------------
//|
//| Payload 만들기
//|
//---------------------------------------------------------------
void NfcUriRecord_makePayloadData(NfcHeader headertype, byte* key, int keylen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//Uri find
	byte _cmd;
	GetCmd((char*)key, &_cmd);
	//
	NfcParserData[NfcParserDatalen++]=Well_Known_Header[headertype];
	//type 0x55 "U" 길이
	NfcParserData[NfcParserDatalen++]=1;
	//키 변환Uri
	int payloadlen;
	int uridatapoint=0;
	//key가 있을 때
	if(_cmd)
	{
		payloadlen = uridatalen-keylen;
		uridatapoint = keylen;
	}
	else
	{
		payloadlen = uridatalen;
		uridatapoint = 0;
	}
	//URI 1byte, payload len
	NfcParserData[NfcParserDatalen++]=(payloadlen+1)&0xFF;
	//"U" RTD_URI type
	memcpy(&NfcParserData[NfcParserDatalen++], Rtd_Uri_PayloadType, 1);
	//URI cmd byte 값으로 대체
	NfcParserData[NfcParserDatalen++]=_cmd;
	//
	memcpy(&NfcParserData[NfcParserDatalen], &uridata[uridatapoint], payloadlen);
	NfcParserDatalen += payloadlen;
}
//--------------------------------------------------------------
//|
//| Payload 만들기
//|
//---------------------------------------------------------------
void NfcUriRecord_makePayloadData(NfcHeader headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//Uri find
	byte _cmd;
	byte key[MAX_PATH]={0,};
	int keylen = 0;
	KeyFindCmd((char*)uridata, key, &keylen, &_cmd);
	//
	NfcParserData[NfcParserDatalen++]=Well_Known_Header[headertype];
	//type 0x55 "U" 길이
	NfcParserData[NfcParserDatalen++]=1;
	//키 변환Uri
	int payloadlen;
	int uridatapoint=0;
	//key가 있을 때
	if(_cmd)
	{
		payloadlen = uridatalen-keylen;
		uridatapoint = keylen;
	}
	else
	{
		payloadlen = uridatalen;
		uridatapoint = 0;
	}
	//URI 1byte, payload len
	NfcParserData[NfcParserDatalen++]=(payloadlen+1)&0xFF;
	//"U" RTD_URI type
	memcpy(&NfcParserData[NfcParserDatalen++], Rtd_Uri_PayloadType, 1);
	//URI cmd byte 값으로 대체
	NfcParserData[NfcParserDatalen++]=_cmd;
	//
	memcpy(&NfcParserData[NfcParserDatalen], &uridata[uridatapoint], payloadlen);
	NfcParserDatalen += payloadlen;
}

//--------------------------------------------------------------
//|
//| Mifare Data 만들기
//|
//---------------------------------------------------------------
void NfcUriRecord_makeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	byte apdu[MAX_COMMANDDATA];
	int apdulen = MAX_COMMANDDATA;
	NfcUriRecord_makePayloadData(header_full, uridata, uridatalen, apdu, apdulen);
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	NfcParserData[NfcParserDatalen++]=MifareUri_Start;
	NfcParserData[NfcParserDatalen++]=apdulen&0xFF;
	memcpy(&NfcParserData[NfcParserDatalen], &apdu[0], apdulen);
	NfcParserDatalen += apdulen;
	NfcParserData[NfcParserDatalen++]=MifareUri_End; //Mifare 끝
}