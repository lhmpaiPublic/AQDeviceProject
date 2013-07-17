
#include "stdafx.h"
static const wchar_t AppUrl[] = {L"app:"};
static const wchar_t Blank[] = {L"about:blank"};
//
static const SAFEARRAYBOUND ArrayBound = {1, 0};
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
CNativeExplorer::CNativeExplorer()
{
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
CNativeExplorer::~CNativeExplorer()
{
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
HRESULT CNativeExplorer::GetWeb(IWebBrowser2 *webBrowser2Result, IHTMLDocument2 **htmlDoc2Result)
{
	// Make sure he supplied at least one of the return handles. If not, we
	// have nothing to do here
	if (webBrowser2Result || htmlDoc2Result)
	{
		// Does the caller want the IHTMLDocument2 object for the browser?
		if (htmlDoc2Result)
		{
			LPDISPATCH		lpDispatch = NULL;

			// Set his handle to 0 initially
			*htmlDoc2Result = (struct IHTMLDocument2 *)lpDispatch;

			// First, we need the IDispatch object
			webBrowser2Result->get_Document(&lpDispatch);
			if (lpDispatch)
			{
				// Get the IHTMLDocument2 object embedded within the IDispatch object
				lpDispatch->QueryInterface(IID_IHTMLDocument2, (void **)htmlDoc2Result);

				// Release the IDispatch object now that we have the IHTMLDocument2
				lpDispatch->Release();
			}
		}
	}
	return(S_OK);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BSTR CNativeExplorer::TStr2BStr(HWND hwnd, const TCHAR *string)
{
	BSTR	bstr;

	if (!IsWindowUnicode(hwnd))
	{
		WCHAR		*buffer;
		DWORD		size;

		size = MultiByteToWideChar(CP_ACP, 0, (char *)string, -1, 0, 0);
		if (!(buffer = (WCHAR *)GlobalAlloc(GMEM_FIXED, sizeof(WCHAR) * size))) return(0);
		MultiByteToWideChar(CP_ACP, 0, (char *)string, -1, buffer, size);
		bstr = SysAllocString(buffer);
		GlobalFree(buffer);
	}
	else
		bstr = SysAllocString((WCHAR *)string);

	return(bstr);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
TCHAR* CNativeExplorer::BStr2TStr(HWND hwnd, BSTR strIn)
{
	DWORD	size;
	TCHAR	*strOut;

	if (!IsWindowUnicode(hwnd))
	{
		size = WideCharToMultiByte(CP_ACP, 0, (WCHAR *)((char *)strIn + 2), -1, 0, 0, 0, 0);
		if ((strOut = (TCHAR *) GlobalAlloc(GMEM_FIXED, size)))
			WideCharToMultiByte(CP_ACP, 0, (WCHAR *)((char *)strIn + 2), -1, (char *)strOut, size, 0, 0);
	}
	else
	{
		size = (*((short *)strIn) + 1) * sizeof(wchar_t);
		if ((strOut = (TCHAR *) GlobalAlloc(GMEM_FIXED, size)))
			CopyMemory(strOut, (char *)strIn + 2, size);
	}
	return(strOut);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
long CNativeExplorer::DisplayHTMLStr(HWND hwnd, const TCHAR *string)
{	
	IHTMLDocument2	*htmlDoc2;
	IWebBrowser2	*webBrowser2;
	SAFEARRAY		*sfArray;
	VARIANT			myURL;
	VARIANT			*pVar;

	VariantInit(&myURL);
	myURL.vt = VT_BSTR;

	// Get the browser's IWebBrowser2 object.
	if(GetWeb(&webBrowser2, FALSE, FALSE, FALSE, FALSE, FALSE, 0, 0, 200, 200))
	{
		LPDISPATCH		lpDispatch = NULL;
		webBrowser2->get_Document(&lpDispatch);
		// Ok, now the pointer to our IWebBrowser2 object is in 'webBrowser2', and so its VTable is
		// webBrowser2->lpVtbl.

		// Before we can get the IHTMLDocument2, we actually need to have some HTML page loaded in
		// the browser. So, let's load an empty HTML page. Then, once we have that empty page, we
		// can get that IHTMLDocument2 and call its write() to stuff our HTML string into it.

		// Call the IWebBrowser2 object's get_Document so we can get its DISPATCH object. I don't know why you
		// don't get the DISPATCH object via the browser object's QueryInterface(), but you don't.

		// Give a URL that causes the browser to display an empty page.
		myURL.bstrVal = SysAllocString(&Blank[0]);

		// Call the Navigate2() function to actually display the page.
		webBrowser2->Navigate2(&myURL, 0, 0, 0, 0);

		// Wait for blank page to finish loading
		if (WaitOnReadyState(hwnd, READYSTATE_COMPLETE, 1000, webBrowser2) != WORS_DESTROYED)
		{
			SysFreeString(myURL.bstrVal);

			// Get the browser's IHTMLDocument2 object.
			if (!GetWeb(webBrowser2, &htmlDoc2))
			{
				// Ok, now the pointer to our IHTMLDocument2 object is in 'htmlDoc2', and so its VTable is
				// htmlDoc2->lpVtbl.

				// Our HTML must be in the form of a BSTR. And it must be passed to write() in an
				// array of "VARIENT" structs. So let's create all that.
				if ((sfArray = SafeArrayCreate(VT_VARIANT, 1, (SAFEARRAYBOUND *)&ArrayBound)))
				{
					if (!SafeArrayAccessData(sfArray, (void **)&pVar))
					{
						pVar->vt = VT_BSTR;

						// Store our BSTR pointer in the VARIENT.
						if ((pVar->bstrVal = TStr2BStr(hwnd, string)))
						{
							// Pass the VARIENT with its BSTR to write() in order to shove our desired HTML string
							// into the body of that empty page we created above.
							htmlDoc2->write(sfArray);

							// Close the document. If we don't do this, subsequent calls to DisplayHTMLStr
							// would append to the current contents of the page
							htmlDoc2->close();

							// Success. Just set this to something other than VT_BSTR to flag success
							++myURL.vt;

							// Normally, we'd need to free our BSTR, but SafeArrayDestroy() does it for us
							//						SysFreeString(pVar->bstrVal);
						}

						// Free the array. This also frees the VARIENT that SafeArrayAccessData created for us,
						// and even frees the BSTR we allocated with SysAllocString
						SafeArrayDestroy(sfArray);
					}
				}

				// Release the IHTMLDocument2 object.
				htmlDoc2->Release();
			}
		}
		else
			SysFreeString(myURL.bstrVal);

		// Release the IWebBrowser2 object.
		webBrowser2->Release();
	}

	// No error?
	if (myURL.vt != VT_BSTR)
		return(0);
	// An error
	return(-1);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
HRESULT CNativeExplorer::WaitOnReadyState(HWND hwnd, READYSTATE rs, DWORD timeout, IWebBrowser2 *webBrowser2)
{
	READYSTATE		rsi;
	DWORD			dwStart;

	// If the caller didn't supply the IWebBrowser2, then we need to get it (and
	// release it when we're done)
	if (!webBrowser2)
	{
		rs = (READYSTATE) WORS_DESTROYED;
		return((HRESULT)rs);
	}

	// Get the current ready state of the loading page
	webBrowser2->get_ReadyState(&rsi);
	rs = (READYSTATE) WORS_SUCCESS;
	if (rsi < rs)
	{
		// Ok, the loading page is not yet in the state that the caller
		// requires. We need to timeout. We can't just Sleep() for the
		// specified amount of time. Why? Because a page will not load
		// unless we are emptying out certain messages in our thread's
		// message queue. So we need to at least call doEvents() periodically
		// while we are waiting for the ready state to be achieved.
		dwStart = GetTickCount();
		BOOL bTimeout = TRUE;
		do
		{
			// Empty out messages in the message queue.
			doEvents(hwnd);

			// Make sure our window with the browser object wasn't closed down in while processing messages.
			if (!IsWindow(hwnd))
			{
				// Oops! It was. Get out of here with WORS_DESTROYED.
				rs = (READYSTATE) WORS_DESTROYED;
				return((HRESULT)rs);
			}

			// Is the current ready state at least as high as the caller needs?
			webBrowser2->get_ReadyState(&rsi);
			if (rsi >= rs)
			{
				bTimeout = FALSE;
				break;
			}

			// We may need a sleep here on Win9x/Me systems to avoid a system hang.
			Sleep(10);
			// Did we timeout yet?
		} while (!timeout || (GetTickCount() - dwStart) <= timeout);

		// We timed out before the page achieved the desired ready state.
		if(bTimeout)
			rs = (READYSTATE) WORS_TIMEOUT;
	}
	return((HRESULT)rs);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CNativeExplorer::doEvents(HWND hwnd)
{
	MSG		msg;
	while (PeekMessage(&msg, hwnd, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg); 
		DispatchMessage(&msg);
	}
}
BOOL CNativeExplorer::GetWeb(IWebBrowser2 **webBrowser2Result, BOOL bMenu, BOOL bToolBar, 
					 BOOL bAddressBar, BOOL bStatusBar, BOOL bResize, 
					 int x, int y, int cx, int cy) 
{
	IWebBrowser2 *pWebBrowser; 
	HRESULT hr; 

	// 웹브라우저 객체를 생성한다. 
	hr = ::CoCreateInstance(CLSID_InternetExplorer, NULL, CLSCTX_LOCAL_SERVER, 
		IID_IWebBrowser2, (void**)&pWebBrowser); 
	if(FAILED(hr) || pWebBrowser == NULL) return FALSE; 

	// 메뉴바를 출력할지 설정한다 
	pWebBrowser->put_MenuBar(bMenu ? VARIANT_TRUE : VARIANT_FALSE); 
	// 툴바를 출력할지 설정한다 
	pWebBrowser->put_ToolBar(bToolBar ? VARIANT_TRUE : VARIANT_FALSE); 
	// 주소창을 출력할지 설정한다 
	pWebBrowser->put_AddressBar(bAddressBar ? VARIANT_TRUE : VARIANT_FALSE); 
	// 상태바를 출력할지 설정한다 
	pWebBrowser->put_StatusBar(bStatusBar ? VARIANT_TRUE : VARIANT_FALSE); 
	// 크기 조절을 가능하게 할지 설정한다 
	pWebBrowser->put_Resizable(bResize ? VARIANT_TRUE : VARIANT_FALSE); 

	// 웹브라우저의 위치와 크기를 설정한다 
	if(x >= 0) pWebBrowser->put_Left(x); 
	if(y >= 0) pWebBrowser->put_Top(y); 
	if(cx >= 0) pWebBrowser->put_Width(cx); 
	if(cy >= 0) pWebBrowser->put_Height(cy); 

	// 웹브라우저를 화면에 보이게 한다 
	pWebBrowser->put_Visible(VARIANT_TRUE); 
	*webBrowser2Result = pWebBrowser;
	return SUCCEEDED(hr); 
} 
