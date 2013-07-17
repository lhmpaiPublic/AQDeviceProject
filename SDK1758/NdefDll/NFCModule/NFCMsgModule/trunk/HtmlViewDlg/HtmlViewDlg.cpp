//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "../resource.h"
#include "HtmlViewDlg.h"
#include "../MainDlg.h"
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CHtmlViewDlg::CHtmlViewDlg():
imageloadinfo(""),
imageload("")
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CHtmlViewDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	//m_nHtmlResID = IDR_HTM_TASKVIEW;
	//LoadFromResource(IDR_HTM_TASKVIEW);
	USES_CONVERSION;
	m_strCurrentUrl=_T("I:\\_AQDeviceProject\\AQDeviceProject\\SDK1758\\NdefDll\\NFCModule\\NFCMsgModule\\NDEFDataTest\\trunk\\buttest.html");
	Navigate(OLE2CT(m_strCurrentUrl));
	ModifyStyle(0, WS_CLIPCHILDREN|WS_CHILDWINDOW);

	vecFileStreamString htmlviewInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, htmlviewInfo)==FALSE) return 0;
	UINT locationX;
	UINT locationY;
	UINT cX;
	UINT cY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(htmlviewInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);
	CTypeChangHelp::stringtoUINT(posToken[2], cX);
	CTypeChangHelp::stringtoUINT(posToken[3], cY);

	strBackgrand=htmlviewInfo[1];

	SetWindowPos(NULL,locationX,locationY,cX, cY,SWP_SHOWWINDOW);
	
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
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CHtmlViewDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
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
	CMainDlg::pMainDlg->TransferMessage(_T("OnBeforeNavigate"));
}
void CHtmlViewDlg::OnNavigateComplete(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	// your code is here.
	//출력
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
	CMainDlg::pMainDlg->TransferMessage(_T("OnDocumentComplete"));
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

		//출력
		CString str = _T("TagName:");
		CMainDlg::pMainDlg->TransferMessage(str+szTemp1);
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

HRESULT CHtmlViewDlg::OnClick(IHTMLElement* p)
{
	//출력
	CMainDlg::pMainDlg->TransferMessage(_T("OnClick"));
	BSTR bStr1; 
	p->get_id(&bStr1); 
	CString szTemp1; 
	szTemp1 = bStr1; 

	//출력
	CString str = _T("TagId:");
	CMainDlg::pMainDlg->TransferMessage(str+szTemp1);

	BSTR bStr; 
	p->get_innerText(&bStr); 
	CString szTemp; 
	szTemp = bStr; 
	//출력
	str = _T("inner Test:");
	CMainDlg::pMainDlg->TransferMessage(str+szTemp);
	VARIANT varRet;
	VariantInit(&varRet);
	HRESULT hr = p->getAttribute(L"TagData", 0, &varRet); 
	CString strv;
	if (hr==S_OK)
	{
		strv = VariantToString(&varRet);
		//출력
		str = _T("TagData Attrubute:");
		CMainDlg::pMainDlg->TransferMessage(str+strv);
	}

	BSTR bStr3; 
	p->get_className(&bStr3); 
	CString szTemp3; 
	szTemp3 = bStr3; 

	//출력
	str = _T("className:");
	CMainDlg::pMainDlg->TransferMessage(str+szTemp3);

	VARIANT varRet2;
	VariantInit(&varRet2);
	varRet2 = GetControlProperty(_T("Object1"), _T("movie"));
	CString strv2;
	strv2 = VariantToString(&varRet2);

	//출력
	str = _T("obj move:");
	CMainDlg::pMainDlg->TransferMessage(str+strv2);

	if(szTemp1.Compare(_T("ButtonOK"))==0)
	{
		SetElementText(_T("Text_OK"), L"확인");
		SetElementText(_T("Text_Number"), L"번호:1111");
		SetElementText(_T("Text_Money"), L"금액 : 1000 원");
		SetElementText(_T("Text_Date"), L"날짜 : 2013.01.17");
	}
	else
	{
		SetElementText(_T("Text_OK"), L"취소");
		SetElementText(_T("Text_Number"), L"번호:0000");
		SetElementText(_T("Text_Money"), L"금액 : 0 원");
		SetElementText(_T("Text_Date"), L"날짜 : ");
// 		USES_CONVERSION;
// 		m_strCurrentUrl=_T("http://www.imyq.co.kr");
// 		Navigate(OLE2CT(m_strCurrentUrl));
	}
	if(szTemp.Compare(_T("JScriptfuncCall"))==0)
	{
		str = _T("JScriptfuncCall");
		CMainDlg::pMainDlg->TransferMessage(str);
		vector<CString> scriptValue;
		scriptValue.clear();
		CComVariant vaResult;
		scriptValue.push_back(_T("C++Call"));
		CallJScript(_T("funccalltest"), scriptValue, &vaResult);
		//출력
		str = _T("JScript return:");
		CMainDlg::pMainDlg->TransferMessage(str+VariantToString(&vaResult));
	}
	return S_OK;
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
	//m_strCurrentUrl = _T("www.microsoft.com");
	imageloadinfo=infoui;
	imageloadinfo+=_T(".txt");
	imageload=infoui;
	imageload+=_T("\\");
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