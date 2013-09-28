#ifndef __NFCTNFMEDIATYPE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __NFCTNFMEDIATYPE_74F736E25AB94b5dA789E4730F58F2A1_H__
/*
	Media type 备己 葛碘
*/
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//Media-type as defined in RFC 2046 [RFC 2046]
class CNfcTnfMediaType {
	//Header
	static const byte NfcApp_Header[8];
	//MIME TYPE
	static const CString MimeType[2];
public:
	//积己磊
	CNfcTnfMediaType();
	//家戈磊
	~CNfcTnfMediaType();

	//string => NDEF
	static void makePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, 
								byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Media type 眉农
	static int HeaderCheck(byte* _Ndefdata, int _Ndefdatalen, int& _typelen, int& _payloadlen, int& _idlen);
	//NDEF => string
	static BOOL NFCDataParser(CString _type, byte* _payload, int _payloadlen, byte* NFCParsebuf, int& NFCParselen);
};
#endif //__NFCTNFMEDIATYPE_74F736E25AB94b5dA789E4730F58F2A1_H__