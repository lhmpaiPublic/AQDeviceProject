
// SpyProcessDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "SpyProcess.h"
#include "SpyProcessDlg.h"
#include <TlHelp32.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
//스래드 루프 타임
#define THREAD_LOOPTIME 1000

#define EXEDELAYTIME 20

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CSpyProcessDlg 대화 상자




CSpyProcessDlg::CSpyProcessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSpyProcessDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CSpyProcessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROCESSNAME, m_ProecssName);
	DDX_Control(pDX, IDC_PROCEPATH, m_ProcPath);
}

BEGIN_MESSAGE_MAP(CSpyProcessDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE( WM_PROCESSCALL, OnProcessCallMessage)  // 삽입된 부분 
	//}}AFX_MSG_MAP
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_SPYSTART, &CSpyProcessDlg::OnBnClickedSpystart)
	ON_BN_CLICKED(IDC_SPYEND, &CSpyProcessDlg::OnBnClickedSpyend)
END_MESSAGE_MAP()


// CSpyProcessDlg 메시지 처리기

BOOL CSpyProcessDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	SetWindowText(_T("APPSPY"));

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	bProcExecute = FALSE;
	bPostMessage = FALSE;
	execute = _T("cjshow.exe");
	DWORD  nBufferLength = 0 ;
	TCHAR lpBuffer[MAX_PATH] = {0,} ;
	memset(&lpBuffer[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &lpBuffer[0], MAX_PATH);
	TCHAR* point = _tcsrchr(&lpBuffer[0], '\\');
	*point ='\0';
	exepath = lpBuffer;
	
	m_ProecssName.SetWindowText(execute);
	m_ProcPath.SetWindowText(exepath);

	if(bProcExecute==FALSE)
	{
		memset(&m_hThread, 0, sizeof(GThread::GThreadMember));
		GThread::Creat(&m_hThread, (LPTHREAD_START_ROUTINE)ThreadProcess, (LPVOID)this, THREAD_PRIORITY_NORMAL);
	}

	int iX  = GetSystemMetrics(SM_CXSCREEN);
	int iY  = GetSystemMetrics(SM_CYSCREEN);

	CRect rc;
	GetWindowRect(&rc);
	CSize WinSize = rc.Size();
	SetWindowPos(NULL,iX - WinSize.cx ,iY - WinSize.cy, WinSize.cx , WinSize.cy ,SWP_SHOWWINDOW);
	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}
void CSpyProcessDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CSpyProcessDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CSpyProcessDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

BOOL CSpyProcessDlg::FindProcess()
{
	BOOL b = TRUE;
	CString strTask = execute;
	BOOL bContinue = TRUE;
	int nProecExe = 0;
	DWORD dwPriorityClass;
	HANDLE hProcess=NULL; 
	PROCESSENTRY32 pe32;
	HANDLE hSnapshot = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, 0);
	while (bContinue)
	{
		if (hSnapshot == INVALID_HANDLE_VALUE) 
		{
			Sleep(1000);	continue; 
		}
		pe32.dwSize = sizeof( pe32 );
		if( Process32First( hSnapshot, &pe32))
		{
			bContinue=FALSE;
			do
			{
				hProcess = NULL;
				hProcess = OpenProcess (PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID); 
				dwPriorityClass = GetPriorityClass (hProcess); 

				CString Temp = pe32.szExeFile; 
				Temp.MakeUpper(); 
				strTask.MakeUpper();
				if (hProcess && Temp == strTask) 
				{                
					break; 
				} 
				CloseHandle (hProcess); 
				hProcess=NULL;
				// pe32.szExeFile에 프로세스 이름이 들어있습니다.
			} while ( Process32Next( hSnapshot, &pe32));
		}
	}
	if(hSnapshot)
		CloseHandle(hSnapshot);
	if(hProcess)
	{
		DWORD dwExitCode = WaitForSingleObject(hProcess, INFINITE);
		CloseHandle(hProcess);
	}
	bProcExecute = FALSE;
	if(bPostMessage==FALSE)
	{
		bPostMessage=TRUE;
		PostMessage(WM_PROCESSCALL);
	}
	return b;
}
//--------------------------------------------------------------
//|
//|실행파일을 실행 시키고, bExitCode 코드 FALSE 면 실행시키고 빠져나가고, TRUE이면 종료할 때까지 기다린다
//|
//---------------------------------------------------------------
BOOL CSpyProcessDlg::ActiveExe(LPCTSTR ex)
{
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	DWORD nowTime = dateTime.GetMinute()*60;
	nowTime += dateTime.GetSecond();
	DWORD beforeTime = execallTime.GetMinute()*60;
	beforeTime += execallTime.GetSecond();
	if(dateTime.GetHour()==execallTime.GetHour() && nowTime < beforeTime + EXEDELAYTIME)
	{
		return FALSE;
	}
	execallTime = dateTime;
	PROCESS_INFORMATION pi;
	STARTUPINFO siStartupInfo; 
	memset(&siStartupInfo, 0, sizeof(STARTUPINFO));
	memset(&pi, 0, sizeof(PROCESS_INFORMATION));
	siStartupInfo.cb = sizeof(siStartupInfo);
	DWORD dwCreationFlags = 0;
	BOOL b=CreateProcess(ex, _T(""), NULL, NULL, FALSE, dwCreationFlags, NULL,NULL, &siStartupInfo, &pi);
	if(b) 
	{
		DWORD dwExitCode = WaitForSingleObject(pi.hProcess, 1000);
		bProcExecute=TRUE;
		if(pi.hProcess)
			CloseHandle( pi.hProcess );
		if(pi.hThread)
			CloseHandle( pi.hThread );
		return TRUE;
	}			
	return FALSE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
unsigned int __stdcall CSpyProcessDlg::ThreadProcess(void* lpArg)
{
	CSpyProcessDlg* dlg = (CSpyProcessDlg*)lpArg;
	GThread::GThreadMember th = dlg->m_hThread;
	while (GThread::IsRunning(th) && GThread::WaitForThread(th, THREAD_LOOPTIME)==false)
	{
		dlg->FindProcess();
	}
	GEvent::SetEvent(th.m_hCloseEvent);
	return 0;
}
void CSpyProcessDlg::OnDestroy()
{
	CDialog::OnDestroy();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bProcExecute==TRUE)
	{
		GThread::Release(&m_hThread);
	}
}
LRESULT CSpyProcessDlg::OnProcessCallMessage( WPARAM wParam, LPARAM lParam ) 
{ 
	ActiveExe(exepath+_T("\\")+execute);
	bPostMessage=FALSE;
	return S_OK;
} 


void CSpyProcessDlg::OnBnClickedSpystart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Tempexcute=_T("");
	CString Tempexpath=_T("");
	m_ProecssName.GetWindowText(Tempexcute);
	m_ProcPath.GetWindowText(Tempexpath);
	if(Tempexcute!=_T(""))
	{
		execute = Tempexcute;
	}
	if(Tempexpath!=_T(""))
	{
		exepath = Tempexpath;
	}
	if(bProcExecute==FALSE)
	{
		memset(&m_hThread, 0, sizeof(GThread::GThreadMember));
		GThread::Creat(&m_hThread, (LPTHREAD_START_ROUTINE)ThreadProcess, (LPVOID)this, THREAD_PRIORITY_NORMAL);
	}
}

void CSpyProcessDlg::OnBnClickedSpyend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(bProcExecute==TRUE)
	{
		GThread::Release(&m_hThread);
	}
}
