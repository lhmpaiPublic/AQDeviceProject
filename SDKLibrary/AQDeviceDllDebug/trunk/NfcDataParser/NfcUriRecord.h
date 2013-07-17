#ifndef __NFCURIRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __NFCURIRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CNfcUriRecord {

	struct mItem
	{
		byte cmd;
		CString cmdName;
	};
	class MyTraits : public CElementTraits<mItem>
	{
	public:
		static bool CompareElements(const mItem& element1, const mItem& element2)
		{
			if(element1.cmdName.Compare(element2.cmdName)==0)
				return true;
			else
				return false;
		}
	};
	//Well Know Header
	static const byte Well_Known_Header[4];
	//
	static BOOL AddData(int _cmd, CString _cmdName);
	//
	static BOOL GetCmd(CString _cmdName, byte& _cmd);
	//
	static BOOL KeyFindCmd(CString uridata, CString& _cmdName, byte& _cmd);
	//NFC Forum well-known type [NFC RTD]
	//uri mime type storage
	static CAtlList<mItem,MyTraits> storage;
public:
	enum NfcAppHeader{
		uriheader_full=0x00,
		uriheader_first=0x01,
		uriheader_middle=0x02,
		uriheader_last=0x03
	};
	//생성자
	CNfcUriRecord();
	//소멸자
	~CNfcUriRecord();

	//Payload Type aqcoupon
	static const byte Rtd_Uri_PayloadType[1];

	//Mifare 정의
	//Data Start
	static const byte MifareUri_Start;
	//Data End 
	static const byte MifareUri_End;
	//payload make
	//key  set
	static void makePayloadData(CAQCmdFormat::NfcHeader headertype, byte* key, int keylen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//key find
	static void makePayloadData(CAQCmdFormat::NfcHeader headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Mifare data
	static void makeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
};
#endif //__NFCURIRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__