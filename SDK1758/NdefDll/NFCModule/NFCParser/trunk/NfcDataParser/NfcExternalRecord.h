#ifndef __NFCEXTERNALRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __NFCEXTERNALRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CNfcExternalRecord {

	//Header
	static const byte External_Header[8];
public:
	//持失切
	CNfcExternalRecord();
	//社瑚切
	~CNfcExternalRecord();


	//payload make
	//
	static void makePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen);
	//
	static int HeaderCheck(byte* _Ndefdata, int _Ndefdatalen, int& _typelen, int& _payloadlen, int& _idlen);
	//
	static BOOL NFCDataParser(CString _type, byte* _payload, int _payloadlen, byte* NFCParsebuf, int& NFCParselen);
};
#endif //__NFCEXTERNALRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__