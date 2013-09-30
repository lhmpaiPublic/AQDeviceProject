
// WinDlgDllTestDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "WinDlgDllTest.h"
#include "WinDlgDllTestDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
namespace AgentMessage
{
	enum Enum{
		Revice_0 = 0x40000001,
		Revice_1 = 0x40000002,
		send_0 = 0x40000001,
		send_1 = 0x40000002
	};
}
//
#define WM_IPCATOM WM_APP + 11
//
#define MAX_COMMANDDATA 1024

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


// CWinDlgDllTestDlg 대화 상자




CWinDlgDllTestDlg::CWinDlgDllTestDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWinDlgDllTestDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CWinDlgDllTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
}

BEGIN_MESSAGE_MAP(CWinDlgDllTestDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//프로세서 간 통신
	ON_MESSAGE(WM_IPCATOM, OnAppIPCMessage)
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_IPCSEND, &CWinDlgDllTestDlg::OnBnClickedIpcsend)
	ON_WM_COPYDATA()
END_MESSAGE_MAP()


// CWinDlgDllTestDlg 메시지 처리기

BOOL CWinDlgDllTestDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetWindowText(_T("AQ Agent"));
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

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	//SetWindowPos(NULL, 0, 0, 1080, 1920, SWP_SHOWWINDOW);

	strMaxData = _T("");
	strSettingLength = 0;

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CWinDlgDllTestDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CWinDlgDllTestDlg::OnPaint()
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
HCURSOR CWinDlgDllTestDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CWinDlgDllTestDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CDialog::OnClose();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
byte sendN[] = {0x1D, 0xDC, 0x58, 0x7E, 0x7E, 0x80, 0x61, 0xF1, 0x04, 0xAE, 0x57, 0x02, 0xF2, 0xDE, 0x08, 0x96};
LRESULT CWinDlgDllTestDlg::OnAppIPCMessage(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case AgentMessage::Revice_0:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			m_DataPrint.AddString(_T("==reciveData=="));
			CString str = CTypeChangHelp::byteToHexbyteValue(vc_b, len);

			//Listbox 스크롤 길이 계산을 위한 값
			if(strSettingLength < str.GetLength())
			{
				strMaxData = str;
			}
			//Listbox에 추가
			m_DataPrint.AddString(str);
			//스크롤 길이 설정
			SetListBoxHorizonalScroll();
			//GAFileStream::DebugWriteFile(str+_T("\r\n"));

			HWND tohwnd=::FindWindow(NULL, _T("KTNFCMain"));
			if(!tohwnd)
			{
				return S_OK;
			}

			byte sendd[MAX_COMMANDDATA];
			memset(sendd, NULL, MAX_COMMANDDATA);
			COPYDATASTRUCT MyCDS;
			MyCDS.dwData=AgentMessage::Revice_1;
			MyCDS.cbData = 16;
			memcpy(&sendd[0], sendN, 16);
			MyCDS.lpData = &sendd[0];

			m_DataPrint.AddString(_T("==SendData=="));
			str = CTypeChangHelp::byteToHexbyteValue(sendd, MyCDS.cbData);

			//Listbox 스크롤 길이 계산을 위한 값
			if(strSettingLength < str.GetLength())
			{
				strMaxData = str;
			}
			//Listbox에 추가
			m_DataPrint.AddString(str);
			//스크롤 길이 설정
			SetListBoxHorizonalScroll();

			::SendMessage(tohwnd, WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);

		}break;
	case AgentMessage::Revice_1:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			m_DataPrint.AddString(_T("==reciveData=="));
			CString str = CTypeChangHelp::byteToHexbyteValue(vc_b, len);

			//Listbox 스크롤 길이 계산을 위한 값
			if(strSettingLength < str.GetLength())
			{
				strMaxData = str;
			}
			//Listbox에 추가
			m_DataPrint.AddString(str);
			//스크롤 길이 설정
			SetListBoxHorizonalScroll();

		}break;
	}
	return S_OK;
}
void CWinDlgDllTestDlg::SetListBoxHorizonalScroll()
{
	int listitemlen = m_DataPrint.GetCount();
	if(strMaxData.GetLength())
	{
		strSettingLength = strMaxData.GetLength();
		int nMaxLength = m_DataPrint.GetDC()->GetTextExtent(strMaxData).cx;
		strMaxData = _T("");
		m_DataPrint.SetHorizontalExtent(nMaxLength);
	}
	m_DataPrint.SetCurSel(listitemlen-1);
}
void CWinDlgDllTestDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CDialog::OnOK();
}


BOOL CWinDlgDllTestDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if(pMsg->message==WM_KEYDOWN)
	{
		switch(pMsg->wParam)
		{
		case VK_SPACE:
			{
				PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK)); 		return TRUE;
			}break;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CWinDlgDllTestDlg::OnBnClickedIpcsend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	HWND tohwnd=::FindWindow(NULL, _T("KTNFCMain"));
	if(!tohwnd)
	{
		return;
	}

	CString sendStr = _T("sendMessage?");

	byte vc_b[MAX_COMMANDDATA];
	memset(vc_b, NULL, MAX_COMMANDDATA);
	COPYDATASTRUCT MyCDS;
	MyCDS.dwData=AgentMessage::Revice_0;
	MyCDS.cbData = 0;
	MyCDS.lpData = &vc_b[0];

	::SendMessage(tohwnd, WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);

	m_DataPrint.AddString(_T("==Sam License Send=="));
	//스크롤 길이 설정
	SetListBoxHorizonalScroll();
}

BOOL CWinDlgDllTestDlg::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	DWORD code = pCopyDataStruct->dwData;
	DWORD cbData = pCopyDataStruct->cbData;

	byte* vc_b;
	vc_b = new byte[cbData+5];
	memset(&vc_b[0], NULL, cbData+5);
	memcpy(&vc_b[0], &cbData, 4);
	memcpy(&vc_b[4], pCopyDataStruct->lpData, cbData);

	PostMessage(WM_IPCATOM, code, (LPARAM)vc_b);
	return CDialog::OnCopyData(pWnd, pCopyDataStruct);
}
