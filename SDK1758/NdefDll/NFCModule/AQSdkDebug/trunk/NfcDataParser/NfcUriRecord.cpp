#include "stdAfx.h"

//Uri
CAtlList<CNfcUriRecord::mItem,CNfcUriRecord::MyTraits> CNfcUriRecord::storage;
//Uri 파서 객체
CNfcUriRecord CNfcUriRecord::urirecord;
//Uri 파서 객체
//--------------------------------------------------------------
//|
//|//생성자
//|
//---------------------------------------------------------------
CNfcUriRecord::CNfcUriRecord(void)
{
	AddData((byte) 0x01, "http://www.");
	AddData((byte) 0x02, "https://www.");
	AddData((byte) 0x03, "http://");
	AddData((byte) 0x04, "https://");
	AddData((byte) 0x05, "tel:");
	AddData((byte) 0x06, "mailto:");
	AddData((byte) 0x07, "ftp://anonymous:anonymous@");
	AddData((byte) 0x08, "ftp://ftp.");
	AddData((byte) 0x09, "ftps://");
	AddData((byte) 0x0A, "sftp://");
	AddData((byte) 0x0B, "smb://");
	AddData((byte) 0x0C, "nfs://");
	AddData((byte) 0x0D, "ftp://");
	AddData((byte) 0x0E, "dav://");
	AddData((byte) 0x0F, "news:");
	AddData((byte) 0x10, "telnet://");
	AddData((byte) 0x11, "imap:");
	AddData((byte) 0x12, "rtsp://");
	AddData((byte) 0x13, "urn:");
	AddData((byte) 0x14, "pop:");
	AddData((byte) 0x15, "sip:");
	AddData((byte) 0x16, "sips:");
	AddData((byte) 0x17, "tftp:");
	AddData((byte) 0x18, "btspp://");
	AddData((byte) 0x19, "btl2cap://");
	AddData((byte) 0x1A, "btgoep://");
	AddData((byte) 0x1B, "tcpobex://");
	AddData((byte) 0x1C, "irdaobex://");
	AddData((byte) 0x1D, "file://");
	AddData((byte) 0x1E, "urn:epc:id:");
	AddData((byte) 0x1F, "urn:epc:tag:");
	AddData((byte) 0x20, "urn:epc:pat:");
	AddData((byte) 0x21, "urn:epc:raw:");
	AddData((byte) 0x22, "urn:epc:");
	AddData((byte) 0x23, "urn:nfc:");
}

//--------------------------------------------------------------
//|
//|//소멸자
//|
//---------------------------------------------------------------
CNfcUriRecord::~CNfcUriRecord(void)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
namespace NfcUriRecordHeader
{
	//Nfc Header index
	enum Enum{
		header_full=0xD1,
		header_first=0x91,
		header_middle=0x11,
		header_last=0x51,
		header4l_full=0xC1,
		header4l_first=0x81,
		header4l_middle=0x01,
		header4l_last=0x41
	};
}
//Payload Type "U"
const byte CNfcUriRecord::Rtd_Uri_PayloadType[2]={0x55, 0x54}; //

//Mifare 정의
//Data Start
const byte CNfcUriRecord::MifareUri_Start=0x03;
//Data End 
const byte CNfcUriRecord::MifareUri_End=0xFE;

//Header (SR 플래그가 1로 설정된 NDEF record)
const byte CNfcUriRecord::Well_Known_Header[8]=
{
	0xD1, //full
	0x91, //first
	0x11, //middle
	0x51,  //last
	0xC1, //4l full
	0x81, //4l first
	0x01, //4l middle
	0x41  //4l last
};
//--------------------------------------------------------------
//|
//| Payload 만들기("U" type)
//|
//---------------------------------------------------------------
void CNfcUriRecord::makePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//Uri find
	byte _cmd;
	CString key;
	KeyFindCmd((char*)uridata, key,  _cmd);
	//
	NfcParserData[NfcParserDatalen++]=Well_Known_Header[headertype];
	//type 0x55 "U" 길이
	NfcParserData[NfcParserDatalen++]=1;
	//키 변환Uri
	int payloadlen;
	int uridatapoint=0;
	//key가 있을 때
	if(_cmd)
	{
		payloadlen = uridatalen-key.GetLength();
		uridatapoint = key.GetLength();
	}
	else
	{
		payloadlen = uridatalen;
		uridatapoint = 0;
	}
	//URI 1byte, payload len
	int payloadlentemp = payloadlen+1;
	switch (headertype)
	{
	case NfcHeader::header_full:
	case NfcHeader::header_first:
	case NfcHeader::header_middle:
	case NfcHeader::header_last:
		{
			//
			NfcParserData[NfcParserDatalen++]=(payloadlentemp)&0xFF;
		}break;
	case NfcHeader::header4l_full:
	case NfcHeader::header4l_first:
	case NfcHeader::header4l_middle:
	case NfcHeader::header4l_last:
		{
			NfcParserData[NfcParserDatalen++] = (byte) ((payloadlentemp >> 24) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) ((payloadlentemp >> 16) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) ((payloadlentemp >> 8) & 0xFF);
			NfcParserData[NfcParserDatalen++] = (byte) (payloadlentemp & 0xFF);
		}break;
	}
	//"U" RTD_URI type
	NfcParserData[NfcParserDatalen++]= Rtd_Uri_PayloadType[0];
	//URI cmd byte 값으로 대체
	NfcParserData[NfcParserDatalen++]=_cmd;
	//
	memcpy(&NfcParserData[NfcParserDatalen], &uridata[uridatapoint], payloadlen);
	NfcParserDatalen += payloadlen;
}
//--------------------------------------------------------------
//|
//| Payload 만들기("T" type) UTF-8
//|
//---------------------------------------------------------------
void CNfcUriRecord::makePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//
	NfcParserData[NfcParserDatalen++]=Well_Known_Header[headertype];
	//type 0x54 "T" 길이
	NfcParserData[NfcParserDatalen++]=1;
	//UTF8 "en" 인코딩 추가 파일
	byte endcoding[10];
	int endcodinglen = 0;
	memset(&endcoding[0], 0, 10);
	endcoding[endcodinglen++]=langlen&0xFF;
	memcpy(&endcoding[endcodinglen], lang, langlen);
	endcodinglen+=langlen;

	//endcodinglen, payload len
	NfcParserData[NfcParserDatalen++]=(uridatalen+endcodinglen)&0xFF;
	//"T" RTD_URI type
	NfcParserData[NfcParserDatalen++]= Rtd_Uri_PayloadType[1];
	//encoding string 
	memcpy(&NfcParserData[NfcParserDatalen], &endcoding[0], endcodinglen);
	NfcParserDatalen+=endcodinglen;
	//
	memcpy(&NfcParserData[NfcParserDatalen], &uridata[0], uridatalen);
	NfcParserDatalen += uridatalen;
}
//--------------------------------------------------------------
//|
//| Payload 만들기("T" type) UTF-16
//|
//---------------------------------------------------------------
void CNfcUriRecord::makePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	//
	NfcParserData[NfcParserDatalen++]=Well_Known_Header[headertype];
	//type 0x54 "T" 길이
	NfcParserData[NfcParserDatalen++]=1;
	//UTF8 "en" 인코딩 추가 파일
	byte endcoding[10];
	int endcodinglen = 0;
	memset(&endcoding[0], 0, 10);
	endcoding[endcodinglen++]=(langlen&0xFF)|0x80;
	memcpy(&endcoding[endcodinglen], lang, langlen);
	endcodinglen+=langlen;

	//endcodinglen, payload len
	NfcParserData[NfcParserDatalen++]=(uridatalen+endcodinglen)&0xFF;
	//"T" RTD_URI type
	NfcParserData[NfcParserDatalen++]= Rtd_Uri_PayloadType[1];
	//encoding string 
	memcpy(&NfcParserData[NfcParserDatalen], &endcoding[0], endcodinglen);
	NfcParserDatalen+=endcodinglen;
	//
	memcpy(&NfcParserData[NfcParserDatalen], &uridata[0], uridatalen);
	NfcParserDatalen += uridatalen;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CNfcUriRecord::AddData(int _cmd, CString _cmdName)
{
	BOOL b=FALSE;
	mItem add_teim;
	add_teim.cmd=_cmd&0xFF;
	add_teim.cmdName=_cmdName;
	storage.AddTail(add_teim);
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CNfcUriRecord::GetCmd(CString _cmdName, byte& _cmd)
{
	BOOL b=FALSE;
	mItem search_item;
	search_item.cmd=_cmd;
	search_item.cmdName=_cmdName;
	POSITION pos =  storage.Find(search_item);
	if(pos!=NULL)
	{
		_cmd = storage.GetAt(pos).cmd;
		b=TRUE;
	}	
	else{_cmd=0x00;}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CNfcUriRecord::KeyFindCmd(CString uridata, CString& _cmdName, byte& _cmd)
{
	BOOL b=FALSE;
	mItem search_item;
	POSITION pos = storage.GetHeadPosition();
	while(pos)
	{
		search_item = storage.GetAt(pos);
		if(search_item.cmdName.Compare(uridata.Left(search_item.cmdName.GetLength()))==0)
		{
			_cmdName = search_item.cmdName;
			_cmd = search_item.cmd;
			b = TRUE; break;
		}
		storage.GetNext(pos);
	}
	if(b==FALSE)
	{
		_cmdName = "";
		_cmd = 0x00;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| Mifare Data 만들기
//|
//---------------------------------------------------------------
void CNfcUriRecord::makeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	byte apdu[MAX_COMMANDDATA];
	int apdulen = MAX_COMMANDDATA;
	makePayloadData(NfcHeader::header_full, uridata, uridatalen, apdu, apdulen);
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	NfcParserData[NfcParserDatalen++]=MifareUri_Start;
	NfcParserData[NfcParserDatalen++]=apdulen&0xFF;
	memcpy(&NfcParserData[NfcParserDatalen], &apdu[0], apdulen);
	NfcParserDatalen += apdulen;
	NfcParserData[NfcParserDatalen++]=MifareUri_End; //Mifare 끝
}
//--------------------------------------------------------------
//|
//| //Mifare data Ndef 인수로 갖는다
//|
//---------------------------------------------------------------
void CNfcUriRecord::NdefmakeMifareWriteData(byte* ndefdata, int ndefdatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	//배열 초기화
	memset(NfcParserData, NULL, NfcParserDatalen);
	NfcParserDatalen=0;
	NfcParserData[NfcParserDatalen++]=MifareUri_Start;
	NfcParserData[NfcParserDatalen++]=ndefdatalen&0xFF;
	memcpy(&NfcParserData[NfcParserDatalen], &ndefdata[0], ndefdatalen);
	NfcParserDatalen += ndefdatalen;
	NfcParserData[NfcParserDatalen++]=MifareUri_End; //Mifare 끝
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
int CNfcUriRecord::HeaderCheck(byte* _Ndefdata, int _Ndefdatalen, int& _typelen, int& _payloadlen, int& _idlen)
{
	int Ndefpos=0;
	switch (_Ndefdata[0])
	{
	case NfcUriRecordHeader::header_full:
	case NfcUriRecordHeader::header_first:
	case NfcUriRecordHeader::header_middle:
	case NfcUriRecordHeader::header_last:
		{
			if(_Ndefdatalen > 3)
			{
				//타입 길이
				_typelen = _Ndefdata[1];
				//payload 데이터 길이
				_payloadlen = _Ndefdata[2];
				// header, typelen, payloadlen 저장소 길이
				Ndefpos = 3;
				//총 길이
				int totallen = Ndefpos + _typelen + _payloadlen;
				if(totallen > _Ndefdatalen)
				{
					Ndefpos = 0; _typelen = 0; _payloadlen = 0;
				}
			}
		}break;
	case NfcUriRecordHeader::header4l_full:
	case NfcUriRecordHeader::header4l_first:
	case NfcUriRecordHeader::header4l_middle:
	case NfcUriRecordHeader::header4l_last:
		{
			if(_Ndefdatalen > 6)
			{
				//type 길이
				_typelen = _Ndefdata[1];
				//payload 길이
				_payloadlen += (int) _Ndefdata[2]<<24;
				_payloadlen += (int) _Ndefdata[3]<<16;
				_payloadlen += (int) _Ndefdata[4]<<8;
				_payloadlen += (int) _Ndefdata[5];
				// header, typelen, payloadlen 저장소 길이
				Ndefpos = 6;
				//총 길이
				int totallen = Ndefpos + _typelen + _payloadlen;
				if(totallen > _Ndefdatalen)
				{
					Ndefpos = 0; _typelen = 0; _payloadlen = 0;
				}
			}
		}break;
	}
	return Ndefpos;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CNfcUriRecord::NFCDataParser(byte _type, byte* _payload, int _payloadlen, byte* NFCParsebuf, int& NFCParselen)
{	
	BOOL b = FALSE;
	switch(_type)
	{
	case 'U':
		{
			POSITION pos = storage.GetHeadPosition();
			while(pos)
			{
				mItem search_item;
				search_item = storage.GetAt(pos);
				if(search_item.cmd==_payload[0])
				{
					CString key = _T("");
					key = search_item.cmdName;
					int keylen = key.GetLength();
					memcpy(&NFCParsebuf[NFCParselen], key.GetBuffer(0), keylen);
					NFCParselen=keylen;
					break;
				}
				storage.GetNext(pos);
			}
			memcpy(&NFCParsebuf[NFCParselen], &_payload[1], _payloadlen-1);
			NFCParselen += (_payloadlen-1);
			b = TRUE;
		}break;
	case 'T':
		{
			int datapos = 0;
			byte Ttype = _payload[0]&0x80;
			byte encodingTlen = _payload[0]&0x7F;
			datapos=1+encodingTlen;
			switch (Ttype)
			{
			case 0://UTF-8
				{
					wchar_t strUnicode[MAX_PATH] = {0,}; 
					char    strUTF8[MAX_PATH] = {0,}; 
					memcpy(strUTF8, &_payload[datapos], _payloadlen-datapos);
					// 이건 사실 멀티바이트지만 UTF8이라고 생각해주세요 -_-;; 
					int nLen = MultiByteToWideChar(CP_UTF8, 0, strUTF8, strlen(strUTF8), NULL, NULL);
					MultiByteToWideChar(CP_UTF8, 0, strUTF8, strlen(strUTF8), strUnicode, nLen); 
					CString str(strUnicode);
					int strlenvalue = str.GetLength();
					memcpy(&NFCParsebuf[0], str.GetBuffer(0), strlenvalue);
					NFCParselen = strlenvalue;
					b = TRUE;
				}break;
			case 1://UTF-16
				{
					wchar_t strUnicode[MAX_PATH] = {0,};
					memcpy(strUnicode, &_payload[datapos], _payloadlen-datapos);
					CString str(strUnicode);
					int strlenvalue = str.GetLength();
					memcpy(&NFCParsebuf[0], str.GetBuffer(0), strlenvalue);
					NFCParselen = strlenvalue;
					b = TRUE;
				}break;
			}
		}break;
	}
	return b;
}