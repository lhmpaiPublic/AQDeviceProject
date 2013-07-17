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
namespace NfcExternalHeader
{
	//Nfc Header index
	enum Enum{
		header_full=0xD4,
		header_first=0x94,
		header_middle=0x14,
		header_last=0x54,
		header4l_full=0xC4,
		header4l_first=0x84,
		header4l_middle=0x04,
		header4l_last=0x44
	};
}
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
int CNfcExternalRecord::HeaderCheck(byte* _Ndefdata, int _Ndefdatalen, int& _typelen, int& _payloadlen, int& _idlen)
{
	int Ndefpos=0;
	switch (_Ndefdata[0])
	{
	case NfcExternalHeader::header_full:
	case NfcExternalHeader::header_first:
	case NfcExternalHeader::header_middle:
	case NfcExternalHeader::header_last:
		{
			if(_Ndefdatalen > 3)
			{
				//타입 길이
				_typelen = _Ndefdata[1];
				//payload 데이터 길이
				_payloadlen = _Ndefdata[2];
				// header, typelen, payloadlen 저장소 길이
				Ndefpos = 3;
				//총 길이
				int totallen = Ndefpos + _typelen + _payloadlen;
				if(totallen > _Ndefdatalen)
				{
					Ndefpos = 0; _typelen = 0; _payloadlen = 0;
				}
			}
		}break;
	case NfcExternalHeader::header4l_full:
	case NfcExternalHeader::header4l_first:
	case NfcExternalHeader::header4l_middle:
	case NfcExternalHeader::header4l_last:
		{
			if(_Ndefdatalen > 6)
			{
				//type 길이
				_typelen = _Ndefdata[1];
				//payload 길이
				_payloadlen += (int) _Ndefdata[2]<<24;
				_payloadlen += (int) _Ndefdata[3]<<16;
				_payloadlen += (int) _Ndefdata[4]<<8;
				_payloadlen += (int) _Ndefdata[5];
				// header, typelen, payloadlen 저장소 길이
				Ndefpos = 6;
				//총 길이
				int totallen = Ndefpos + _typelen + _payloadlen;
				if(totallen > _Ndefdatalen)
				{
					Ndefpos = 0; _typelen = 0; _payloadlen = 0;
				}
			}
		}break;
	}
	return Ndefpos;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CNfcExternalRecord::NFCDataParser(CString _type, byte* _payload, int _payloadlen, byte* NFCParsebuf, int& NFCParselen)
{	
	BOOL b = FALSE;
	if(_type.Compare(_T(""))==0)
	{
		int datapos = 0;
		memcpy(&NFCParsebuf[0], &_payload[datapos], _payloadlen-datapos);
		NFCParselen = _payloadlen-datapos;
		b = TRUE;
	}
	else
	{
		int datapos = 0;
		memcpy(&NFCParsebuf[0], &_payload[datapos], _payloadlen-datapos);
		NFCParselen = _payloadlen-datapos;
		b = TRUE;
	}
	return b;
}