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
	static const byte Well_Known_Header[8];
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
	//생성자
	CNfcUriRecord();
	//소멸자
	~CNfcUriRecord();

	static CNfcUriRecord urirecord;
	//Payload Type aqcoupon
	static const byte Rtd_Uri_PayloadType[2];

	//Mifare 정의
	//Data Start
	static const byte MifareUri_Start;
	//Data End 
	static const byte MifareUri_End;
	//payload make
	//U uri
	static void makePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//T 표준 Text UTF-8
	static void makePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//T 표준 Text UTF-16
	static void makePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Mifare data
	static void makeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Mifare data Ndef 인수로 갖는다
	static void NdefmakeMifareWriteData(byte* ndefdata, int ndefdatalen, byte* NfcParserData, int& NfcParserDatalen);
	//
	static int HeaderCheck(byte* _Ndefdata, int _Ndefdatalen, int& _typelen, int& _payloadlen, int& _idlen);
	//
	static BOOL NFCDataParser(byte _type, byte* _payload, int _payloadlen, byte* NFCParsebuf, int& NFCParselen);
};
#endif //__NFCURIRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__