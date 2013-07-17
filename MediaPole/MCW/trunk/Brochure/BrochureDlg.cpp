//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Brochure.h"

#define CONTENTSMALLTHREAD_LOOPTIME 200
CBrochureDlg::CBrochureDlg():
aniFlag(0),
aniTime(0),
bDestoryFlag(FALSE),
moveindex(0), 
imgnum(0)
{

}
void CBrochureDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}
int CBrochureDlg::imgId[1]={IDB_BROCHURE_BACKGRAND01};
LRESULT CBrochureDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	//애니메이션 스래드
	//NfcThread.Create(ThreadProcess, (LPVOID)this);

	brochurebtn1.Create(m_hWnd, CRect(31, 130, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_BROCHURE_1);
	brochurebtn1.initSuperButton(IDB_BROCHURE_BTN01);

	brochurebtn2.Create(m_hWnd, CRect(289, 130, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_BROCHURE_2);
	brochurebtn2.initSuperButton(IDB_BROCHURE_BTN02);

	brochurebtn3.Create(m_hWnd, CRect(549, 130, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_BROCHURE_3);
	brochurebtn3.initSuperButton(IDB_BROCHURE_BTN03);

	brochurebtn4.Create(m_hWnd, CRect(808, 130, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_BROCHURE_4);
	brochurebtn4.initSuperButton(IDB_BROCHURE_BTN04);

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(imgId[0],"PNG");
	CBitmap backimage = pBitmap.GetWinBitmap();
	BITMAP bitmap;
	::GetObject(backimage, sizeof(BITMAP), &bitmap); 
	int imgBackX = bitmap.bmWidth;
	int imgBackY = bitmap.bmHeight;

	CRect parentRect;
	::GetWindowRect(hWnd, &parentRect);
	SetWindowPos(hWnd, CRect(parentRect.left, (826-200), parentRect.left+imgBackX, (826-200)+imgBackY), 0);
	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CBrochureDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
	brochurebtn1.DestroyWindow();
	brochurebtn2.DestroyWindow();
	brochurebtn3.DestroyWindow();
	brochurebtn4.DestroyWindow();
	return 0;
}
LRESULT CBrochureDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CBrochureDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CBrochureDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CBrochureDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_COUPONCLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
void CBrochureDlg::buttonAnimation()
{
	++imgnum%=16;
	InvalidateRect(NULL);
	//InvalidateRect를 강제로 바로 실행 하기 위해존제..
	UpdateWindow();
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CBrochureDlg::ThreadProcess(LPVOID lpArg)
{
	CBrochureDlg *MallDlg = (CBrochureDlg *)lpArg;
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
BOOL CBrochureDlg::OnEraseBkgnd(CDCHandle dc)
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