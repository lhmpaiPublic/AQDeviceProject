//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MelonMusicDlg.h"

#define CONTENTSMALLTHREAD_LOOPTIME 200
CMelonMusicDlg::CMelonMusicDlg():
aniFlag(0),
aniTime(0),
bDestoryFlag(FALSE),
moveindex(0), 
imgnum(0)
{

}
void CMelonMusicDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}
int CMelonMusicDlg::imgId[CONTENTSBACKGRAND_COUNT]={IDB_MELONBACKGRAND01};
LRESULT CMelonMusicDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	//애니메이션 스래드
	//NfcThread.Create(ThreadProcess, (LPVOID)this);

	CGdiPlusBitmapResource pBitmap1;
	pBitmap1.Load(IDB_CPPNG01,"PNG");
	CBitmap bit1 = pBitmap1.GetWinBitmap();
	BITMAP bitmap1;
	::GetObject(bit1, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth/3;
	int imgY = bitmap1.bmHeight;

	contentsbtn1.Create(m_hWnd, CRect(0, 99, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_1);
	contentsbtn1.initSuperButton(IDB_MELONBTN01);

	contentsbtn2.Create(m_hWnd, CRect(157, 99, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_2);
	contentsbtn2.initSuperButton(IDB_MELONBTN02);

	contentsbtn3.Create(m_hWnd, CRect(282, 99, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_3);
	contentsbtn3.initSuperButton(IDB_MELONBTN03);

	contentsbtn4.Create(m_hWnd, CRect(407, 99, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_4);
	contentsbtn4.initSuperButton(IDB_MELONBTN04);

	contentsbtn5.Create(m_hWnd, CRect(532, 99, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_5);
	contentsbtn5.initSuperButton(IDB_MELONBTN05);

	contentsbtn6.Create(m_hWnd, CRect(0, 308, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_6);
	contentsbtn6.initSuperButton(IDB_MELONBTN06);

	contentsbtn7.Create(m_hWnd, CRect(157, 308, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_7);
	contentsbtn7.initSuperButton(IDB_MELONBTN07);

	contentsbtn8.Create(m_hWnd, CRect(282, 308, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_8);
	contentsbtn8.initSuperButton(IDB_MELONBTN08);

	contentsbtn9.Create(m_hWnd, CRect(407, 308, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_9);
	contentsbtn9.initSuperButton(IDB_MELONBTN09);

	contentsbtn10.Create(m_hWnd, CRect(532, 308, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_10);
	contentsbtn10.initSuperButton(IDB_MELONBTN10);

	contentsbtn11.Create(m_hWnd, CRect(680, 415, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MELONBTN_11);
	contentsbtn11.initSuperButton(IDB_MELONBTN11);

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(imgId[0],"PNG");
	CBitmap backimage = pBitmap.GetWinBitmap();
	BITMAP bitmap;
	::GetObject(backimage, sizeof(BITMAP), &bitmap); 
	int imgBackX = bitmap.bmWidth;
	int imgBackY = bitmap.bmHeight;

	CRect parentRect;
	::GetWindowRect(hWnd, &parentRect);
	SetWindowPos(hWnd, CRect(parentRect.left, 626, parentRect.left+imgBackX, 626+imgBackY), 0);
	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CMelonMusicDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	if(NfcThread.IsRunning())
	{
		NfcThread.Release();
	}
	bDestoryFlag=TRUE;
	contentsbtn1.DestroyWindow();
	contentsbtn2.DestroyWindow();
	contentsbtn3.DestroyWindow();
	contentsbtn4.DestroyWindow();
	contentsbtn5.DestroyWindow();
	contentsbtn6.DestroyWindow();
	contentsbtn7.DestroyWindow();
	contentsbtn8.DestroyWindow();
	contentsbtn9.DestroyWindow();
	contentsbtn10.DestroyWindow();
	contentsbtn11.DestroyWindow();
	return 0;
}
LRESULT CMelonMusicDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMelonMusicDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMelonMusicDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMelonMusicDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_COUPONCLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
void CMelonMusicDlg::buttonAnimation()
{
	//++imgnum%=CONTENTSBACKGRAND_COUNT;
	//InvalidateRect(NULL);
	//InvalidateRect를 강제로 바로 실행 하기 위해존제..
	//UpdateWindow();
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CMelonMusicDlg::ThreadProcess(LPVOID lpArg)
{
	CMelonMusicDlg *MallDlg = (CMelonMusicDlg *)lpArg;
	while (MallDlg->NfcThread.IsRunning()  && MallDlg->NfcThread.WaitForThread(CONTENTSMALLTHREAD_LOOPTIME)==FALSE)
	{
		MallDlg->buttonAnimation();
	}
	MallDlg->NfcThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMelonMusicDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(imgId[imgnum],"PNG");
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
void CMelonMusicDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
}
