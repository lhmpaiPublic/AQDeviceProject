
#ifndef __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
/*
	string 입력형식에 대한 NDEF 변경을 위한 모듈
	NDEF를 만들기 위해서는 정해진 규칙에 맞게 string을 전달 받아야 함
	
	1. URI type : NfcUriRecord
	2. Media type : NfcTnfMediaType
	3. External type : NfcExternalRecord
*/
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CNdefData
{
	//싱글턴 객체
	static CNdefData* AQNdefSingle;
public:
	//AQ device 클래스 인스턴스 생성
	static CNdefData* getInstance();
	//AQ device 클래스 인스턴스 객체 소멸
	static void ReleaseInstance();
	//생성자
	CNdefData(void);
	//소멸자
	~CNdefData(void);
	//정해진 규칙의 string을 이용하여 NDEF로 변환 함수
	void CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
	//ndef 형식을 알고 있을 때 사용하는 함수
	//URI U type
	void NfcUriRecordmakePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//URI T type UTF-8
	void NfcUriRecordmakePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//URI T type UTF-16
	void NfcUriRecordmakePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);

	//Media type 구성 함수
	void NfcTnfMediaTypemakePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
	
	//External Type 구성 함수
	void NfcExternalRecordmakePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen);
	
	//Mifare Card Ndef 생성
	void NfcUriRecordmakeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//
	void NfcUriRecordNdefmakeMifareWriteData(byte* ndefdata, int ndefdatalen, byte* NfcParserData, int& NfcParserDatalen);
	
	//NDEF에서 Data 추출
	BOOL NFCDataParser(byte* strData, int strDatalen, int& datapos, byte* NFCParsebuf, int& NFCParselen);
};
#endif// __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
