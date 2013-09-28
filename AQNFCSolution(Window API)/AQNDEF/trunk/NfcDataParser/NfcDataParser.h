
#ifndef __NFCDATAPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __NFCDATAPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__
/*
	NDEF를 구성하기 위해 정의
	NDEF의 이진 데이터를 정의하고 있음
*/
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//Nfc Header index
#define MAX_PAYLOADLEN 255
namespace NfcHeader
{
	enum Enum{
		header_full=0x00,
		header_first=0x01,
		header_middle=0x02,
		header_last=0x03,
		header4l_full=0x04,
		header4l_first=0x05,
		header4l_middle=0x06,
		header4l_last=0x07
	};
}
//Media Mime Type
namespace MediaMimetype
{
	enum Enum{
		mime_text=0x00,
		mime_application=0x01
	};
}
#include "NfcTnfMediaType.h"
#include "NfcUriRecord.h"
#include "NfcExternalRecord.h"
#include "../NdefData/NdefData.h"
#endif //__NFCDATAPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__