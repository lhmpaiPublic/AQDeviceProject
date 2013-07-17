// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HttpClient/HttpApi.h"
#include "HttpClient/WinHttpApi.h"

#include <MsXml2.h>
#include "xml/MSXmlParser.h"
#include "GdiDlg/MainGdiDlg.h"

#include "DebugDlg/DebugDlg.h"
#include "MainDlg.h"

CString MyName=_T("");
//
ATOM Atom=0;
//
CString AtomData=_T("");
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

	memset(&fontinfo, 0, sizeof(LOGFONT));
	fontinfo.lfHeight   = 20;
	fontinfo.lfWeight   = 10;
	fontinfo.lfWeight   = FW_BOLD;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("MS UI Gothic"));

	fontcolor=0;

	//윈도우 이름 등록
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
	CDebugDlg::CreateDebug();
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
	CDebugDlg::ReleaseDebug();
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
void CMainDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
// 	RECT rc;
// 	GetClientRect(&rc);
// 	if(rc.top+50>point.y)
// 		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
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
	WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
	PostMessage(WM_COMMAND, wparam, 0);

	//DID 실행파일을 종료 메시지 전달
	HWND hDidWnd=::FindWindow(NULL, gdi->GetSpyExeText());
	if(hDidWnd)
	{
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		SendMessage(hDidWnd, WM_COMMAND, wparam, 0);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnMainDlgUserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	if(gdi)
	{
		gdi->MainDlgUserMessage(uMsg, wParam, lParam);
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
	UINT u = GlobalGetAtomName((ATOM)wParam, buf, BUFFSIZE_1024);
	switch (HIWORD(wParam))
	{
	case 0:
		{
		}break;
	case 1:
		{
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString updatestr;
			updatestr.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
				gdi->GetLogParam(),
				CMainGdiDlg::GetPcName(),
				dateTime.GetYear(), dateTime.GetMonth(),
				dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
				,buf);
			CHttpApi::Post_Query(gdi->GetServerLogUrl(), updatestr);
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
	pBitmap.Load(gdi->GetBkImage(), _T("PNG"));
	CBitmap backimage = pBitmap.GetWinBitmap();
	// create memory DC
	dc.SetBkColor(RGB(255,0,0));
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(dc.m_hDC);
	CBitmapHandle pOldBitmap;

	SIZE bmSize;
	backimage.GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(backimage);
	DrawWhiteText(pMemDC);
	dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	pMemDC -> SelectBitmap(pOldBitmap);
	delete pMemDC;
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::DrawWhiteText(CDC* pDC)
{
	CString bkText;
	bkText = gdi->GetBkText();
	if(bkText==_T("")) return;

	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);
	//충전 금액
	pDC->DrawText (bkText, -1, CRect(48,0,136,46), DT_SINGLELINE | DT_LEFT |DT_VCENTER);
	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}