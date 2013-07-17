
// AQNFCNdefTestDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "AQNFCNdefTest.h"
#include "AQNFCNdefTestDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAQNFCNdefTestDlg 대화 상자

//
#define WM_IPCATOM WM_APP + 12
#define BUFFSIZE_1024 1024

CAQNFCNdefTestDlg::CAQNFCNdefTestDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAQNFCNdefTestDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CAQNFCNdefTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
}

BEGIN_MESSAGE_MAP(CAQNFCNdefTestDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	//프로세서 간 통신
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	ON_BN_CLICKED(IDC_CLEAR, &CAQNFCNdefTestDlg::OnBnClickedClear)
END_MESSAGE_MAP()


// CAQNFCNdefTestDlg 메시지 처리기

BOOL CAQNFCNdefTestDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.

	SetWindowText(_T("AQNFCNdefTest"));
	//윈도우 네임 보냄
	AtomSendMessage(_T("AQNFCReaderProcess.exe"), _T("AQNFCNdefTest"), 3);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CAQNFCNdefTestDlg::OnPaint()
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
HCURSOR CAQNFCNdefTestDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQNFCNdefTestDlg::AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag)
{

	HWND tohwnd=::FindWindow(NULL, win);
	if(tohwnd)
	{
		ATOM Atom = GlobalAddAtom(senddata);
		if(Atom)
		{
			::SendMessage(tohwnd, WM_IPCATOM, MAKEWPARAM(Atom, flag), 0);
			GlobalDeleteAtom(Atom);
			m_DataPrint.AddString(_T("Window Name 전송완료"));
		}
	}
}
LRESULT CAQNFCNdefTestDlg::OnIpcAtomMessage(WPARAM wParam, LPARAM lParam)
{
	switch (HIWORD(wParam))
	{
	case 4:
		{
			TCHAR buf[BUFFSIZE_1024];
			memset(buf, 0, BUFFSIZE_1024);
			UINT u = GlobalGetAtomName((ATOM)wParam, buf, BUFFSIZE_1024);
			m_DataPrint.AddString(buf);
			m_DataPrint.SetCurSel(m_DataPrint.GetCount()-1);
		}break;
	}
	return S_OK;
}
void CAQNFCNdefTestDlg::OnBnClickedClear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_DataPrint.ResetContent();
}
