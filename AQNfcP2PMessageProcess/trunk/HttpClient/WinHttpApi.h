// WinHtttApi.h

#ifndef __WINHTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __WINHTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CWinHttpApi
{
	HINTERNET hInternet;
	HINTERNET hHttp;
	HINTERNET hHttpData;
	HINTERNET hURL;
public:

	CWinHttpApi();
	~CWinHttpApi();

	void Gethttpdata();
	
};
#endif//__WINHTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__
