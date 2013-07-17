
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
	switch(strData[0])
	{
	case '#':
		{
			vector<CString> posToken;
			CTypeChangHelp::FirstTokenize(strData, posToken);
			CString delimiters = posToken[0].Right(1);
			CTypeChangHelp::Tokenize(posToken[1].GetBuffer(0), tokens, delimiters.GetBuffer(0));
		}break;
	default:
		{
			CTypeChangHelp::Tokenize(strData, tokens);
		}break;
	}
	switch (tokens[0].GetAt(0))
	{
	case 'G':
		{
			if(tokens[0].Compare(_T("GEN"))==0)
			{
				NfcHeader::Enum headerfirst=NfcHeader::header_full;
				if(tokens[2].GetLength()>MAX_PAYLOADLEN)
					headerfirst=NfcHeader::header4l_full;

				CNfcTnfMediaType::makePayloadData(headerfirst, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), NFCParsebuf, apdulen);
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("GENURLN"))==0)
			{
				NfcHeader::Enum headerfirst=NfcHeader::header_first;
				if(tokens[2].GetLength()>MAX_PAYLOADLEN)
					headerfirst=NfcHeader::header4l_first;

				CNfcTnfMediaType::makePayloadData(headerfirst, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				int urlsize = (int)tokens.size()-1;
				for (int i=3; i < urlsize; i++)
				{
					NfcHeader::Enum headermiddle=NfcHeader::header_middle;
					if(tokens[i].GetLength()>MAX_PAYLOADLEN)
						headermiddle=NfcHeader::header4l_middle;

					CNfcUriRecord::makePayloadData(headermiddle, (byte*)tokens[i].GetBuffer(0), tokens[i].GetLength(), &NFCParsebuf[apdulen], urilen);
					apdulen+=urilen;
					urilen = maxbuflen-apdulen;
				}

				NfcHeader::Enum headerlast=NfcHeader::header_last;
				if(tokens[urlsize].GetLength()>MAX_PAYLOADLEN)
					headerlast=NfcHeader::header4l_last;

				CNfcUriRecord::makePayloadData(headerlast, (byte*)tokens[urlsize].GetBuffer(0), tokens[urlsize].GetLength(), &NFCParsebuf[apdulen], urilen);
				apdulen+=urilen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("GENDN"))==0)
			{
				NfcHeader::Enum headerfirst=NfcHeader::header_first;
				if(tokens[2].GetLength()>MAX_PAYLOADLEN)
					headerfirst=NfcHeader::header4l_first;

				CNfcTnfMediaType::makePayloadData(headerfirst, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				int urlsize = (int)tokens.size()-1;
				for (int i=3; i < urlsize; i++)
				{
					NfcHeader::Enum headermiddle=NfcHeader::header_middle;
					if(tokens[i].GetLength()>MAX_PAYLOADLEN)
						headermiddle=NfcHeader::header4l_middle;

					CNfcTnfMediaType::makePayloadData(headermiddle, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(),(byte*)tokens[i].GetBuffer(0), tokens[i].GetLength(), &NFCParsebuf[apdulen], urilen);
					apdulen+=urilen;
					urilen = maxbuflen-apdulen;
				}

				NfcHeader::Enum headerlast=NfcHeader::header_last;
				if(tokens[urlsize].GetLength()>MAX_PAYLOADLEN)
					headerlast=NfcHeader::header4l_last;

				CNfcTnfMediaType::makePayloadData(headerlast, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[urlsize].GetBuffer(0), tokens[urlsize].GetLength(), &NFCParsebuf[apdulen], urilen);
				apdulen+=urilen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
		}break;
	case 'S':
		{
			if(tokens[0].Compare(_T("SMARTPOSTER"))==0)
			{
				NfcHeader::Enum headerfirst=NfcHeader::header_first;
				if(tokens[1].GetLength()>MAX_PAYLOADLEN)
					headerfirst=NfcHeader::header4l_first;

				CNfcUriRecord::makePayloadDataUTF8Text(headerfirst,(byte*) _T("en"), sizeof(TCHAR)*2, (byte*)tokens[1].GetBuffer(0), sizeof(TCHAR)*tokens[1].GetLength(), NFCParsebuf, apdulen);
				int midlelen = maxbuflen - apdulen;
				CNfcUriRecord::makePayloadData(NfcHeader::header_middle, (byte*)tokens[2].GetBuffer(0), sizeof(TCHAR)*tokens[2].GetLength(), &NFCParsebuf[apdulen], midlelen);
				apdulen+=midlelen;
				midlelen = maxbuflen - apdulen;

				byte Temp11[MAX_COMMANDDATA];
				int Temp11len=MAX_COMMANDDATA;
				NfcHeader::Enum headerfull=NfcHeader::header_full;
				if(tokens[3].GetLength()>MAX_PAYLOADLEN)
					headerfull=NfcHeader::header4l_full;
				CNfcUriRecord::makePayloadData(headerfull, (byte*)tokens[3].GetBuffer(0), sizeof(TCHAR)*tokens[3].GetLength(), &Temp11[0], Temp11len);

				NfcHeader::Enum headerlast=NfcHeader::header_last;
				if(Temp11len>MAX_PAYLOADLEN)
					headerlast=NfcHeader::header4l_last;

				CNfcExternalRecord::makePayloadData(headerlast, (byte*)tokens[4].GetBuffer(0), sizeof(TCHAR)*tokens[4].GetLength(), Temp11, Temp11len, &NFCParsebuf[apdulen], midlelen);
				apdulen+=midlelen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
		}break;
	case 'M':
		{
			if(tokens[0].Compare(_T("MIMEAPP"))==0)
			{
				NfcHeader::Enum headerfull=NfcHeader::header_full;
				if(tokens[2].GetLength()>MAX_PAYLOADLEN)
					headerfull=NfcHeader::header4l_full;

				CNfcTnfMediaType::makePayloadData(headerfull, MediaMimetype::mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), NFCParsebuf, apdulen);
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("MIMEAPP\\n"))==0)
			{
				vector<CString> changetokens;
				CTypeChangHelp::Tokenize(tokens[3].GetBuffer(0), changetokens, tokens[1].GetBuffer(0));
				byte Temp11[MAX_COMMANDDATA];
				memset(Temp11, NULL, MAX_COMMANDDATA);
				int Temp11len=0;
				memcpy(&Temp11[Temp11len],changetokens[0].GetBuffer(0), changetokens[0].GetLength());
				Temp11len=changetokens[0].GetLength();
				for (int i=1; i < (int)changetokens.size(); i++)
				{
					Temp11[Temp11len++]='\n';
					memcpy(&Temp11[Temp11len],changetokens[i].GetBuffer(0), changetokens[i].GetLength());
					Temp11len+=changetokens[i].GetLength();
				}
				NfcHeader::Enum headerfull=NfcHeader::header_full;
				if(Temp11len>MAX_PAYLOADLEN)
					headerfull=NfcHeader::header4l_full;
				CNfcTnfMediaType::makePayloadData(headerfull, MediaMimetype::mime_application, (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), Temp11, Temp11len, NFCParsebuf, apdulen);
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
		}break;
	case 'U':
		{
			if(tokens[0].Compare(_T("URLBASE"))==0)
			{
				NfcHeader::Enum headerfull=NfcHeader::header_full;
				if(tokens[1].GetLength()>MAX_PAYLOADLEN)
					headerfull=NfcHeader::header4l_full;

				CNfcUriRecord::makePayloadData(headerfull, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), NFCParsebuf, apdulen);
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("URLN"))==0)
			{
				NfcHeader::Enum headerfirst=NfcHeader::header_first;
				if(tokens[1].GetLength()>MAX_PAYLOADLEN)
					headerfirst=NfcHeader::header4l_first;

				CNfcUriRecord::makePayloadData(headerfirst, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				int urlsize = (int)tokens.size()-1;
				for (int i=2; i < urlsize; i++)
				{
					NfcHeader::Enum headermiddle=NfcHeader::header_middle;
					if(tokens[i].GetLength()>MAX_PAYLOADLEN)
						headermiddle=NfcHeader::header4l_middle;

					CNfcUriRecord::makePayloadData(headermiddle, (byte*)tokens[i].GetBuffer(0), tokens[i].GetLength(), &NFCParsebuf[apdulen], urilen);
					apdulen+=urilen;
					urilen = maxbuflen-apdulen;
				}

				NfcHeader::Enum headerlast=NfcHeader::header_last;
				if(tokens[urlsize].GetLength()>MAX_PAYLOADLEN)
					headerlast=NfcHeader::header4l_last;

				CNfcUriRecord::makePayloadData(headerlast, (byte*)tokens[urlsize].GetBuffer(0), tokens[urlsize].GetLength(), &NFCParsebuf[apdulen], urilen);
				apdulen+=urilen;
				//NDEF Data가 완성된 len
				NFCParselen = apdulen;
			}
			else if(tokens[0].Compare(_T("URLN4L"))==0)
			{
				NfcHeader::Enum headerfirst=NfcHeader::header_first;
				if(tokens[1].GetLength()>MAX_PAYLOADLEN)
					headerfirst=NfcHeader::header4l_first;

				CNfcUriRecord::makePayloadData(headerfirst, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), NFCParsebuf, apdulen);
				int urilen = maxbuflen-apdulen;
				int urlsize = (int)tokens.size()-1;
				for (int i=2; i < urlsize; i++)
				{
					NfcHeader::Enum headermiddle=NfcHeader::header_middle;
					if(tokens[i].GetLength()>MAX_PAYLOADLEN)
						headermiddle=NfcHeader::header4l_middle;

					CNfcUriRecord::makePayloadData(headermiddle, (byte*)tokens[i].GetBuffer(0), tokens[i].GetLength(), &NFCParsebuf[apdulen], urilen);
					apdulen+=urilen;
					urilen = maxbuflen-apdulen;
				}

				NfcHeader::Enum headerlast=NfcHeader::header_last;
				if(tokens[urlsize].GetLength()>MAX_PAYLOADLEN)
					headerlast=NfcHeader::header4l_last;

				CNfcUriRecord::makePayloadData(headerlast, (byte*)tokens[urlsize].GetBuffer(0), tokens[urlsize].GetLength(), &NFCParsebuf[apdulen], urilen);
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
		UINT totallen = datapos+_typelen+_payloadlen+_idlen;
		if(totallen <= (UINT)strDatalen)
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
	}
	else if(datapos = CNfcTnfMediaType::HeaderCheck(strData, strDatalen, _typelen, _payloadlen, _idlen))
	{
		UINT totallen = datapos+_typelen+_payloadlen+_idlen;
		if(totallen <= (UINT)strDatalen)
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
	}
	else if(datapos = CNfcUriRecord::HeaderCheck(strData, strDatalen, _typelen, _payloadlen, _idlen))
	{
		UINT totallen = datapos+_typelen+_payloadlen+_idlen;
		if(totallen <= (UINT)strDatalen)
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
	}
	return b;
}