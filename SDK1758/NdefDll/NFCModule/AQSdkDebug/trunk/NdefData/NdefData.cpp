
#include "stdAfx.h"

//싱글턴 객체
CNdefData* CNdefData::AQNdefSingle=NULL;
CNdefData* CNdefData::getInstance()
{
	if(AQNdefSingle==NULL)
	{
		AQNdefSingle=new CNdefData();
	}
	return AQNdefSingle;
}
void CNdefData::ReleaseInstance()
{
	if(AQNdefSingle!=NULL)
	{
		delete AQNdefSingle; AQNdefSingle=NULL;
	}
}
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CNdefData::CNdefData(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CNdefData::~CNdefData(void)
{
	ReleaseInstance();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CNdefData::CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen)
{
	int apdulen = maxbuflen;
	NFCParselen = 0;
	vector<CString> tokens;
	CTypeChangHelp::Tokenize(strData, tokens);
	switch (tokens[0].GetAt(0))
	{
	case 'G':
		{
			if(tokens[0].Compare(_T("GEN"))==0)
			{
				CNfcTnfMediaType::makePayloadData(NfcHeader::header_first, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				CNfcUriRecord::makePayloadData(NfcHeader::header_last, (byte*)tokens[3].GetBuffer(0), tokens[3].GetLength(), &NFCParsebuf[apdulen], urilen);
				apdulen+=urilen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("GENURLN"))==0)
			{
				CNfcTnfMediaType::makePayloadData(NfcHeader::header_first, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				int urlsize = (int)tokens.size()-2;
				for (int i=3; i < urlsize; i++)
				{
					CNfcUriRecord::makePayloadData(NfcHeader::header_middle, (byte*)tokens[i].GetBuffer(0), tokens[i].GetLength(), &NFCParsebuf[apdulen], urilen);
					apdulen+=urilen;
					urilen = maxbuflen-apdulen;
				}
				CNfcUriRecord::makePayloadData(NfcHeader::header_last, (byte*)tokens[urlsize].GetBuffer(0), tokens[urlsize].GetLength(), &NFCParsebuf[apdulen], urilen);
				apdulen+=urilen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
		}break;
	case 'S':
		{
			if(tokens[0].Compare(_T("SMARTPOSTER"))==0)
			{
				CNfcUriRecord::makePayloadDataUTF8Text(NfcHeader::header_first,(byte*) _T("en"), sizeof(TCHAR)*2, (byte*)tokens[1].GetBuffer(0), sizeof(TCHAR)*tokens[1].GetLength(), NFCParsebuf, apdulen);
				int midlelen = maxbuflen - apdulen;
				CNfcUriRecord::makePayloadData(NfcHeader::header_middle, (byte*)tokens[2].GetBuffer(0), sizeof(TCHAR)*tokens[2].GetLength(), &NFCParsebuf[apdulen], midlelen);
				apdulen+=midlelen;
				midlelen = maxbuflen - apdulen;

				byte Temp11[MAX_COMMANDDATA];
				int Temp11len=MAX_COMMANDDATA;
				CNfcUriRecord::makePayloadData(NfcHeader::header_full, (byte*)tokens[3].GetBuffer(0), sizeof(TCHAR)*tokens[3].GetLength(), &Temp11[0], Temp11len);

				CNfcExternalRecord::makePayloadData(NfcHeader::header_last, (byte*)tokens[4].GetBuffer(0), sizeof(TCHAR)*tokens[4].GetLength(), Temp11, Temp11len, &NFCParsebuf[apdulen], midlelen);
				apdulen+=midlelen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
		}break;
	case 'M':
		{
			if(tokens[0].Compare(_T("MIMEAPP"))==0)
			{
				CNfcTnfMediaType::makePayloadData(NfcHeader::header_full, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), NFCParsebuf, apdulen);
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
		}break;
	case 'U':
		{
			if(tokens[0].Compare(_T("URLBASE"))==0)
			{
				CNfcUriRecord::makePayloadData(NfcHeader::header_full, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), NFCParsebuf, apdulen);
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("URLN"))==0)
			{
				CNfcUriRecord::makePayloadData(NfcHeader::header_first, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				int urlsize = (int)tokens.size()-1;
				for (int i=2; i < urlsize; i++)
				{
					CNfcUriRecord::makePayloadData(NfcHeader::header_middle, (byte*)tokens[i].GetBuffer(0), tokens[i].GetLength(), &NFCParsebuf[apdulen], urilen);
					apdulen+=urilen;
					urilen = maxbuflen-apdulen;
				}
				CNfcUriRecord::makePayloadData(NfcHeader::header_last, (byte*)tokens[urlsize].GetBuffer(0), tokens[urlsize].GetLength(), &NFCParsebuf[apdulen], urilen);
				apdulen+=urilen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("URLN4L"))==0)
			{
				CNfcUriRecord::makePayloadData(NfcHeader::header4l_first, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				int urlsize = (int)tokens.size()-1;
				for (int i=2; i < urlsize; i++)
				{
					CNfcUriRecord::makePayloadData(NfcHeader::header4l_middle, (byte*)tokens[i].GetBuffer(0), tokens[i].GetLength(), &NFCParsebuf[apdulen], urilen);
					apdulen+=urilen;
					urilen = maxbuflen-apdulen;
				}
				CNfcUriRecord::makePayloadData(NfcHeader::header4l_last, (byte*)tokens[urlsize].GetBuffer(0), tokens[urlsize].GetLength(), &NFCParsebuf[apdulen], urilen);
				apdulen+=urilen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
		}break;
	}
}
//--------------------------------------------------------------
//|
//| Payload 만들기("U" type)
//|
//---------------------------------------------------------------
void CNdefData::NfcUriRecordmakePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcUriRecord::makePayloadData(headertype, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//| Payload 만들기("T" type) UTF-8
//|
//---------------------------------------------------------------
void CNdefData::NfcUriRecordmakePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcUriRecord::makePayloadDataUTF8Text(headertype, lang, langlen, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//| Payload 만들기("T" type) UTF-16
//|
//---------------------------------------------------------------
void CNdefData::NfcUriRecordmakePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcUriRecord::makePayloadDataUTF16Text(headertype, lang, langlen, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//| TNF Media Type Make Payload
//|
//---------------------------------------------------------------
void CNdefData::NfcTnfMediaTypemakePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcTnfMediaType::makePayloadData(headertype, mime, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//| ExternalRecord Make Payload
//|
//---------------------------------------------------------------
void CNdefData::NfcExternalRecordmakePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcExternalRecord::makePayloadData(headertype, tyep, typelen,  payload, payloadlen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//| Mifare
//|
//---------------------------------------------------------------
void CNdefData::NfcUriRecordmakeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcUriRecord::makeMifareWriteData(uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//| Mifare
//|
//---------------------------------------------------------------
void CNdefData::NfcUriRecordNdefmakeMifareWriteData(byte* ndefdata, int ndefdatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcUriRecord::NdefmakeMifareWriteData(ndefdata, ndefdatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CNdefData::NFCDataParser(byte* strData, int strDatalen, int& datapos, byte* NFCParsebuf, int& NFCParselen)
{
	BOOL b = FALSE;
	//NDEF 파싱 후 남은 데이터 위치
	datapos = 0;
	//타입 길이
	int _typelen = 0;
	//payload 길이
	int _payloadlen = 0;
	// id 길이(지금은 없음)
	int _idlen = 0;
	//가져갈 데이터 버퍼 0 으로 초기화
	memset(NFCParsebuf, 0, NFCParselen);
	//가져갈 데이터 길이 0
	NFCParselen = 0;
	if(datapos = CNfcExternalRecord::HeaderCheck(strData, strDatalen, _typelen, _payloadlen, _idlen))
	{
		byte payloadtype[MAX_PATH];
		memset(payloadtype, 0, MAX_PATH);
		memcpy(payloadtype, &strData[datapos], _typelen);
		datapos+=_typelen;
		byte payload[MAX_COMMANDDATA];
		memset(payload, 0, MAX_COMMANDDATA);
		memcpy(payload, &strData[datapos], _payloadlen);
		datapos += _payloadlen;
		b = CNfcExternalRecord::NFCDataParser((char*)payloadtype, payload, _payloadlen, NFCParsebuf, NFCParselen);
	}
	else if(datapos = CNfcTnfMediaType::HeaderCheck(strData, strDatalen, _typelen, _payloadlen, _idlen))
	{
		byte payloadtype[MAX_PATH];
		memset(payloadtype, 0, MAX_PATH);
		memcpy(payloadtype, &strData[datapos], _typelen);
		datapos+=_typelen;
		byte payload[MAX_COMMANDDATA];
		memset(payload, 0, MAX_COMMANDDATA);
		memcpy(payload, &strData[datapos], _payloadlen);
		datapos += _payloadlen;
		b = CNfcTnfMediaType::NFCDataParser((char*)payloadtype, payload, _payloadlen, NFCParsebuf, NFCParselen);
	}
	else if(datapos = CNfcUriRecord::HeaderCheck(strData, strDatalen, _typelen, _payloadlen, _idlen))
	{
		byte payloadtype;
		payloadtype = strData[datapos];
		datapos+=_typelen;
		byte payload[MAX_COMMANDDATA];
		memset(payload, 0, MAX_COMMANDDATA);
		memcpy(payload, &strData[datapos], _payloadlen);
		datapos += _payloadlen;
		 b = CNfcUriRecord::NFCDataParser(payloadtype, payload, _payloadlen, NFCParsebuf, NFCParselen);
	}
	return b;
}