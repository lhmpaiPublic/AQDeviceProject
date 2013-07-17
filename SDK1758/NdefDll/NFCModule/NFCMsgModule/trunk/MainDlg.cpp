// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "HtmlViewDlg/HtmlViewDlg.h"
#include "MainDlg.h"

//메세지 로프 스래드
CThread CMainDlg::MessageThread;
//
CMainDlg* CMainDlg::pMainDlg=NULL;
//
BOOL CMainDlg::bInitWtl=FALSE;

DWORD WINAPI CMainDlg::MessageThreadProcess(LPVOID lphWnd)
{
	if(bInitWtl==FALSE)
	{
		HRESULT hRes = ::CoInitialize(NULL);
		// If you are running on NT 4.0 or higher you can use the following call instead to 
		// make the EXE free threaded. This means that calls come in on a random RPC thread.
		//	HRESULT hRes = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
		ATLASSERT(SUCCEEDED(hRes));
		hRes = _Module.Init(NULL, _hModule);
		ATLASSERT(SUCCEEDED(hRes));
		//
		bInitWtl=TRUE;
	}
	CMessageLoop theLoop;
	_Module.AddMessageLoop(&theLoop);
	CMainDlg dlgMain;
	dlgMain.init(lphWnd);
	pMainDlg=&dlgMain;
	if(dlgMain.Create((HWND)lphWnd) == NULL)
	{
		ATLTRACE(_T("Main dialog creation failed!\n"));
		return 0;
	}
	dlgMain.ShowWindow(SW_SHOWDEFAULT);
	int nRet = theLoop.Run();
	_Module.RemoveMessageLoop();

	if(bInitWtl)
	{
		_Module.Term();
		::CoUninitialize();
		//
		bInitWtl=FALSE;
	}
	pMainDlg=NULL;
	return 0;
}
//
void CMainDlg::initMainInstance(LPVOID lphWnd)
{
	if(MessageThread.IsRunning()==FALSE)
	{
		MessageThread.Create(MessageThreadProcess, (LPVOID)lphWnd);
	}
}
//
void CMainDlg::DestroyMainInstance()
{
	if(pMainDlg)
	{
		pMainDlg->SendMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
	}
	if(MessageThread.IsRunning())
	{
		MessageThread.Release();
	}
}
void CMainDlg::init(LPVOID lphWnd)
{
	parenthWnd = (HWND)lphWnd;
}
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}


LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	//CenterWindow();

// 	// set icons
// 	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
// 	SetIcon(hIcon, TRUE);
// 	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
// 	SetIcon(hIconSmall, FALSE);

	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	
	//윈도우 이름을 자신의 실행파일 이름으로 한다
	TCHAR ModuleName[MAX_PATH];
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	TransferMessage(ModuleName);

	htmldlg = new CHtmlViewDlg();
	htmldlg->initDlg(_T("Html1.txt"));
	htmldlg->Create(m_hWnd);
	htmldlg->ShowWindow(SW_SHOW);

	return TRUE;
}

LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	TransferMessage(_T("종료"));
	return 0;
}

LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	CloseDialog(wID);
	return 0;
}


void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}

LRESULT CMainDlg::OnCreate(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CMainDlg::TransferMessage(CString dat, TMFlagH::Enum Wparamh)
{
	ATOM Atom = GlobalAddAtom(dat);
	GetParent().PostMessage(WM_IPCATOM, MAKEWPARAM(Atom, Wparamh), 0);
}
LRESULT CMainDlg::OnBnClickedParentsendmsg(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	TransferMessage(_T("Module Msg"));
	return 0;
}
