// NFCParser.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

// 정의된 string => NDEF
extern "C" __declspec(dllexport) void __stdcall  CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen) 
{ 
	if(CNdefData::getInstance())
	{
		CNdefData::getInstance()->CommandNFCData(strData, maxbuflen, NFCParsebuf, NFCParselen);
	}
} 
// Uri U type 구성
extern "C" __declspec(dllexport) void __stdcall  NfcUriRecordmakePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{ 
	CNdefData::getInstance()->NfcUriRecordmakePayloadData(headertype, uridata, uridatalen, NfcParserData, NfcParserDatalen);
} 
// Uri T type UTF-8 구성
extern "C" __declspec(dllexport) void __stdcall  NfcUriRecordmakePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{ 
	CNdefData::getInstance()->NfcUriRecordmakePayloadDataUTF8Text(headertype, lang, langlen, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}  
// Uri T type UTF-16 구성
extern "C" __declspec(dllexport) void __stdcall  NfcUriRecordmakePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen) 
{ 
	CNdefData::getInstance()->NfcUriRecordmakePayloadDataUTF16Text(headertype, lang, langlen, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}  
// 
// Media type 구성
extern "C" __declspec(dllexport) void __stdcall  NfcTnfMediaTypemakePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{ 
	CNdefData::getInstance()->NfcTnfMediaTypemakePayloadData(headertype, mime, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
} 
// 
// External type 구성
extern "C" __declspec(dllexport) void __stdcall  NfcExternalRecordmakePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen)
{ 
	CNdefData::getInstance()->NfcExternalRecordmakePayloadData(headertype, tyep, typelen,  payload, payloadlen, NfcParserData, NfcParserDatalen);
} 
// Mifare type
extern "C" __declspec(dllexport) void __stdcall  NfcUriRecordmakeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{ 
	CNdefData::getInstance()->NfcUriRecordmakeMifareWriteData(uridata, uridatalen, NfcParserData, NfcParserDatalen);
} 
// Mifare type
extern "C" __declspec(dllexport) void __stdcall  NfcUriRecordNdefmakeMifareWriteData(byte* ndefdata, int ndefdatalen, byte* NfcParserData, int& NfcParserDatalen)
{ 
	CNdefData::getInstance()->NfcUriRecordNdefmakeMifareWriteData(ndefdata, ndefdatalen, NfcParserData, NfcParserDatalen);
}
// NDEF => string 추출
extern "C" __declspec(dllexport) BOOL __stdcall  NFCDataParser(byte* strData, int strDatalen, int& datapos,  byte* NFCParsebuf, int& NFCParselen)
{ 
	return CNdefData::getInstance()->NFCDataParser(strData, strDatalen, datapos, NFCParsebuf, NFCParselen);
}