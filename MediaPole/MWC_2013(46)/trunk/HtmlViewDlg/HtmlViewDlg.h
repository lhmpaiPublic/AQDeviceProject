#pragma once

class CHtmlViewDlg : public CDHtmlDialogImpl<CHtmlViewDlg>,public IDlgInterface
{
	CString imageloadinfo;
	//Backgrand image
	CString strBackgrand;

	CString imageload;
public:
	enum { IDD = IDD_HTMLVIEWDLG };

	BEGIN_DHTML_EVENT_MAP(CHtmlViewDlg)
		//DHTML_EVENT_ONCLICK(_T("ButtonOK"), OnClick)
		DHTML_EVENT_ONCLICK(_T("ButtonCancel"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("BUTTON"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("input"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("TD"), OnClick)
		//DHTML_EVENT_ONMOUSEMOVE(_T("elementid2"), OnMouseMove)
		//DHTML_EVENT_ELEMENT(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("elementid"), OnMouseOver) // id?elementid??????????
		//DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("myclass"), OnMouseOver) // class?myclass??????????
		//DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("div"), OnMouseOver) // ????DIV????onmouseover?????
		//DHTML_EVENT_AXCONTROL(controlMethodDISPID, _T("objectid"), OnControlMethod) // ActiveX????????
	END_DHTML_EVENT_MAP() 

	BEGIN_MSG_MAP(CHtmlViewDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnBnClickedOk)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	CHtmlViewDlg();
/****************************************************************************************************/
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
virtual void initDlg(UINT infouid, HWND _hWnd=NULL);
//Dlg 생성 초기화(이미지파일 직접로딩)
virtual void initDlg(LPCTSTR infoui, HWND _hWnd=NULL);
//Dlg Show
virtual void DlgShow(int nCmdShow, int _startImage=0);
//이미지 선택
virtual void ImageChange(int _ImageNum);
//배경 애니메이션
virtual void DrawAnimation();
//생성 타임 가져오기
virtual DWORD GetShowTime();
//파괴
virtual void DestoryDlg();
//모달 close
virtual void ModalClose();
//활성화 상태
virtual BOOL isActive();
//dlg 메시지
virtual BOOL Msg(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0);
/*********************************************************************************************************/
virtual void OnBeforeNavigate(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	// your code is here.
}
virtual void OnNavigateComplete(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	// your code is here.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL OnEraseBkgnd(CDCHandle dc);
virtual void OnDocumentComplete(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	// your code is here.
	CComPtr<IHTMLElementCollection> spElemAll;
	GetElementsByName(_T("Table1"), &spElemAll);

	long len = 0;
	HRESULT hr = S_OK;
	hr = spElemAll->get_length(&len);
	if (spElemAll==NULL)
		return;
	for (long i=0; i<len; i++)
	{
		CComPtr<IDispatch> spdisp;
		hr = spElemAll->item(CComVariant(i), CComVariant(i), &spdisp);
		if (spdisp==NULL)
			continue;

		CComQIPtr<IHTMLElement> spElem = spdisp;
		if (spElem==NULL)
			continue;

		CComBSTR className;
		hr = spElem->get_tagName(&className);
		CString szTemp1; 
		szTemp1 = className; 

	}
}
CString VariantToString(VARIANT * va)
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

HRESULT OnClick(IHTMLElement* p)
{
	BSTR bStr1; 
	p->get_id(&bStr1); 
	CString szTemp1; 
	szTemp1 = bStr1; 

	BSTR bStr; 
	p->get_innerText(&bStr); 
	CString szTemp; 
	szTemp = bStr; 

	VARIANT varRet;
	VariantInit(&varRet);
	HRESULT hr = p->getAttribute(L"TagData", 0, &varRet); 
	CString strv;
	if (hr==S_OK)
	{
		strv = VariantToString(&varRet);
	}

	BSTR bStr3; 
	p->get_innerText(&bStr3); 
	CString szTemp3; 
	szTemp3 = bStr3; 

	VARIANT varRet2;
	VariantInit(&varRet2);
	varRet2 = GetControlProperty(_T("Object1"), _T("movie"));
	CString strv2;
	strv2 = VariantToString(&varRet2);

// 	if(szTemp1.Compare(_T("확인"))==0)
// 	{
// 		SetElementText(_T("Text_OK"), L"확인");
// 		SetElementText(_T("Text_Number"), L"번호:1111");
// 		SetElementText(_T("Text_Money"), L"금액 : 1000 원");
// 		SetElementText(_T("Text_Date"), L"날짜 : 2013.01.17");
// 	}
// 	else
// 	{
// 		SetElementText(_T("Text_OK"), L"취소");
// 		SetElementText(_T("Text_Number"), L"");
// 		SetElementText(_T("Text_Money"), L"");
// 		SetElementText(_T("Text_Date"), L"");
// 		USES_CONVERSION;
// 		m_strCurrentUrl=_T("http://www.imyq.co.kr");
// 		Navigate(OLE2CT(m_strCurrentUrl));
// 	}
	if(szTemp.Compare(_T("JScriptfuncCall"))==0)
	{
		vector<CString> scriptValue;
		scriptValue.clear();
		CallJScript(_T("funccalltest"), scriptValue);
	}
	return S_OK;
}
	//초기화 함수
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	LRESULT OnBnClickedOk(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
};
