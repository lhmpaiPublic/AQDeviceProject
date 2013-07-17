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
	static enum mimetype{
		mime_text=0x00,
		mime_application=0x01
	};
	static enum NfcAppHeader{
		appheader_full=0x00,
		appheader_first=0x01,
		appheader_middle=0x02,
		appheader_last=0x03
	};
	//持失切
	CNfcTnfMediaType();
	//社瑚切
	~CNfcTnfMediaType();
	//
	static byte* makePayloadData(NfcAppHeader headertype, mimetype mime, CString MimeString, CString payloaddata, byte* NfcParserData, int& NfcParserDatalen);
};
#endif //__NFCTNFMEDIATYPE_74F736E25AB94b5dA789E4730F58F2A1_H__