#ifndef __NFCTNFMEDIATYPE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __NFCTNFMEDIATYPE_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//Media-type as defined in RFC 2046 [RFC 2046]
class CNfcTnfMediaType {
	//Header
	static const byte NfcApp_Header[4];
	//MIME TYPE
	static const CString MimeType[2];
public:
	//持失切
	CNfcTnfMediaType();
	//社瑚切
	~CNfcTnfMediaType();
	//
	static void makePayloadData(CAQCmdFormat::NfcHeader headertype, CAQCmdFormat::MediaMimetype mime, byte* MimeString, int MimeStringlen, 
								byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
};
#endif //__NFCTNFMEDIATYPE_74F736E25AB94b5dA789E4730F58F2A1_H__