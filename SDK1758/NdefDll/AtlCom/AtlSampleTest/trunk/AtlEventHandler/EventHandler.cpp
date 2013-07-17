
#include "stdafx.h"
#include "EventHandler.h"

STDMETHODIMP CEventHandler::raw_GetNfcData (BSTR nfcdata, LONG datalen)
{
	CString str(nfcdata);
	
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(0), len);
	PostMessage(hMainWnd, WM_NFCMODULERECVDATA,MAKEWPARAM(0, 0),(LPARAM)data);

	return S_OK;
}
