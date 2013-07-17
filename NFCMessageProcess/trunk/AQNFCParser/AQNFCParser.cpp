
#include "stdAfx.h"
#include "AQNFCParser.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAQNFCParser::CAQNFCParser(void):
m_module(NULL),
bLoadModule(FALSE),
mp_CommandNFCData(NULL),
mp_NfcUriRecordmakePayloadData(NULL),
mp_NfcUriRecordmakePayloadDataUTF8Text(NULL),
mp_NfcUriRecordmakePayloadDataUTF16Text(NULL),
mp_NfcTnfMediaTypemakePayloadData(NULL),
mp_NfcExternalRecordmakePayloadData(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAQNFCParser::~CAQNFCParser(void)
{
	if( bLoadModule && m_module!=NULL)
	{
		::FreeLibrary(m_module);
	}
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
BOOL CAQNFCParser::initAQNFCParser(HWND _hWnd, LPCTSTR dlllib)
{
	hWndp=_hWnd;
	bLoadModule=FALSE;
	if(dlllib && *dlllib)
	{
		if(m_module!=NULL)
		{
			::FreeLibrary(m_module);
		}
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
		}
	}
	return bLoadModule;
}
FARPROC CAQNFCParser::GetProcAddressFunc(LPCTSTR lpProcName)
{
	if(m_module==NULL) return NULL;
	TCHAR ProcName[MAX_PATH];
	ZeroMemory(ProcName, MAX_PATH*sizeof(TCHAR));
	memcpy(ProcName, lpProcName, lstrlen(lpProcName)*sizeof(TCHAR));
	FARPROC Farproc = NULL;
	Farproc = ::GetProcAddress(m_module,ProcName);
	return Farproc;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQNFCParser::CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen)
{
	if(mp_CommandNFCData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_CommandNFCData = (type_CommandNFCData) GetProcAddressFunc("CommandNFCData");
		}
	}
	if(mp_CommandNFCData)
		mp_CommandNFCData(strData, maxbuflen, NFCParsebuf, NFCParselen);
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQNFCParser::NfcUriRecordmakePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NfcUriRecordmakePayloadData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NfcUriRecordmakePayloadData = (type_NfcUriRecordmakePayloadData) GetProcAddressFunc("NfcUriRecordmakePayloadData");
		}
	}
	if(mp_NfcUriRecordmakePayloadData)
		mp_NfcUriRecordmakePayloadData(headertype, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQNFCParser::NfcUriRecordmakePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NfcUriRecordmakePayloadDataUTF8Text==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NfcUriRecordmakePayloadDataUTF8Text = (type_NfcUriRecordmakePayloadDataUTF8Text) GetProcAddressFunc("NfcUriRecordmakePayloadDataUTF8Text");
		}
	}
	if(mp_NfcUriRecordmakePayloadDataUTF8Text)
		mp_NfcUriRecordmakePayloadDataUTF8Text(headertype, lang, langlen, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQNFCParser::NfcUriRecordmakePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NfcUriRecordmakePayloadDataUTF16Text==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NfcUriRecordmakePayloadDataUTF16Text = (type_NfcUriRecordmakePayloadDataUTF16Text) GetProcAddressFunc("NfcUriRecordmakePayloadDataUTF16Text");
		}
	}
	if(mp_NfcUriRecordmakePayloadDataUTF16Text)
		mp_NfcUriRecordmakePayloadDataUTF16Text(headertype, lang, langlen, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQNFCParser::NfcTnfMediaTypemakePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NfcTnfMediaTypemakePayloadData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NfcTnfMediaTypemakePayloadData = (type_NfcTnfMediaTypemakePayloadData) GetProcAddressFunc("NfcTnfMediaTypemakePayloadData");
		}
	}
	if(mp_NfcTnfMediaTypemakePayloadData)
		mp_NfcTnfMediaTypemakePayloadData(headertype, mime, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQNFCParser::NfcExternalRecordmakePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NfcExternalRecordmakePayloadData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NfcExternalRecordmakePayloadData = (type_NfcExternalRecordmakePayloadData) GetProcAddressFunc("NfcExternalRecordmakePayloadData");
		}
	}
	if(mp_NfcExternalRecordmakePayloadData)
		mp_NfcExternalRecordmakePayloadData(headertype, tyep, typelen,  payload, payloadlen, NfcParserData, NfcParserDatalen);
}