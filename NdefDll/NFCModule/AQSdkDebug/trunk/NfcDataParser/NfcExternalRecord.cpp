#include "stdAfx.h"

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
const byte CNfcExternalRecord::External_Header[8]=
{
	0xD4, //full
	0x94, //first
	0x14, //middle
	0x54,  //last
	0xC4, //4l full
	0x84, //4l first
	0x04, //4l middle
	0x44  //4l last
};
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CNfcExternalRecord::makePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//
	NfcParserData[NfcParserDatalen++]=External_Header[headertype];
	//type len
	NfcParserData[NfcParserDatalen++]=typelen&0xFF;
	switch (headertype)
	{
	case NfcHeader::header_full:
	case NfcHeader::header_first:
	case NfcHeader::header_middle:
	case NfcHeader::header_last:
		{
			//
			NfcParserData[NfcParserDatalen++]=(payloadlen)&0xFF;
		}break;
	case NfcHeader::header4l_full:
	case NfcHeader::header4l_first:
	case NfcHeader::header4l_middle:
	case NfcHeader::header4l_last:
		{
			NfcParserData[NfcParserDatalen++] = (byte) ((payloadlen >> 24) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) ((payloadlen >> 16) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) ((payloadlen >> 8) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) (payloadlen & 0xFF);
		}break;
	}
	//external type 
	memcpy(&NfcParserData[NfcParserDatalen], &tyep[0], typelen);
	NfcParserDatalen+=typelen;
	//payload
	memcpy(&NfcParserData[NfcParserDatalen], &payload[0], payloadlen);
	NfcParserDatalen += payloadlen;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
int CNfcExternalRecord::HeaderCheck(byte* _Ndefdata, int& _typelen, int& _payloadlen, int& _idlen)
{
	int Ndefpos=0;
	switch (_Ndefdata[0])
	{
	case 0xD4:
	case 0x94:
	case 0x14:
	case 0x54:
		{
			_typelen = _Ndefdata[1];
			_payloadlen = _Ndefdata[2];
			Ndefpos = 3;
		}break;
	case 0xC4:
	case 0x84:
	case 0x04:
	case 0x44:
		{
			_typelen = _Ndefdata[1];
			_payloadlen += (int) _Ndefdata[2]<<24;
			_payloadlen += (int) _Ndefdata[3]<<16;
			_payloadlen += (int) _Ndefdata[4]<<8;
			_payloadlen += (int) _Ndefdata[5];
			Ndefpos = 6;
		}break;
	}
	return Ndefpos;
}