//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HtmlViewDlg.h"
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
	m_strCurrentUrl=_T("I:\\_AQDeviceProject\\AQDeviceProject\\MediaPole\\KTBusShelter\\KTBusShelter\\buttest.html");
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
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
// HRESULT CHtmlViewDlg::OnClick(IHTMLElement*)
// {
// 	return S_OK;
// }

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
	imageloadinfo=UIRoot+_T("\\")+infoui+_T(".txt");
	imageload=UIRoot+_T("\\")+infoui+_T("\\");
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