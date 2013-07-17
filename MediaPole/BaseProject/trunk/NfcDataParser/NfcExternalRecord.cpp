#include "stdAfx.h"
#define MAX_COMMANDDATA 1026

//Uri 파서 객체
//--------------------------------------------------------------
//|
//|//생성자
//|
//---------------------------------------------------------------
CNfcExternalRecord::CNfcExternalRecord(void)
{
}

//--------------------------------------------------------------
//|
//|//소멸자
//|
//---------------------------------------------------------------
CNfcExternalRecord::~CNfcExternalRecord(void)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

//Header
const byte CNfcExternalRecord::External_Header[4]=
{
	0xD4, //full
	0x94, //first
	0x14, //middle
	0x54  //last
};
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CNfcExternalRecord::makePayloadData(NfcHeader headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//
	NfcParserData[NfcParserDatalen++]=External_Header[headertype];
	//type len
	NfcParserData[NfcParserDatalen++]=typelen&0xFF;
	//
	NfcParserData[NfcParserDatalen++]=(payloadlen)&0xFF;
	//external type 
	memcpy(&NfcParserData[NfcParserDatalen], &tyep[0], typelen);
	NfcParserDatalen+=typelen;
	//payload
	memcpy(&NfcParserData[NfcParserDatalen], &payload[0], payloadlen);
	NfcParserDatalen += payloadlen;
}