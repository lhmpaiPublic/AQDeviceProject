//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "../resource.h"
#include "HtmlViewDlg.h"
#include "../HttpClient/HttpApi.h"
#include "../xml/MSXmlParser.h"
#include "../MainDlg.h"
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CHtmlViewDlg::CHtmlViewDlg():
imageloadinfo("")
,imageload("")
,ActiveURL(_T(""))
,baseURL(_T(""))
,CompleteFunc(_T(""))
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CHtmlViewDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(CMainDlg::pMainDlg)
		CMainDlg::pMainDlg->TransferMessage(_T("html View Dlg"));
	ModifyStyle(0, WS_CLIPCHILDREN|WS_CHILDWINDOW);

	vecFileStreamString htmlviewInfo;
	//정보파일 파싱
	//출력
	if(CMainDlg::pMainDlg)
		CMainDlg::pMainDlg->TransferMessage(imageloadinfo);
	if(GAFileStream::CreateLineReadFile(imageloadinfo, htmlviewInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) htmlviewInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(htmlviewInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("width"))==0)
			{
				UINT locationX;
				UINT locationY;
				UINT cX;
				UINT cY;
				UINT nFlags;
				CTypeChangHelp::stringtoUINT(Token[1], locationX);
				CTypeChangHelp::stringtoUINT(Token[2], locationY);
				CTypeChangHelp::stringtoUINT(Token[3], cX);
				CTypeChangHelp::stringtoUINT(Token[4], cY);
				CTypeChangHelp::stringtoUINT(Token[5], nFlags);

				CRect pRect;
				GetParent().GetClientRect(&pRect);
				if(locationX==0 && locationY==0 && cX==0 && cY==0)
				{
					locationX=pRect.left; locationY=pRect.top;
					cX=pRect.right; cY=pRect.bottom;
				}
				if(nFlags == SW_SHOW)
				{
					SetWindowPos(NULL,locationX,locationY,cX, cY,SWP_SHOWWINDOW);
				}
				else
				{
					SetWindowPos(NULL,0,0,0, 0,SWP_HIDEWINDOW);
				}
				CString htmlsize;
				htmlsize.Format(_T("%s : %d, %d, %d, %d"), _T("htmlsize"),locationX,locationY,cX, cY);
				//출력
				if(CMainDlg::pMainDlg)
					CMainDlg::pMainDlg->TransferMessage(htmlsize);
			}
			else if(Token[0].Compare(_T("htmlfile"))==0)
			{
				if(CMainDlg::pMainDlg)
					CMainDlg::pMainDlg->TransferMessage(_T("Web Create Call"));
				if(CMainDlg::pMainDlg)
					CMainDlg::pMainDlg->TransferMessage(Token[1]);
				baseURL = Token[1];
				CallWebPage(Token[1].GetBuffer(0));
			}
			else if(Token[0].Compare(_T("urllink"))==0)
			{
				if(CMainDlg::pMainDlg)
					CMainDlg::pMainDlg->TransferMessage(_T("Web Create Call"));
				if(CMainDlg::pMainDlg)
					CMainDlg::pMainDlg->TransferMessage(Token[1]);
				baseURL = Token[1];
				CallWebPage(Token[1].GetBuffer(0));
			}
			else if(Token[0].Compare(_T("mainlink"))==0)
			{
				if(CMainDlg::pMainDlg)
					CMainDlg::pMainDlg->TransferMessage(_T("Web Create Call"));
				if(CMainDlg::pMainDlg)
					CMainDlg::pMainDlg->TransferMessage(Token[1]);
				baseURL = Token[1];
				CallWebPage(Token[1].GetBuffer(0));
			}
			else if(Token[0].Compare(_T("linkup"))==0)
			{
				UrlList[Token[1]]=Token[1]+_T("\\")+Token[2];
			}
			else if(Token[0].Compare(_T("backgrand"))==0)
			{
				strBackgrand=Token[1];
			}
			else if(Token[0].Compare(_T("pageeventnum"))==0)
			{
				UINT EventNum;
				CTypeChangHelp::stringtoUINT(Token[2], EventNum);
				PageEvent[Token[1]]=EventNum;
			}
		}
	}
	else
	{
		GetParent().PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
		return FALSE;
	}
	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CHtmlViewDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	if(PageEvent.IsEmpty()==FALSE)
	{
		//리스트에서 모두 삭제
		PageEvent.RemoveAll();
	}
	if(UrlList.IsEmpty()==FALSE)
	{
		//리스트에서 모두 삭제
		UrlList.RemoveAll();
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CHtmlViewDlg::OnEraseBkgnd(CDCHandle dc)
{
	if(strBackgrand.GetLength())
	{
		CGdiPlusBitmapResource pBitmap;
		pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
		CBitmap backimage = pBitmap.GetWinBitmap();
		if(backimage)
		{
			// create memory DC
			dc.SetBkColor(RGB(255,0,0));
			CDC * pMemDC = new CDC;
			pMemDC -> CreateCompatibleDC(dc.m_hDC);
			CBitmapHandle pOldBitmap;

			SIZE bmSize;
			backimage.GetSize(bmSize);
			pOldBitmap = pMemDC -> SelectBitmap(backimage);
			dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
			pMemDC -> SelectBitmap(pOldBitmap);
			delete pMemDC;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CHtmlViewDlg::OnBnClickedOk(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	return 0;
}

void CHtmlViewDlg::OnBeforeNavigate(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg)
		CMainDlg::pMainDlg->TransferMessage(_T("OnBeforeNavigate"));
}
void CHtmlViewDlg::OnNavigateComplete(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg)
		CMainDlg::pMainDlg->TransferMessage(_T("OnNavigateComplete"));
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CHtmlViewDlg::OnDocumentComplete(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnDocumentComplete"));
	HRESULT hr = S_OK;
// 	CComPtr<IHTMLDocument2> sphtmlDoc;
// 	hr = GetDHtmlDocument(&sphtmlDoc);
// 	if (sphtmlDoc == NULL)
// 		return;
// 	CComBSTR htmlbstr;
// 	sphtmlDoc->get_URL(&htmlbstr);
 	CString htmlstr(szUrl);
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(htmlstr);
	int point = htmlstr.ReverseFind(_T('\\'))+1;
	if(point)
	{
		//화면에 출력되는 html 문서 이름
		ActiveURL = htmlstr.Right(htmlstr.GetLength() - point);
		int pointq = ActiveURL.ReverseFind(_T('?'));
		if(pointq)
		{
			ActiveURL = ActiveURL.Left(pointq);
		}
		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(ActiveURL);
	}
	else
	{
		point = htmlstr.ReverseFind(_T('/'))+1;
		if(point)
		{
			//화면에 출력되는 html 문서 이름
			ActiveURL = htmlstr.Right(htmlstr.GetLength() - point);
			int pointq = ActiveURL.ReverseFind(_T('?'));
			if(pointq)
			{
				ActiveURL = ActiveURL.Left(pointq);
			}
			if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(ActiveURL);
		}
	}

// 	CComPtr<IHTMLDocument2> sphtmlDoc;
// 	hr = GetDHtmlDocument(&sphtmlDoc);
// 	if (sphtmlDoc == NULL)
//  		return;
// 	CComPtr<IHTMLElementCollection> spElemAll;
// 	hr = sphtmlDoc->get_all(&spElemAll);
// 	if (spElemAll==NULL)
// 		return;

	USES_CONVERSION;
	CComPtr<IHTMLDocument2> spDoc;
	GetDHtmlDocument(&spDoc);
	if (spDoc)
	{
		CComBSTR strTitle;
		spDoc->get_title(&strTitle);
		if (strTitle.Length()>0)
			if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(W2CT(strTitle));
	}

// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(_T("OnDocumentComplete"));
// 
// 	HRESULT hr = S_OK;
// 	CComPtr<IHTMLDocument2> sphtmlDoc;
// 	hr = GetDHtmlDocument(&sphtmlDoc);
// 	if (sphtmlDoc == NULL)
// 		return;
// 
// 	CComPtr<IHTMLElementCollection> spElemAll;
// 	hr = sphtmlDoc->get_all(&spElemAll);
// 	if (spElemAll==NULL)
// 		return;
// 
// 	long len = 0;
// 	hr = spElemAll->get_length(&len);
// 	for (long i=0; i<len; i++)
// 	{
// 		CComPtr<IDispatch> spdisp;
// 		hr = spElemAll->item(CComVariant(i), CComVariant(i), &spdisp);
// 		if (spdisp==NULL)
// 			continue;
// 
// 		CComQIPtr<IHTMLElement> spElem = spdisp;
// 		if (spElem==NULL)
// 			continue;
// 		CComBSTR htmlbstr;
// 		spElem->get_outerHTML(&htmlbstr);
// 		CString htmlstr(htmlbstr);
// 		if(CMainDlg::pMainDlg)
// 			CMainDlg::pMainDlg->TransferMessage(htmlstr);
// 	}

// 	// your code is here.
// 	CComPtr<IHTMLElementCollection> spElemAll;
// 	GetElementsByTag(_T("html"), &spElemAll);
// 	if (spElemAll==NULL)
// 		return;
// 	long len = 0;
// 	hr = spElemAll->get_length(&len);
// 	for (long i=0; i<len; i++)
// 	{
// 		CComPtr<IDispatch> spdisp;
// 		hr = spElemAll->item(CComVariant(i), CComVariant(i), &spdisp);
// 		if (spdisp==NULL)
// 			continue;
// 
// 		CComQIPtr<IHTMLElement> spElem = spdisp;
// 		if (spElem==NULL)
// 			continue;
// 
// 		CComBSTR className;
// 		hr = spElem->get_tagName(&className);
// 		CString szTemp1; 
// 		szTemp1 = className; 
// 
// 		//출력
// 		CString str = _T("TagName:");
// 		if(CMainDlg::pMainDlg)	CMainDlg::pMainDlg->TransferMessage(str+szTemp1);
// 
// 		CComBSTR idName;
// 		hr = spElem->get_id(&idName);
// 		CString szTempid; 
// 		szTempid = idName; 
// 		//출력
// 		str = _T("idName:");
// 		if(CMainDlg::pMainDlg)	CMainDlg::pMainDlg->TransferMessage(str+szTempid);
// 		if(szTempid.Compare(_T("T01"))==0)
// 		{
// 			//Nfc Card Mode
// 			VARIANT varRet;
// 			VariantInit(&varRet);
// 			hr = spElem->getAttribute(L"tagid", 0, &varRet); 
// 
// 			if (hr==S_OK)
// 			{
// 				CString strv;
// 				strv = VariantToString(&varRet);
// 				//출력
// 				str = _T("TagData Attrubute:");
// 				if(CMainDlg::pMainDlg)	CMainDlg::pMainDlg->TransferMessage(str+strv);
// 				GetParent().SendMessage(WM_HTMLTAGWRITEMESSAGE, 1,(LPARAM) strv.GetBuffer(0));
// 			}
// 		}
// 	}
	if(CompleteFunc.Compare(_T("")))
	{
		CallJSripte(CompleteFunc, _T("")); CompleteFunc=_T("");
	}
}
CString CHtmlViewDlg::VariantToString(VARIANT * va)
{
	CString s;
	switch(va->vt)
	{ /* vt */
	case VT_BSTR:
		return CString(va->bstrVal);
	case VT_BSTR | VT_BYREF:
		return CString(*(va->pbstrVal));
	case VT_I4:
		s.Format(_T("%d"), va->lVal);
		return s;
	case VT_I4 | VT_BYREF:
		s.Format(_T("%d"), *(va->plVal));
	case VT_R8:
		s.Format(_T("%f"), va->dblVal);
		return s;
	default:
		return CString("");
	} /* vt */
}
int CHtmlViewDlg::VariantToInt(VARIANT * va)
{
	CString s;
	switch(va->vt)
	{ /* vt */
	case VT_I4:
		return va->lVal;
	case VT_I4 | VT_BYREF:
		return *(va->plVal);
	default:
		return 0xFFFFFFFF;
	} /* vt */
}

HRESULT CHtmlViewDlg::OnClick(IHTMLElement* p)
{
	//출력
//	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnClick"));

// 	CComBSTR htmlbstr;
// 	p->get_outerHTML(&htmlbstr);
// 	CString htmlstr(htmlbstr);
// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(htmlstr);

// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(_T("OnClick"));
// 	BSTR bStr1; 
// 	p->get_id(&bStr1); 
// 	CString szTemp1; 
// 	szTemp1 = bStr1; 
// 
// 	//출력
// 	CString str = _T("TagId:");
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(str+szTemp1);
// 
// 	BSTR bStr; 
// 	p->get_innerText(&bStr); 
// 	CString szTemp; 
// 	szTemp = bStr; 
// 	//출력
// 	str = _T("inner Test:");
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(str+szTemp);
// 
// 	VARIANT varNfcType;
// 	VariantInit(&varNfcType);
// 	HRESULT hr = p->getAttribute(L"NFCType", 0, &varNfcType); 
// 	if (hr==S_OK)
// 	{
// 		CString strNfcType = VariantToString(&varNfcType);
// 
// 		if(strNfcType.Compare(_T("Reader"))==0)
// 		{
// 			//Nfc Reader Mode
// 			if(CMainDlg::pMainDlg)
// 				CMainDlg::pMainDlg->ReaderModeAtypeMode();
// 		}
// 		else if(strNfcType.Compare(_T("P2PServer"))==0)
// 		{
// 			//Nfc P2P Server Mode
// 			if(CMainDlg::pMainDlg)
// 				CMainDlg::pMainDlg->P2PServerMode();
// 		}
// 		else if(strNfcType.Compare(_T("Card"))==0)
// 		{
// 			//Nfc Card Mode
// 			VARIANT varRet;
// 			VariantInit(&varRet);
// 			hr = p->getAttribute(L"TagData", 0, &varRet); 
// 
// 			if (hr==S_OK)
// 			{
// 				CString strv;
// 				strv = VariantToString(&varRet);
// 				//출력
// 				str = _T("TagData Attrubute:");
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->TransferMessage(str+strv);
// 				//Tag Write
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->CardModeTagWrite(strv);
// 			}
// 		}
// 		else if(strNfcType.Compare(_T("P2PClient"))==0)
// 		{
// 			//Nfc P2P Client Mode
// 			VARIANT varRet;
// 			VariantInit(&varRet);
// 			hr = p->getAttribute(L"TagData", 0, &varRet); 
// 
// 			if (hr==S_OK)
// 			{
// 				CString strv;
// 				strv = VariantToString(&varRet);
// 				//출력
// 				str = _T("TagData Attrubute:");
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->TransferMessage(str+strv);
// 				//Tag Write
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->P2PClientModeTagWrite(strv);
// 			}
// 		}
// 	}
// 	BSTR bStr3; 
// 	p->get_className(&bStr3); 
// 	CString szTemp3; 
// 	szTemp3 = bStr3; 
// 
// 	//출력
// 	str = _T("className:");
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(str+szTemp3);
// 
// 	VARIANT varRet2;
// 	VariantInit(&varRet2);
// 	varRet2 = GetControlProperty(_T("Object1"), _T("movie"));
// 	CString strv2;
// 	strv2 = VariantToString(&varRet2);
// 
// 	//출력
// 	str = _T("obj move:");
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(str+strv2);
// 
// 	if(szTemp1.Compare(_T("ButtonOK"))==0)
// 	{
// 		SetElementText(_T("Text_OK"), L"확인");
// 		SetElementText(_T("Text_Number"), L"번호:1111");
// 		SetElementText(_T("Text_Money"), L"금액 : 1000 원");
// 		SetElementText(_T("Text_Date"), L"날짜 : 2013.01.17");
// 	}
// 	else if(szTemp1.Compare(_T("ButtonCancel"))==0)
// 	{
// 		SetElementText(_T("Text_OK"), L"취소");
// 		SetElementText(_T("Text_Number"), L"번호:0000");
// 		SetElementText(_T("Text_Money"), L"금액 : 0 원");
// 		SetElementText(_T("Text_Date"), L"날짜 : ");
// 	}
// 	if(szTemp.Compare(_T("JScriptfuncCall"))==0)
// 	{
// 		str = _T("JScriptfuncCall");
// 		if(CMainDlg::pMainDlg)
// 			CMainDlg::pMainDlg->TransferMessage(str);
// 		vector<CString> scriptValue;
// 		scriptValue.clear();
// 		CComVariant vaResult;
// 		scriptValue.push_back(_T("C++Call"));
// 		CallJScript(_T("funccalltest"), scriptValue, &vaResult);
// 		//출력
// 		str = _T("JScript return:");
// 		if(CMainDlg::pMainDlg)
// 			CMainDlg::pMainDlg->TransferMessage(str+VariantToString(&vaResult));
// 	}
	return S_OK;
}
HRESULT CHtmlViewDlg::OnMouseTagMove(IHTMLElement *pElement)
{
	// your code is here.
	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(_T("OnMouseTagMove"));
// 	CComBSTR htmlbstr;
// 	pElement->get_outerHTML(&htmlbstr);
// 	CString htmlstr(htmlbstr);
// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(htmlstr);
	return S_OK;
}
HRESULT CHtmlViewDlg::OnMouseTagClick(IHTMLElement *pElement)
{
	// your code is here.
	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(_T("OnMouseTagClick"));
// 	CComBSTR htmlbstr;
// 	pElement->get_outerHTML(&htmlbstr);
// 	CString htmlstr(htmlbstr);
// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(htmlstr);
// 
// 	BSTR bStr1; 
// 	pElement->get_id(&bStr1); 
// 	CString szTemp1; 
// 	szTemp1 = bStr1; 
// 
// 	//출력
// 	CString str = _T("TagId:");
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(str+szTemp1);
// 
// 	VARIANT varNfcType;
// 	VariantInit(&varNfcType);
// 	HRESULT hr = pElement->getAttribute(L"NFCType", 0, &varNfcType); 
// 	if (hr==S_OK)
// 	{
// 		CString strNfcType = VariantToString(&varNfcType);
// 
// 		if(strNfcType.Compare(_T("Reader"))==0)
// 		{
// 			//Nfc Reader Mode
// 			if(CMainDlg::pMainDlg)
// 				CMainDlg::pMainDlg->ReaderModeAtypeMode();
// 		}
// 		else if(strNfcType.Compare(_T("P2PServer"))==0)
// 		{
// 			//Nfc P2P Server Mode
// 			if(CMainDlg::pMainDlg)
// 				CMainDlg::pMainDlg->P2PServerMode();
// 		}
// 		else if(strNfcType.Compare(_T("Card"))==0)
// 		{
// 			//Nfc Card Mode
// 			VARIANT varRet;
// 			VariantInit(&varRet);
// 			hr = pElement->getAttribute(L"TagData", 0, &varRet); 
// 
// 			if (hr==S_OK)
// 			{
// 				CString strv;
// 				strv = VariantToString(&varRet);
// 				//출력
// 				str = _T("TagData Attrubute:");
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->TransferMessage(str+strv);
// 				//Tag Write
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->CardModeTagWrite(strv);
// 			}
// 		}
// 		else if(strNfcType.Compare(_T("P2PClient"))==0)
// 		{
// 			//Nfc P2P Client Mode
// 			VARIANT varRet;
// 			VariantInit(&varRet);
// 			hr = pElement->getAttribute(L"TagData", 0, &varRet); 
// 
// 			if (hr==S_OK)
// 			{
// 				CString strv;
// 				strv = VariantToString(&varRet);
// 				//출력
// 				str = _T("TagData Attrubute:");
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->TransferMessage(str+strv);
// 				//Tag Write
// 				if(CMainDlg::pMainDlg)
// 					CMainDlg::pMainDlg->P2PClientModeTagWrite(strv);
// 			}
// 		}
// 	}
	return S_OK;
}
HRESULT CHtmlViewDlg::OnMouseClassMove(IHTMLElement *pElement)
{
	// your code is here.
	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(_T("OnMouseClassMove"));
// 	CComBSTR htmlbstr;
// 	pElement->get_outerHTML(&htmlbstr);
// 	CString htmlstr(htmlbstr);
// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(htmlstr);
	return S_OK;
}
HRESULT CHtmlViewDlg::OnMouseElementMove(IHTMLElement *pElement)
{
	// your code is here.
	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(_T("OnMouseElementMove"));
// 	CComBSTR htmlbstr;
// 	pElement->get_outerHTML(&htmlbstr);
// 	CString htmlstr(htmlbstr);
// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(htmlstr);
	return S_OK;
}
HRESULT CHtmlViewDlg::OnMouseMove(IHTMLElement *pElement)
{
	// your code is here.
	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(_T("OnMouseMove"));
// 	CComBSTR htmlbstr;
// 	pElement->get_outerHTML(&htmlbstr);
// 	CString htmlstr(htmlbstr);
// 	//출력
// 	if(CMainDlg::pMainDlg)
// 		CMainDlg::pMainDlg->TransferMessage(htmlstr);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|쿠폰 이벤트
//|
//---------------------------------------------------------------
void CHtmlViewDlg::OnSelectCoupon(VARIANT* para1, VARIANT* para2, VARIANT* para3)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnSelectCoupon"));
	if (para1!=NULL)
	{
		CString strv;
		strv = VariantToString(para1);
		//출력
		CString str = _T("JavaScriptCallData:");
		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
		GetParent().SendMessage(WM_HTMLTAGWRITEMESSAGE, PageEvent[ActiveURL],(LPARAM) strv.GetBuffer(0));
	}
	// 	if (para2!=NULL)
	// 	{
	// 		CString strv;
	// 		strv = VariantToString(para2);
	// 		//출력
	// 		CString str = _T("JavaScriptCallData:");
	// 		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
	// 	}
	// 	if (para3!=NULL)
	// 	{
	// 		CString strv;
	// 		strv = VariantToString(para3);
	// 		//출력
	// 		CString str = _T("JavaScriptCallData:");
	// 		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
	// 	}
}
//--------------------------------------------------------------
//|
//|영상 이벤트
//|
//---------------------------------------------------------------
void CHtmlViewDlg::OnMoviChange(VARIANT* para1, VARIANT* para2, VARIANT* para3)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnMoviChange"));
	if (para1!=NULL)
	{
		CString strv;
		strv = VariantToString(para1);
		//출력
		CString str = _T("JavaScriptCallData:");
		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
		GetParent().SendMessage(WM_HTMLTAGWRITEMESSAGE, PageEvent[ActiveURL], (LPARAM) strv.GetBuffer(0));
	}
	// 	if (para2!=NULL)
	// 	{
	// 		CString strv;
	// 		strv = VariantToString(para2);
	// 		//출력
	// 		CString str = _T("JavaScriptCallData:");
	// 		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
	// 	}
	// 	if (para3!=NULL)
	// 	{
	// 		CString strv;
	// 		strv = VariantToString(para3);
	// 		//출력
	// 		CString str = _T("JavaScriptCallData:");
	// 		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
	// 	}
}
//--------------------------------------------------------------
//|
//|멀티쿠폰 이벤트
//|
//---------------------------------------------------------------
void CHtmlViewDlg::OnMultiCoupon(VARIANT* para1, VARIANT* para2, VARIANT* para3)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnMultiCoupon"));
	if (para1!=NULL)
	{
		CString strv;
		strv = VariantToString(para1);
		//출력
		CString str = _T("JavaScriptCallData:");
		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
		GetParent().SendMessage(WM_HTMLTAGWRITEMESSAGE, PageEvent[ActiveURL], (LPARAM) strv.GetBuffer(0));
	}
	// 	if (para2!=NULL)
	// 	{
	// 		CString strv;
	// 		strv = VariantToString(para2);
	// 		//출력
	// 		CString str = _T("JavaScriptCallData:");
	// 		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
	// 	}
	// 	if (para3!=NULL)
	// 	{
	// 		CString strv;
	// 		strv = VariantToString(para3);
	// 		//출력
	// 		CString str = _T("JavaScriptCallData:");
	// 		if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
	// 	}
}
//--------------------------------------------------------------
//|
//|traffic inquiry
//|
//---------------------------------------------------------------
void CHtmlViewDlg::OnTagReplace(VARIANT* para1, VARIANT* para2, VARIANT* para3)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnTagReplace"));
	GetParent().PostMessage(WM_HTMLTAGRESETMESSAGE, 4,(LPARAM)NULL);
}
//--------------------------------------------------------------
//|
//|쿠폰, 영상 멀티쿠폰 등.... 공용(PagEvet 정의 되어 있어야 함)
//|
//---------------------------------------------------------------
void CHtmlViewDlg::OnSetMultiTid(VARIANT* para1, VARIANT* para2, VARIANT* para3)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnSetMultiTid"));
	if(PageEvent.Lookup(ActiveURL))
	{
		if (para1!=NULL)
		{
			CString strv;
			strv = VariantToString(para1);
			//출력
			CString str = _T("JavaScriptCallData:");
			if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(str+strv);
			GetParent().SendMessage(WM_HTMLTAGWRITEMESSAGE, PageEvent[ActiveURL],(LPARAM) strv.GetBuffer(0));
		}
	}
}
//--------------------------------------------------------------
//|
//|Tag 시간초과 또는 Tagging으로 인한 화면 전환 시 받음
//|
//---------------------------------------------------------------
void CHtmlViewDlg::OnTrafficInquiry(VARIANT* para1, VARIANT* para2, VARIANT* para3)
{
	// your code is here.
	//출력
	if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(_T("OnTrafficInquiry"));
	if (para1!=NULL)
	{
		CString strv;
		UINT ev = VariantToInt(para1);
		if(ev!=0xFFFFFFFF)
		{
			strv.Format(_T("JavaScriptCallData:%d"), ev);
			if(CMainDlg::pMainDlg) CMainDlg::pMainDlg->TransferMessage(strv);
			GetParent().SendMessage(WM_HTMLTRAFFICCARDMESSAGE, ev, (LPARAM)NULL);
		}
	}
}
//--------------------------------------------------------------
//|
//|//Dlg 생성초기화 함수 uid는 string dlg 생성정보
//|
//---------------------------------------------------------------
void CHtmlViewDlg::initDlg(UINT infouid, HWND _hWnd)
{

}
//--------------------------------------------------------------
//|
//|//Dlg 생성 초기화(이미지파일 직접로딩)
//|
//---------------------------------------------------------------
void CHtmlViewDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	TCHAR ModuleName[MAX_PATH]={0,};
	_tcscpy_s(ModuleName, MAX_PATH*sizeof(TCHAR), ExternModuleName);

	TCHAR* UIpoint = _tcsrchr(&ModuleName[0], '\\');
	(UIpoint+1)[0]=NULL;
	CString FileRoot = ModuleName;
	//출력
	if(CMainDlg::pMainDlg)
		CMainDlg::pMainDlg->TransferMessage(FileRoot);
	imageloadinfo=FileRoot+infoui+_T(".txt");
	imageload=FileRoot+infoui+_T("\\");
}
//--------------------------------------------------------------
//|
//|//Dlg Show
//|
//---------------------------------------------------------------
void CHtmlViewDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//--------------------------------------------------------------
//|
//|//이미지 선택
//|
//---------------------------------------------------------------
void CHtmlViewDlg::ImageChange(int _ImageNum)
{

}
//--------------------------------------------------------------
//|
//|//배경 애니메이션
//|
//---------------------------------------------------------------
void CHtmlViewDlg::DrawAnimation()
{

}
//--------------------------------------------------------------
//|
//|//생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CHtmlViewDlg::GetShowTime()
{
	return 0;
}
//--------------------------------------------------------------
//|
//|//파괴
//|
//---------------------------------------------------------------
void CHtmlViewDlg::DestoryDlg()
{
	DestroyWindow();
}
//--------------------------------------------------------------
//|
//|//모달 close
//|
//---------------------------------------------------------------
void CHtmlViewDlg::ModalClose()
{

}
//--------------------------------------------------------------
//|
//|//활성화 상태
//|
//---------------------------------------------------------------
BOOL CHtmlViewDlg::isActive()
{
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//dlg 메시지
//|
//---------------------------------------------------------------
BOOL CHtmlViewDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
//call web page
void CHtmlViewDlg::CallWebPage(LPCTSTR urlpage)
{
	if(urlpage!=NULL)
	{
		if(UrlList.Lookup(urlpage))
		{
			m_strCurrentUrl=imageload+UrlList[urlpage];
		}
		else
		{
			CString urlh = _T("http://");
			CString url = urlpage;
			if(urlh.Compare(url.Left(urlh.GetLength()))==0)
			{
				m_strCurrentUrl = urlpage;
			}
			else
			{
				m_strCurrentUrl=imageload+urlpage;
			}
		}
		USES_CONVERSION;
		Navigate(OLE2CT(m_strCurrentUrl));
	}
}
//call web page
void CHtmlViewDlg::baseCallWebPage()
{
	if(baseURL.GetLength())
	{
		CString urlh = _T("http://");
		if(urlh.Compare(baseURL.Left(urlh.GetLength()))==0)
		{
			m_strCurrentUrl = baseURL;
		}
		else
		{
			m_strCurrentUrl=imageload+baseURL;
		}
		USES_CONVERSION;
		Navigate(OLE2CT(m_strCurrentUrl));
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CHtmlViewDlg::SetHtmlWindowPos(UINT nFlags)
{
	CRect pRect;
	GetParent().GetClientRect(&pRect);
	if(nFlags == SW_SHOW)
	{
		SetWindowPos(NULL,pRect.left,pRect.top,pRect.right,pRect.bottom,SWP_SHOWWINDOW);
	}
	else
	{
		SetWindowPos(NULL,0,0,0,0,SWP_HIDEWINDOW);
	}
}
//--------------------------------------------------------------
//|
//|//이미지 선택
//|
//---------------------------------------------------------------
void CHtmlViewDlg::CallJSripte(CString callfunc, CString firstvalue)
{
	if(callfunc.GetLength() && callfunc.Compare(_T("00")))
	{
		vector<CString> scriptValue;
		scriptValue.clear();
		if(firstvalue.Compare(_T("")))
		{
			scriptValue.push_back(firstvalue);
		}
		CallJScript(callfunc, scriptValue);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CString CHtmlViewDlg::HtmlActivePageName()
{
	return ActiveURL;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
UINT CHtmlViewDlg::HtmlActivePageid()
{
	if(PageEvent.Lookup(ActiveURL))
	{
		return PageEvent[ActiveURL];
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CHtmlViewDlg::CompletCall(CString _funName)
{
	CompleteFunc = _funName;
}