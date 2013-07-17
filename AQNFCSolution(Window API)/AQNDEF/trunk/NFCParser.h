// NFCParser.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"
// 
extern "C" __declspec(dllimport) void  _stdcall CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
// 
extern "C" __declspec(dllimport) void  _stdcall NfcUriRecordmakePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
// 
extern "C" __declspec(dllimport) void  _stdcall NfcUriRecordmakePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
// 
extern "C" __declspec(dllimport) void  _stdcall NfcUriRecordmakePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
// 
extern "C" __declspec(dllimport) void  _stdcall NfcTnfMediaTypemakePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
// 
extern "C" __declspec(dllimport) void  _stdcall NfcExternalRecordmakePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen);
//
extern "C" __declspec(dllimport) void  _stdcall NfcUriRecordmakeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
//
extern "C" __declspec(dllimport) void __stdcall  NfcUriRecordNdefmakeMifareWriteData(byte* ndefdata, int ndefdatalen, byte* NfcParserData, int& NfcParserDatalen);
//
extern "C" __declspec(dllimport) BOOL __stdcall  NFCDataParser(byte* strData, int strDatalen, int& datapos, byte* NFCParsebuf, int& NFCParselen)