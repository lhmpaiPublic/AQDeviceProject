
#include "stdafx.h"

#include <exdisp.h>		/* Defines of stuff like IWebBrowser2. This is an include file with Visual C 6 and above */
#include <mshtml.h>		/* Defines of stuff like IHTMLDocument2. This is an include file with Visual C 6 and above */
#include <mshtmhst.h>	/* Defines of stuff like IDocHostUIHandler. This is an include file with Visual C 6 and above */

#include "WebPage.h"
#include "../OutputDebug/OutputDebug.h"

CWebPage::CWebPage():
LpEmbedBrowserObject(NULL)
,LpUnEmbedBrowserObject(NULL)
,LpGetWebPtrs(NULL)
,LpDisplayHTMLStr(NULL)
,LpResizeBrowser(NULL)
,LpWaitOnReadyState(NULL)
,LpGetWebElement(NULL)
,LpCreateWebEvtHandler(NULL)
,LpSetWebReturnValue(NULL)
,m_module(NULL)
,bLoadModule(FALSE)
,hWndp(NULL)
{
}
CWebPage::~CWebPage()
{
	if( bLoadModule && m_module!=NULL)
	{
		::FreeLibrary(m_module);
		UnEmbedBrowserObject();
	}
}
//--------------------------------------------------------------
//|
//|ÃÊ±âÈ­
//|
//---------------------------------------------------------------
BOOL CWebPage::initWebCmd(HWND _hWnd, LPCTSTR dlllib)
{
	hWndp=_hWnd;
	bLoadModule=FALSE;
	if(dlllib && *dlllib)
	{
		if(m_module!=NULL)
		{
			::FreeLibrary(m_module);
		}
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
			EmbedBrowserObject();
			//DisplayHTMLStr(_T("http://www.naver.com"));
			BOOL b = DisplayHTMLPage(_T("http://www.naver.com"));
		}
	}
	return bLoadModule;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
FARPROC CWebPage::GetProcAddressFunc(LPCSTR lpProcName)
{
	if(m_module==NULL) return NULL;
	TCHAR ProcName[MAX_PATH];
	ZeroMemory(ProcName, MAX_PATH*sizeof(TCHAR));
	memcpy(ProcName, lpProcName, lstrlen(lpProcName)*sizeof(TCHAR));
	FARPROC Farproc = NULL;
	Farproc = ::GetProcAddress(m_module,ProcName);
	if(Farproc==NULL)
	{
	}
	return Farproc;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
long  CWebPage::EmbedBrowserObject()
{
	if(LpEmbedBrowserObject==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpEmbedBrowserObject = (EmbedBrowserObjectPtr*) GetProcAddressFunc(EMBEDBROWSEROBJECTNAME);
		}
	}
	if(LpEmbedBrowserObject)
		return LpEmbedBrowserObject(hWndp);
	return  0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CWebPage::UnEmbedBrowserObject()
{
	if(LpUnEmbedBrowserObject==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpUnEmbedBrowserObject = (UnEmbedBrowserObjectPtr*) GetProcAddressFunc(UNEMBEDBROWSEROBJECTNAME);
		}
	}
	if(LpUnEmbedBrowserObject)
		LpUnEmbedBrowserObject(hWndp);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
HRESULT CWebPage::GetWebPtrs(IWebBrowser2 **webBrowser2Result, IHTMLDocument2 **htmlDoc2Result)
{
	if(LpGetWebPtrs==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpGetWebPtrs = (GetWebPtrsPtr*) GetProcAddressFunc(GETWEBPTRSNAME);
		}
	}
	if(LpGetWebPtrs)
		return LpGetWebPtrs(hWndp, webBrowser2Result, htmlDoc2Result);
	return  0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#ifdef UNICODE
long CWebPage::DisplayHTMLStr(const WCHAR *string)
#else
long CWebPage::DisplayHTMLStr(const char *string)
#endif
{
	if(LpDisplayHTMLStr==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpDisplayHTMLStr = (DisplayHTMLPagePtr*) GetProcAddressFunc(DISPLAYHTMLSTRNAME);
		}
	}
	if(LpDisplayHTMLStr)
		return LpDisplayHTMLStr(hWndp, string);
	return  (-1);
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#ifdef UNICODE
long CWebPage::DisplayHTMLPage(const WCHAR *webPageName)
#else
long CWebPage::DisplayHTMLPage(const char *webPageName)
#endif
{
	if(LpDisplayHTMLPage==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpDisplayHTMLPage = (DisplayHTMLPagePtr*) GetProcAddressFunc(DISPLAYHTMLPAGENAME);
		}
	}
	if(LpDisplayHTMLPage)
		return LpDisplayHTMLPage(hWndp, webPageName);
	return  (-1);
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CWebPage::ResizeBrowser(DWORD width, DWORD height)
{
	if(LpResizeBrowser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpResizeBrowser = (ResizeBrowserPtr*) GetProcAddressFunc(RESIZEBROWSERNAME);
		}
	}
	if(LpResizeBrowser)
		LpResizeBrowser(hWndp, width, height);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
HRESULT CWebPage::WaitOnReadyState(READYSTATE rs, DWORD timeout, IWebBrowser2 *webBrowser2)
{
	if(LpWaitOnReadyState==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpWaitOnReadyState = (WaitOnReadyStatePtr*) GetProcAddressFunc(WAITONREADYSTATENAME);
		}
	}
	if(LpWaitOnReadyState)
		return LpWaitOnReadyState(hWndp, rs, timeout, webBrowser2);
	return  E_FAIL;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#ifdef UNICODE
IHTMLElement * CWebPage::GetWebElement(IHTMLDocument2 *htmlDoc2, const WCHAR *name, INT nIndex)
#else
IHTMLElement * CWebPage::GetWebElement(IHTMLDocument2 *htmlDoc2, const char *name, INT nIndex)
#endif
{
	if(LpGetWebElement==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpGetWebElement = (GetWebElementPtr*) GetProcAddressFunc(GETWEBELEMENTNAME);
		}
	}
	if(LpGetWebElement)
		return LpGetWebElement(hWndp, htmlDoc2, name, nIndex);
	return  NULL;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
IDispatch * CWebPage::CreateWebEvtHandler(IHTMLDocument2 * htmlDoc2, DWORD extraData, long id, IUnknown *obj, void *userdata)
{
	if(LpCreateWebEvtHandler==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpCreateWebEvtHandler = (CreateWebEvtHandlerPtr*) GetProcAddressFunc(CREATEWEBEVTHANDLERNAME);
		}
	}
	if(LpCreateWebEvtHandler)
		return LpCreateWebEvtHandler(hWndp, htmlDoc2, extraData, id, obj, userdata);
	return  NULL;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
HRESULT CWebPage::SetWebReturnValue(IHTMLEventObj *htmlEvent, BOOL returnVal)
{
	if(LpSetWebReturnValue==NULL && bLoadModule)
	{
		if( m_module )
		{		
			LpSetWebReturnValue = (SetWebReturnValuePtr*) GetProcAddressFunc(SETWEBRETURNVALUENAME);
		}
	}
	if(LpSetWebReturnValue)
		return LpSetWebReturnValue(htmlEvent, returnVal);
	return  E_FAIL;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CWebPage::DebugEditCall(CString str)
{
#if DEBUGVIEWER
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(), len);
	PostMessage(hWndp, WM_COMMANDDEBUGSTRING,0,(LPARAM)data);
#endif//DEBUGVIEWER
}
#pragma comment(lib,"oleacc.lib")
            
void CWebPage::MousePointValue()
{
	POINT pt;
	GetCursorPos(&pt);
	IAccessible *pacc;
	VARIANT vtChild;
	BSTR bsName = NULL;
	BSTR bsValue = NULL;
	if (SUCCEEDED(AccessibleObjectFromPoint(pt, &pacc, &vtChild))) 
	{
		BSTR temp = vtChild.bstrVal;
		//VARIANT vtChild2;

		//IDispatch *tem;
		pacc->get_accName(vtChild, &bsName);
		DebugEditCall(CString(bsName));
		pacc->get_accValue(vtChild, &bsValue);
	}
	
}
void CWebPage::TagDebug2()
{
	IHTMLDocument2* pHTMLDocument2;
	HRESULT hr;
	//LONG formlem;
	//register IHTMLElement *		elem;
	BOOL bb = GetWebPtrs(0, &pHTMLDocument2);

	if (TRUE)
	{
		IHTMLElementCollection* pColl;
		//IHTMLFormElement* pForm;
		hr = pHTMLDocument2->get_all( &pColl );
		if (hr == S_OK)
		{
			LONG celem;
			hr = pColl->get_length( &celem );
			if ( hr == S_OK )
			{
				for ( int i=0; i< celem; i++ )
				{
					VARIANT varIndex;
					varIndex.vt = VT_UINT;
					varIndex.lVal = i;
					VARIANT var2;
					VariantInit( &var2 );
					IDispatch* pDisp;
					//hr = pColl->item( varIndex, var2, &pDisp );
					hr = pColl->tags( CComVariant(_T("form")),&pDisp );
					if ( hr == S_OK )
					{
						IHTMLElementCollection* pElCol;
						hr = pDisp->QueryInterface( IID_IHTMLElementCollection, (void **)&pElCol );
						if ( hr == S_OK )
						{
							long len = 0;
							pElCol->get_length(&len);
							if (len == 0) return;

							IHTMLElement* pEl;
							//IHTMLFormElement *	htmlForm;
							for ( long i = 0; i < len; i++ )
							{
								CComVariant     varName;
								CComVariant varIndex;

								varIndex = (long) i;
								pElCol->item(varIndex, varName, &pDisp);
								if (pDisp == NULL) return;
								if ( FAILED(pDisp->QueryInterface(&pEl)) || (pEl == NULL) )
									break;
								CComVariant     getVar;
								pEl->getAttribute(L"type",0, &getVar);
								CComVariant     getvalue;
								pEl->getAttribute(L"value",0, &getvalue);
								BSTR blm;
								pEl->get_className(&blm);
								BSTR bstrid;
								pEl->get_id(&bstrid);
								BSTR bs;
								pEl->get_innerText(&bs);

							}


// 							BSTR bstr,bValue;
// 							hr = pElCol->toString(&bstr);
// 							CString strTag = bstr;
// 							strTag = "test";
// 							bValue = strTag. AllocSysString ();
// 							IHTMLInputTextElement *pInputTextElem;
// 							hr = pElCol->QueryInterface( IID_IHTMLInputTextElement, (void **)&pInputTextElem );
// 							if ( hr == S_OK )
// 							{
// 								//pInputTextElem->get_value(&bstr);
// 								pInputTextElem->put_value(bValue);
// 							}

// 										IHTMLFormElement* pFormElem;
// 										hr = pElem->QueryInterface( IID_IHTMLFormElement, (void **)&pFormElem );
// 										if ( hr == S_OK )
// 										{
// 
// 											pFormElem->get_length(&formlem);
// 											for (int formelement = formlem-1; formelement >= 0; formelement--)
// 											{
// 												LPDISPATCH pFormItem;
// 												hr = pFormElem->item(CComVariant(0), CComVariant(formelement), &pFormItem);
// 												if ( hr == S_OK )
// 												{
// 													IHTMLInputElement *pInputElem;
// 													hr = pFormItem->QueryInterface( IID_IHTMLInputElement, (void **)&pInputElem );
// 													if ( hr == S_OK )
// 													{
// 														BSTR tname;
// 														pInputElem->get_name(&tname);
// 													}
// 												}
// 											}
// 										}
// 							IHTMLInputElement* pImgElem;
// 							hr = pElCol->QueryInterface( IID_IHTMLInputElement, (void **)&pImgElem );
// 							if ( hr == S_OK )
// 							{
// 								pImgElem->put_value(L"11111111");
// 								pImgElem->Release();
// 							}
// 							else
// 							{
// 								IHTMLAnchorElement* pAnchElem;
// 								hr = pElCol->QueryInterface( IID_IHTMLAnchorElement, (void **)&pAnchElem );
// 								if ( hr == S_OK )
// 								{
// 									pAnchElem->get_href(&bstr);
// 									strTag += " - ";
// 									strTag += bstr;
// 									pAnchElem->Release();
// 								}
// 							}
							//strTag
							//m_listTags.AddString( strTag );

							pElCol->Release();
						}
						pDisp->Release();
					}
				}
			}
			pColl->Release();
		}
		pHTMLDocument2->Release();
	}
}
void CWebPage::TagDebug()
{
	IHTMLDocument2* pHTMLDocument2;
	HRESULT hr;
	//LONG formlem;
	//register IHTMLElement *		elem;
	BOOL bb = GetWebPtrs(0, &pHTMLDocument2);


	if (TRUE)
	{
		IHTMLElementCollection* pColl;
		//IHTMLFormElement* pForm;
		hr = pHTMLDocument2->get_all( &pColl );
		if (hr == S_OK)
		{
			LONG celem;
			hr = pColl->get_length( &celem );
			if ( hr == S_OK )
			{
				for ( int i=0; i< celem; i++ )
				{
					VARIANT varIndex;
					varIndex.vt = VT_UINT;
					varIndex.lVal = i;
					VARIANT var2;
					VariantInit( &var2 );
					IDispatch* pDisp;
					//hr = pColl->item( varIndex, var2, &pDisp );
					hr = pColl->tags( CComVariant(_T("form")),&pDisp );
					if ( hr == S_OK )
					{
						IHTMLElementCollection* pElCol;
						hr = pDisp->QueryInterface( IID_IHTMLElementCollection, (void **)&pElCol );
						if ( hr == S_OK )
						{
							long len = 0;
							pElCol->get_length(&len);
							if (len == 0) return;

							//IHTMLElement* pEl;
							IHTMLFormElement *	htmlForm;
							for ( long i = 0; i < len; i++ )
							{
								CComVariant     varName;
								CComVariant varIndex;

								varIndex = (long) i;
								pElCol->item(varIndex, varName, &pDisp);
								if (pDisp == NULL) return;
								if ( FAILED(pDisp->QueryInterface(&htmlForm)) || (htmlForm == NULL) )
									break;
								VARIANT		varDisp;
								IHTMLWindow2 *	htmlWindow2;
								pHTMLDocument2->QueryInterface(IID_IHTMLWindow2, (void**) &htmlWindow2);
								//htmlWindow2->attachEvent(L"",NULL, NULL);
								VariantInit(&varDisp);
								varDisp.vt = VT_DISPATCH;
								varDisp.pdispVal=NULL;
								htmlForm->put_onsubmit(varDisp);
								pDisp->Release();
							}

							pElCol->Release();
						}
						pDisp->Release();
					}
				}
			}
			pColl->Release();
		}
		pHTMLDocument2->Release();
	}
}
// 			register IHTMLElement *		elem;
// 			IHTMLDocument2 *			htmlDoc2;
// 			IHTMLWindow2 *				htmlWin2;
// 			VARIANT						varDisp;
// 			VariantInit(&varDisp);
// 			varDisp.vt = VT_DISPATCH;
// 
// 			BOOL bb = testpage.GetWebPtrs(0, &htmlDoc2);
// 			// Get the IHTMLElement object for the FONT tag (whose id is "testfont")
// 			if ((elem = testpage.GetWebElement(htmlDoc2, _T("sform"), 0)) &&
// 
// 				// Create one of our _IDispatchEx objects associated with this FONT tag. Messages
// 				// about events we "capture" will be sent to our window (by _IDispatchEx's Invoke()).
// 				// Note that we'll store our IHTMLElement object into our _IDispatchEx's "object"
// 				// field. We arbitrarily assign an ID of 1 to this FONT tag's events. We'll use this ID
// 				// in our WM_NOTIFY handling to refer to events from this FONT tag. So, we pass that as
// 				// the ID argument
// 				(varDisp.pdispVal = testpage.CreateWebEvtHandler(htmlDoc2, 0, 1, (IUnknown *)elem, 0)))
// 			{
// 				// "Capture" the "mouseover" event. When the user moves the mouse over
// 				// this FONT tag, our _IDispatchEx's Invoke() will be called, and it will
// 				// in turn send a WM_NOTIFY to our window
// 				elem->put_onmouseover(varDisp);
// 
// 				// "Capture" the "mouseout" event
// 				elem->put_onmouseout(varDisp);
// 
// 				// NOTE: We must not VariantClear(&varDisp) or that will deallocate our _IDispatchEx, and
// 				// we don't want to do that now! Also, we don't Release "elem" because we told 
// 				// CreateWebEvtHandler to store that in the returned _IDispatchEx. We'll need it later
// 				// when we receive a WM_NOTIFY message with this _IDispatchEx.
// 			}