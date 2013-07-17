// NativeExplorer.h

#ifndef __NATIVEEXPLORER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __NATIVEEXPLORER_B7A15A9D01DC403996FC45F7F92F52D3_H__

#define WORS_SUCCESS	0
#define WORS_TIMEOUT	-1
#define WORS_DESTROYED	-2

class CNativeExplorer
{
	static void doEvents(HWND hwnd);
	//
	static HRESULT WaitOnReadyState(HWND hwnd, READYSTATE rs, DWORD timeout, IWebBrowser2 *webBrowser2);
	//
	static HRESULT GetWeb(IWebBrowser2 *webBrowser2Result, IHTMLDocument2 **htmlDoc2Result);
	//
	static BSTR TStr2BStr(HWND hwnd, const TCHAR *string);
	//
	static TCHAR* BStr2TStr(HWND hwnd, BSTR strIn);
	//
	static BOOL GetWeb(IWebBrowser2 **webBrowser2Result, BOOL bMenu, BOOL bToolBar, 
		BOOL bAddressBar, BOOL bStatusBar, BOOL bResize, 
		int x, int y, int cx, int cy) ;
public:
	CNativeExplorer();
	~CNativeExplorer();
	//
	static long DisplayHTMLStr(HWND hwnd, const TCHAR *string);
};

#endif//__NATIVEEXPLORER_B7A15A9D01DC403996FC45F7F92F52D3_H__
