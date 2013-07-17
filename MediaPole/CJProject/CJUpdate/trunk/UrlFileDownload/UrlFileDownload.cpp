
#include "stdafx.h"
#include "UrlFileDownload.h"
CUrlFileDownload::CUrlFileDownload()
{
}
CUrlFileDownload::~CUrlFileDownload()
{
}
void CUrlFileDownload::DownloadToFile(LPCTSTR url, LPCTSTR filename, DWORD timeout)
{
	callback.SetStatusCallback(this, url, timeout);
	HRESULT hRez = ::URLDownloadToFile(NULL, url, filename, 0, &callback);
	if(hRez==S_OK)
	{
		//download ok
	}
	else
	{
		//download failed
	}
}
BOOL CUrlFileDownload::Prograsscallback(ULONG ulProgress, ULONG ulProgressMax, ULONG ulStatusCode, LPCWSTR wszStatusText)
{
	switch (ulStatusCode)
	{
	case BINDSTATUS_FINDINGRESOURCE:
		break;
	case BINDSTATUS_CONNECTING:
		break;
	case BINDSTATUS_REDIRECTING:
		break;
	case BINDSTATUS_BEGINDOWNLOADDATA:
		break;
	case BINDSTATUS_DOWNLOADINGDATA:
		break;
	case BINDSTATUS_ENDDOWNLOADDATA:
		break;
	default:
		break;
	}
	return TRUE;
}