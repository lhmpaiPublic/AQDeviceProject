#ifndef __NFCURIRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __NFCURIRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
	//payload make
	//key  set
	void NfcUriRecord_makePayloadData(NfcHeader headertype, byte* key, int keylen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//key find
	void NfcUriRecord_makePayloadData(NfcHeader headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Mifare data
	void NfcUriRecord_makeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
#endif //__NFCURIRECORD_74F736E25AB94b5dA789E4730F58F2A1_H__