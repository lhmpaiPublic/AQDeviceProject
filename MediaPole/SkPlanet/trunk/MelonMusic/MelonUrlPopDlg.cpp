//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MelonUrlPopDlg.h"
#include "../Explorer/\ExplorerDlg.h"
CWTLIExplorer* pBrowser;
CString NOTICURL = _T("http://www.melon.com/cds/chart/web/chartrealtime_list.htm ");
void CMelonUrlPopDlg::init(UINT id, UINT gifid)
{
	//
	bClose=FALSE;
	imgid=id;
	gifimgid = gifid;
}
void CMelonUrlPopDlg::DlgClose()
{
	if(bClose==FALSE)
		PostMessage(WM_CLOSE);
	bClose=TRUE;
}
LRESULT CMelonUrlPopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{

	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	// 		CSize size = m_image->GetSize();
	// 
	// 		int Xcenter = 0;
	// 		int Ycenter = 826;
	//  		couponpopimg.Create(this->m_hWnd, CRect(0, 0, size.cx, size.cy),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);
	// 		m_image->InitAnimation(couponpopimg.m_hWnd, CPoint(0,0));
	// 		SetWindowPos(NULL, CRect(Xcenter, Ycenter, Xcenter+size.cx, Ycenter+size.cy), 0);
	int Xcenter = 0;
	int Ycenter = 826-200;

	CGdiPlusBitmapResource pBitmap1;
	pBitmap1.Load(imgid,"PNG");
	CBitmap bit1 = pBitmap1.GetWinBitmap();
	BITMAP bitmap1;
	::GetObject(bit1, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;

	SetWindowPos(NULL, CRect(Xcenter, Ycenter, Xcenter+imgX, 1920), 0);

	img2.Create(m_hWnd, CRect(0, imgY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);

	if (img2.m_hWnd)
	{
		m_wndBanner.SubclassWindow(img2.m_hWnd);
		if (m_wndBanner.Load(MAKEINTRESOURCE(gifimgid),_T("GIF")))
			m_wndBanner.Draw();
	};
	pBrowser=NULL;
	pBrowser = new CWTLIExplorer;
	if (::IsWindow(pBrowser->Create(m_hWnd, CRect(0,0, imgX,imgY), _T("about:blank"), WS_CHILD|WS_VISIBLE|WS_BORDER|WS_HSCROLL|WS_VSCROLL)))
	{
		CComVariant vNull;
		CComVariant vUrl(NOTICURL);
		(*pBrowser)->Navigate2(&vUrl, &vNull, &vNull, &vNull, &vNull);
	}

	//종료 타이머
	m_Timer.SetTimerOwner(this); 
	if(!m_Timer.SetInterval(15000)) 
	{ 
		return TRUE; 
	} 
	m_Timer.SetCount(1); 
	m_Timer.StartTimer(); 
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMelonUrlPopDlg::OnMMTimer(UINT uID)
{
	DlgClose();
}
LRESULT CMelonUrlPopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	m_Timer.StopTimer();
	EndDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMelonUrlPopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMelonUrlPopDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
// 	RECT rc;
// 	GetClientRect(&rc);
// 	if(rc.top+100>point.y)
// 		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMelonUrlPopDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(nID)
	{
	case IDC_COUPONBUT_X:
		{
			PostMessage(WM_CLOSE);
		}
	}
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CMelonUrlPopDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	// unregister message filtering and idle updates
	m_wndBanner.UnLoad();
	m_wndBanner.UnsubclassWindow();
	img2.DestroyWindow();

	pBrowser->DestroyWindow();
	delete pBrowser;
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMelonUrlPopDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	DlgClose();
}