#ifndef __NFCEXTERNALRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __NFCEXTERNALRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__
/*
	External NDEF 구성 모듈
*/
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CNfcExternalRecord {

	//Header
	static const byte External_Header[8];
public:
	//생성자
	CNfcExternalRecord();
	//소멸자
	~CNfcExternalRecord();


	//payload make
	//string => NDEF 구성
	static void makePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen);
	//External Type 체크 함수
	static int HeaderCheck(byte* _Ndefdata, int _Ndefdatalen, int& _typelen, int& _payloadlen, int& _idlen);
	//NDEF => string Data 추출
	static BOOL NFCDataParser(CString _type, byte* _payload, int _payloadlen, byte* NFCParsebuf, int& NFCParselen);
};
#endif //__NFCEXTERNALRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__