//

#ifndef __WEBPAGE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __WEBPAGE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#include "Weblib.h"
class CWebPage
{
	HMODULE  m_module;
	BOOL   bLoadModule;
	HWND	hWndp;

	// Where we store the pointers to CWebPage.dll's functions
	EmbedBrowserObjectPtr		*LpEmbedBrowserObject;
	UnEmbedBrowserObjectPtr		*LpUnEmbedBrowserObject;
	GetWebPtrsPtr				*LpGetWebPtrs;
	DisplayHTMLStrPtr			*LpDisplayHTMLStr;
	DisplayHTMLPagePtr			*LpDisplayHTMLPage;
	ResizeBrowserPtr			*LpResizeBrowser;
	WaitOnReadyStatePtr			*LpWaitOnReadyState;
	GetWebElementPtr			*LpGetWebElement;
	CreateWebEvtHandlerPtr		*LpCreateWebEvtHandler;
	SetWebReturnValuePtr		*LpSetWebReturnValue;

public:
	CWebPage();
	~CWebPage();
	//
	BOOL initWebCmd(HWND _hWnd, LPCTSTR dlllib);
	//
	FARPROC GetProcAddressFunc(LPCSTR lpProcName);
	//
	long  EmbedBrowserObject();
	//
	void UnEmbedBrowserObject();
	//
	HRESULT GetWebPtrs(IWebBrowser2 **webBrowser2Result, IHTMLDocument2 **htmlDoc2Result);
	//
#ifdef UNICODE
	long DisplayHTMLStr(const WCHAR *string);
#else
	long DisplayHTMLStr(const char *string);
#endif
#ifdef UNICODE
	long DisplayHTMLPage(const WCHAR *webPageName);
#else
	long DisplayHTMLPage(const char *webPageName);
#endif
	void ResizeBrowser(DWORD width, DWORD height);
	//
	HRESULT WaitOnReadyState(READYSTATE rs, DWORD timeout, IWebBrowser2 *webBrowser2);

#ifdef UNICODE
	IHTMLElement * GetWebElement(IHTMLDocument2 *htmlDoc2, const WCHAR *name, INT nIndex);
#else
	IHTMLElement * GetWebElement(IHTMLDocument2 *htmlDoc2, const char *name, INT nIndex);
#endif
	//
	IDispatch * CreateWebEvtHandler(IHTMLDocument2 * htmlDoc2, DWORD extraData, long id, IUnknown *obj, void *userdata);
	//
	HRESULT SetWebReturnValue(IHTMLEventObj *htmlEvent, BOOL returnVal);


	void TagDebug();

	void TagDebug2();

	void MousePointValue();

	void DebugEditCall(CString str);
};

#endif//__WEBPAGE_B7A15A9D01DC403996FC45F7F92F52D3_H__
