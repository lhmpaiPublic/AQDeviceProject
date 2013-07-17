//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeAlphaDlg.h"

CServeAlphaDlg::CServeAlphaDlg():
bDestoryFlag(FALSE),
uCreateInfo(0),
imageloadinfo(""),
imageload("")
{

}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeAlphaDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServeAlphaDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	imageload=UIRoot+_T("\\")+infoui+_T("\\");
	imageloadinfo=UIRoot+_T("\\")+infoui+_T(".txt");
}
//Dlg Show
void CServeAlphaDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServeAlphaDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServeAlphaDlg::DrawAnimation()
{
}
//생성 타임 가져오기
DWORD CServeAlphaDlg::GetShowTime()
{
	return 0;
}
//윈도우 SW_SHOW 인가
BOOL CServeAlphaDlg::IsWindowShow()
{
	return FALSE;
}
//파괴
void CServeAlphaDlg::DestoryDlg()
{

}
//모달 close
void CServeAlphaDlg::ModalClose()
{

}
//활성화 상태
BOOL CServeAlphaDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServeAlphaDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServeAlphaDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	vecFileStreamString ServeAlphaInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, ServeAlphaInfo)==FALSE) return 0;
	UINT locationX;
	UINT locationY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(ServeAlphaInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);

	vector<CString> dlgbackToken;
	CTypeChangHelp::Tokenize(ServeAlphaInfo[1].GetBuffer(0), dlgbackToken);

	strBackgrand=dlgbackToken[0];
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);
	SetWindowPos(HWND_TOPMOST,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	SetWindowLong (GWL_EXSTYLE, GetWindowLong(GWL_EXSTYLE) | WS_EX_LAYERED );
	SetLayeredWindowAttributes(m_hWnd, 0, 50, LWA_ALPHA);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServeAlphaDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	bDestoryFlag=TRUE;
	return 0;
}
LRESULT CServeAlphaDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeAlphaDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeAlphaDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeAlphaDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeAlphaDlg::OnEraseBkgnd(CDCHandle dc)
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
	return TRUE;
}