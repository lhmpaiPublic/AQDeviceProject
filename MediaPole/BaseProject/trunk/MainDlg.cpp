// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MainDlg.h"
#include "GdiDlg/GdiDlg.h"
#include "OutputDebug/OutputDebug.h"

CString UIRoot="";
CString UIRootBackgrand="";
CString MediaDirectory="";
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
	if(pMsg->message==WM_LBUTTONDBLCLK)
	{
		return TRUE;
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
	// center the dialog on the screen
	CenterWindow();

	//윈도우 이름 등록
	SetWindowText(_T("AQDID"));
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
# if DEBUGVIEWER
#ifdef _DEBUG
	debug = new CTraceWinDebug(_T("Baseclass_Debug"));
#else
	debug = new CTraceFileDebug(_T("Baseclass_Debug"));
#endif
#endif //DEBUGVIEWER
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
	//=============================================
	//  버튼 컨트롤 생성 제거
	//=============================================
	if(gdi)
	{
		gdi->ControlDestroy();
		delete ((CMainGdiDlg*)gdi);	gdi=NULL;
	}
	//|=============================================
	//|디버그 출력 창을 제일 나중에 종료한다
	//|==================================================
# if DEBUGVIEWER
	if(debug)
	{
		debug->Release();
#ifdef _DEBUG
		delete ((CTraceWinDebug*)debug);	debug=NULL;
#else
		delete ((CTraceFileDebug*)debug);	debug=NULL;
#endif
	}
#endif //DEBUGVIEWER
	//=============================================
	//  Gdiplus 사용 종료
	//=============================================
	CGdiPlusBitmap::GdiShut();
	//
// 	COleDateTime dateTime;
// 	dateTime = COleDateTime::GetCurrentTime();
// 	CString strtime;
// 	strtime.Format(_T("%d년%02d월%02d일%02d시%02d분"),dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
// 	GAFileStream::CreateWriteFile(_T("DIDClose.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_BEGIN);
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
//|그리기 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnPaint(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// 여기서 뭔가를 실제로 그려준다.
	if(gdi)
	{
		gdi->DrawPaint();
	}
	return 0;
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
LRESULT CMainDlg::OnNfcAqDeviceMessage(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(gdi)
	{
		gdi->NfcAqDeviceMessage(wParam);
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
BOOL CMainDlg::OnEraseBkgnd(CDCHandle dc)
{
// 	CGdiPlusBitmapResource pBitmap;
// 	pBitmap.FileLoad(UIRootBackgrand.GetBuffer(0));
// 	CBitmap backimage = pBitmap.GetWinBitmap();
// 
// 	// create memory DC
// 	dc.SetBkColor(RGB(255,0,0));
// 	CDC * pMemDC = new CDC;
// 	pMemDC -> CreateCompatibleDC(dc.m_hDC);
// 	CBitmapHandle pOldBitmap;
// 
// 	SIZE bmSize;
// 	backimage.GetSize(bmSize);
// 	pOldBitmap = pMemDC -> SelectBitmap(backimage);
// 	dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
// 	pMemDC -> SelectBitmap(pOldBitmap);
// 	delete pMemDC;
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
			debug->Write(vc_b);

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
LRESULT CMainDlg::OnUserTimer(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(gdi)
	{
		gdi->MediaPlayTimer(wParam);
	}
	return S_OK;
}
#ifdef __cplusplus
extern "C" {
#endif

	// Passed to an app's window procedure (as a WM_NOTIFY message) whenever an
	// action has occurred on the web page (and the app has asked to be informed
	// of that specific action)
	typedef struct {
		NMHDR			nmhdr;
		IHTMLEventObj *	htmlEvent;
		LPCTSTR			eventStr;
	} WEBPARAMS; 

	// Our _IDispatchEx struct. This is just an IDispatch with some
	// extra fields appended to it for our use in storing extra
	// info we need for the purpose of reacting to events that happen
	// to some element on a web page.
// 	typedef struct {
// 		IDispatch		dispatchObj;	// The mandatory IDispatch.
// 		DWORD			refCount;		// Our reference count.
// 		IHTMLWindow2 *	htmlWindow2;	// Where we store the IHTMLWindow2 so that our IDispatch's Invoke() can get it.
// 		HWND			hwnd;			// The window hosting the browser page. Our IDispatch's Invoke() sends messages when an event of interest occurs.
// 		short			id;				// Any numeric value of your choosing that you wish to associate with this IDispatch.
// 		unsigned short	extraSize;		// Byte size of any extra fields prepended to this struct.
// 		IUnknown		*object;		// Some object associated with the web page element this IDispatch is for.
// 		void			*userdata;		// An extra pointer.
// 	} _IDispatchEx;
#ifdef __cplusplus
}
#endif

LRESULT CMainDlg::OnNotify(int idCtrl, LPNMHDR pnmh)
{
	register NMHDR	*nmhdr;
	// Is it a message that was sent from one of our _IDispatchEx's (informing us
	// of an event that happened which we want to be informed of)? If so, then the
	// NMHDR->hwndFrom is the handle to our window, and NMHDR->idFrom is 0.
	nmhdr = pnmh;
	if (nmhdr->hwndFrom == m_hWnd && !nmhdr->idFrom)
	{
	}
	return S_OK;
}