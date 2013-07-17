//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServePopDlg.h"

////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServePopDlg::initDlg(UINT infouid, HWND _hWnd, UINT Msg)
{
	uCreateInfo=infouid; bDestoryFlag=FALSE;
}
//Dlg Show
void CServePopDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServePopDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServePopDlg::DrawAnimation()
{

}
//생성 타임 가져오기
DWORD CServePopDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServePopDlg::DestoryDlg()
{

}
//모달 close
void CServePopDlg::ModalClose()
{
	if(bDestoryFlag==FALSE)
		PostMessage(WM_CLOSE);
	bDestoryFlag=TRUE;
}
//활성화 상태
BOOL CServePopDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
LRESULT CServePopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{

	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	//메인 배경 이미지에 맞게  생성
	CString str;
	vector<CString> StrToken;
	UINT locationY;
	UINT staticImage;
	UINT gifImage;
	str.LoadString(hDynamicRcDll, uCreateInfo);
	CTypeChangHelp::Tokenize(str.GetBuffer(0), StrToken);

	CTypeChangHelp::stringtoUINT(StrToken[0], locationY);
	CTypeChangHelp::stringtoUINT(StrToken[1], staticImage);
	CTypeChangHelp::stringtoUINT(StrToken[2], gifImage);
	CTypeChangHelp::stringtoUINT(StrToken[3], dwTimeOutContent);

	pPopItem.Create(m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, staticImage);
	pPopItem.initSuperStatic(hDynamicRcDll, staticImage);

	CSize bmSize = pPopItem.GetImageSize();
	pGifSub.Create(m_hWnd, CRect(0, bmSize.cy, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, gifImage);
	if (pGifSub.m_hWnd)
	{
		m_wndBanner.SubclassWindow(pGifSub.m_hWnd);
		if (m_wndBanner.Load(hDynamicRcDll, MAKEINTRESOURCE(gifImage),_T("GIF")))
			m_wndBanner.Draw();
	};
	CSize gifsize = m_wndBanner.GetSize();
	SetWindowPos(NULL,0,locationY,bmSize.cx, bmSize.cy+gifsize.cy,SWP_SHOWWINDOW);
	//종료 타이머
	if(dwTimeOutContent)
	{
		m_Timer.SetTimerOwner(this); 
		if(!m_Timer.SetInterval(dwTimeOutContent)) 
		{ 
			return TRUE; 
		} 
		m_Timer.SetCount(1); 
		m_Timer.StartTimer(); 
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnMMTimer(UINT uID)
{
	m_Timer.StopTimer();
	ModalClose();
}
LRESULT CServePopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	EndDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServePopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
// 	RECT rc;
// 	GetClientRect(&rc);
// 	if(rc.top+100>point.y)
// 		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServePopDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	// unregister message filtering and idle updates
	m_wndBanner.UnLoad();
	m_wndBanner.UnsubclassWindow();
	pPopItem.DestroyWindow();
	pGifSub.DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
// void CServePopDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
// {
// 	DlgClose();
// }
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	ModalClose();
}