//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "TagCompleteDlg.h"

////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CTagCompleteDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CTagCompleteDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	popimage=infoui;
}
//Dlg Show
void CTagCompleteDlg::DlgShow(int nCmdShow, int _startImage)
{
	ShowWindow(nCmdShow);
	// 	//종료 타이머
	if(dwTimeOutContent)
	{
		m_Timer.StopTimer();
		m_Timer.SetTimerOwner(this); 
		if(!m_Timer.SetInterval(dwTimeOutContent)) 
		{ 
			return; 
		} 
		m_Timer.SetCount(1); 
		m_Timer.StartTimer(); 
	}
	bDestoryFlag=FALSE;
}
//이미지 선택
void CTagCompleteDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CTagCompleteDlg::DrawAnimation()
{

}
//생성 타임 가져오기
DWORD CTagCompleteDlg::GetShowTime()
{
	return 0;
}
//파괴
void CTagCompleteDlg::DestoryDlg()
{

}
//모달 close
void CTagCompleteDlg::ModalClose()
{
	if(bDestoryFlag==FALSE)
		PostMessage(WM_CLOSE);
	bDestoryFlag=TRUE;
}
//활성화 상태
BOOL CTagCompleteDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CTagCompleteDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CTagCompleteDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{

	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	int iX  = GetSystemMetrics(SM_CXSCREEN);
	int iY  = GetSystemMetrics(SM_CYSCREEN);

	vector<CString> ImgToken;
	CTypeChangHelp::Tokenize(popimage.GetBuffer(0), ImgToken);
	strBackgrand=UIRoot+_T("\\")+ImgToken[0];

	//윈도우 Rgn
	_GARgn::SetShapeBitmap(UIRoot+_T("\\")+ ImgToken[1],RGB(254,254,254),RGB(255,255,255),m_hRgn);
	SetWindowRgn(m_hRgn, false);

	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad(strBackgrand.GetBuffer(0));
	CBitmap hbit = pBitmap.GetWinBitmap();
	SIZE bmSize;
	if(hbit.GetSize(bmSize))
	{
		int imghalfX = bmSize.cx/2;
		int imghalfY = bmSize.cy/2;
		int XCenter=(iX/2)-imghalfX;
		int YCenter=(iY/2)-imghalfY;
		SetWindowPos(HWND_TOPMOST, CRect(XCenter, YCenter, XCenter+bmSize.cx, YCenter+bmSize.cy), 0);
	}

	CTypeChangHelp::stringtoUINT(ImgToken[2], dwTimeOutContent);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CTagCompleteDlg::OnMMTimer(UINT uID)
{
	m_Timer.StopTimer();
	ShowWindow(SW_HIDE);
	bDestoryFlag=TRUE;
}
LRESULT CTagCompleteDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	//EndDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CTagCompleteDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CTagCompleteDlg::OnMouseMove(UINT nFlags, CPoint point)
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
LRESULT CTagCompleteDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	// unregister message filtering and idle updates
	bDestoryFlag=TRUE;
	if(m_hRgn)
	{
		m_hRgn.DeleteObject();
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CTagCompleteDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad(strBackgrand.GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	if(backimage.GetSize(bmSize))
	{
		// create memory DC
		dc.SetBkColor(RGB(255,0,0));
		CDC * pMemDC = new CDC;
		pMemDC -> CreateCompatibleDC(dc.m_hDC);
		CBitmapHandle pOldBitmap;
		pOldBitmap = pMemDC -> SelectBitmap(backimage);
		dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
		pMemDC -> SelectBitmap(pOldBitmap);
		delete pMemDC;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
// void CTagCompleteDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
// {
// 	DlgClose();
// }
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CTagCompleteDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
}