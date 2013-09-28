// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MainDlg.h"
#include "GdiDlg/MainGdiDlg.h"

CString UIRoot=_T("");
CString CMainGdiDlg::UIRootBackgrand=_T("");
CString MyName=_T("");
//
CString SpyAtomData=_T("");
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainDlg::CMainDlg():
gdi(NULL)
{}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message==WM_KEYDOWN)
	{
		switch(pMsg->wParam)
		{
		case VK_SPACE:
			{
		   		PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
			}break;
		}
		return TRUE;
	}
	if(pMsg->message==WM_GESTURE)
	{
		//MessageBox(_T("gesture++++++++++++Main"));
	}
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnIdle()
{
	return FALSE;
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	//커서 숨기기
	//ShowCursor(FALSE);
	// center the dialog on the screen
	CenterWindow();
	SetWindowText(MyName);
	// set icons
	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
	SetIcon(hIconSmall, FALSE);

	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	pLoop->AddIdleHandler(this);

	UIAddChildWindowContainer(m_hWnd);
	//=============================================
	//  Gdiplus 사용 시작
	//=============================================
	CGdiPlusBitmap::GdiStart();
	//=============================================
	// 오브젝트 생성
	//=============================================
	CreateObject();
	//화면 전체 크기를 얻는다
	//int iX  = GetSystemMetrics(SM_CXSCREEN);
	//int iY  = GetSystemMetrics(SM_CYSCREEN);
	//SetWindowPos(NULL,0,0,iX , iY,SWP_SHOWWINDOW);
	//=============================================

	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 생성 함수
//|
//---------------------------------------------------------------
BOOL CMainDlg::CreateObject() 
{
	//======================================
	// Main Dlg Gdi 클래스
	//======================================
	gdi = new CMainGdiDlg;
	if(gdi)
	{
		//======================================
		//=============================================
		// UI 초기화(윈도우 핸들을 넘긴다)
		//=============================================
		//SetWindowPos(NULL,0,0,1080, 1920,SWP_SHOWWINDOW);
		gdi->initDlg(m_hWnd);
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|오브젝트 객체 소멸 함수
//|
//---------------------------------------------------------------
void CMainDlg::Release()
{
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	pLoop->RemoveIdleHandler(this);

	//커서 숨기기 해제
	ShowCursor(TRUE);
	//=============================================
	//  버튼 컨트롤 생성 제거
	//=============================================
	if(gdi)
	{
		gdi->ControlDestroy();
		delete ((CMainGdiDlg*)gdi);	gdi=NULL;
	}
	//=============================================
	//  Gdiplus 사용 종료
	//=============================================
	CGdiPlusBitmap::GdiShut();
	//
	return 0;
}
//--------------------------------------------------------------
//|
//|종료 버튼
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	//오브젝트 클래스 멤버 메모리 해제
	Release();
	//Dlg 종료 함수
	CloseDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|DLG 종료 함수
//|
//---------------------------------------------------------------
void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	if(gdi)
	{
		if(gdi->ButtonClickedMessage(uNotifyCode,nID)==FALSE)
			SetMsgHandled(FALSE);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnTimer(UINT_PTR nIDEvent)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
// 	RECT rc;
// 	GetClientRect(&rc);
// 	if(rc.top+50>point.y)
// 		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDeviceCmdCallMessage(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(gdi)
	{
		//gdi->DeviceCmdCallMessage(wParam);
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnNfcAqDeviceMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	if(gdi)
	{
		gdi->NfcAqDeviceMessage(wParam, lParam);
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnServeDlgMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	if(gdi)
	{
		gdi->ServeDlgMessage(uMsg, wParam, lParam);
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnIpcAtomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	TCHAR buf[BUFFSIZE_1024];
	memset(buf, 0, BUFFSIZE_1024);
	UINT u = GlobalGetAtomName((ATOM)LOWORD(wParam), buf, BUFFSIZE_1024);
	switch (HIWORD(wParam))
	{
	case 0:
		{
		}break;
	case 1:
		{

		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad(CMainGdiDlg::UIRootBackgrand.GetBuffer(0));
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
LRESULT CMainDlg::OnDebugMessageCall(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch(uMsg)
	{
	case WM_COMMANDDEBUGSTRING:
		{
			char vc_b[BUFFSIZE_2048]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

		}break;
	default:
		{
		}break;
	}
	return S_OK;
}
void CMainDlg::OnGetMinMaxInfo(LPMINMAXINFO lpMMI)
{
	CRect rc; 
	GetWindowRect( rc ); 

	lpMMI->ptMaxSize.x = rc.right - rc.left; 
	lpMMI->ptMaxSize.y = rc.bottom - rc.top; 
	lpMMI->ptMaxTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMaxTrackSize.y = rc.bottom - rc.top; 
	lpMMI->ptMinTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMinTrackSize.y = rc.bottom - rc.top; 
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if((point.x>0 && point.x<93)&& (point.y>550 && point.y<618))
	{
		//DID 실행파일을 종료 메시지 전달
		HWND hUpdateWnd=::FindWindow(NULL, SpyAtomData);
		if(hUpdateWnd)
		{
			WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
			SendMessage(hUpdateWnd, WM_COMMAND, wparam, 0);
		}
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		PostMessage(WM_COMMAND, wparam);
	}
	else if((point.x>1000 && point.x<1080)&& (point.y>550 && point.y<618))
	{
		
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnCopyData(CWindow wnd, PCOPYDATASTRUCT pCopyDataStruct)
{
	DWORD code = pCopyDataStruct->dwData;
	DWORD cbData = pCopyDataStruct->cbData;

	byte* vc_b = NULL;
	if(cbData)
	{
		vc_b = new byte[cbData+5];
		memset(&vc_b[0], NULL, cbData+5);
		memcpy(&vc_b[0], &cbData, 4);
		memcpy(&vc_b[4], pCopyDataStruct->lpData, cbData);
	}
	PostMessage(WM_COPYDATAMSG, code, (LPARAM)vc_b);
	return TRUE;
}