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
namespace NfcMediaHeader
{
	//Nfc Header index
	enum Enum{
		header_full=0xD2,
		header_first=0x92,
		header_middle=0x12,
		header_last=0x52,
		header4l_full=0xC2,
		header4l_first=0x82,
		header4l_middle=0x02,
		header4l_last=0x42
	};
}
//Header (SR 플래그가 1로 설정된 NDEF record)
const byte CNfcTnfMediaType::NfcApp_Header[8]=
{
	0xD2, //full
	0x92, //first
	0x12, //middle
	0x52,  //last
	0xC2, //4l full
	0x82, //4l first
	0x02, //4l middle
	0x42  //4l last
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
void CNfcTnfMediaType::makePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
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
	switch (headertype)
	{
	case NfcHeader::header_full:
	case NfcHeader::header_first:
	case NfcHeader::header_middle:
	case NfcHeader::header_last:
		{
			//
			NfcParserData[NfcParserDatalen++]=(payloaddatalen)&0xFF;
		}break;
	case NfcHeader::header4l_full:
	case NfcHeader::header4l_first:
	case NfcHeader::header4l_middle:
	case NfcHeader::header4l_last:
		{
			NfcParserData[NfcParserDatalen++] = (byte) ((payloaddatalen >> 24) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) ((payloaddatalen >> 16) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) ((payloaddatalen >> 8) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) (payloaddatalen & 0xFF);
		}break;
	}
	//type(mime type)
	memcpy(&NfcParserData[NfcParserDatalen], MimeTypeString, MimeTypeStringlen);
	NfcParserDatalen+=MimeTypeStringlen;
	//id
	//empty
	//payload
	memcpy(&NfcParserData[NfcParserDatalen], payloaddata, payloaddatalen);
	NfcParserDatalen += payloaddatalen;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
int CNfcTnfMediaType::HeaderCheck(byte* _Ndefdata, int _Ndefdatalen, int& _typelen, int& _payloadlen, int& _idlen)
{
	int Ndefpos=0;
	switch (_Ndefdata[0])
	{
	case NfcMediaHeader::header_full:
	case NfcMediaHeader::header_first:
	case NfcMediaHeader::header_middle:
	case NfcMediaHeader::header_last:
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
	case NfcMediaHeader::header4l_full:
	case NfcMediaHeader::header4l_first:
	case NfcMediaHeader::header4l_middle:
	case NfcMediaHeader::header4l_last:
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
BOOL CNfcTnfMediaType::NFCDataParser(CString _type, byte* _payload, int _payloadlen, byte* NFCParsebuf, int& NFCParselen)
{	
	BOOL b = FALSE;
	if(MimeType[0].Compare(_type.Left(MimeType[0].GetLength()))==0)
	{
		int datapos = 0;
		memcpy(&NFCParsebuf[0], &_payload[datapos], _payloadlen-datapos);
		NFCParselen = _payloadlen-datapos;
		b = TRUE;
	}
	else if(MimeType[1].Compare(_type.Left(MimeType[1].GetLength()))==0)
	{
		int datapos = 0;
		memcpy(&NFCParsebuf[0], &_payload[datapos], _payloadlen-datapos);
		NFCParselen = _payloadlen-datapos;
		b = TRUE;
	}
	
	return b;
}