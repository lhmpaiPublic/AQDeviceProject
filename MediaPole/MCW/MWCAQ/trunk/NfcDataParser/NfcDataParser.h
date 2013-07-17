
#ifndef __NFCDATAPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __NFCDATAPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//Nfc Header index
enum NfcHeader{
	header_full=0x00,
	header_first=0x01,
	header_middle=0x02,
	header_last=0x03
};
//Media Mime Type
enum MediaMimetype{
	mime_text=0x00,
	mime_application=0x01
};

#include "NfcTnfMediaType.h"
#include "NfcUriRecord.h"
#include "NfcExternalRecord.h"
#endif //__NFCDATAPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__