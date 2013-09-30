
// WinDlgDllTestDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "WinDlgDllTest.h"
#include "WinDlgDllTestDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
namespace TMFlagH
{
	enum Enum{
		TMFH_0 = 0x0000,
		TMFH_1 = 0x0001,
		TMFH_2 = 0x0002,
		TMFH_3 = 0x0003,
		TMFH_4 = 0x0004,
		TMFH_5 = 0x0005,
		TMFH_6 = 0x0006,
		TMFH_7 = 0x0007,
		TMFH_8 = 0x0008,
		TMFH_9 = 0x0009,
		TMFH_A = 0x000A,
		TMFH_B = 0x000B,
		TMFH_C = 0x000C
	};
}
//
#define WM_IPCATOM WM_APP + 0xB
//
#define WM_DLLAPPUSER WM_APP + 0x1
//
#define WM_AQDEVICEEVENTMSG WM_APP + 0x14
//
#define MAX_COMMANDDATA 2048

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


//출력 카운트
UINT CWinDlgDllTestDlg::logcount=0;

CWinDlgDllTestDlg::CWinDlgDllTestDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWinDlgDllTestDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CWinDlgDllTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
	DDX_Control(pDX, IDC_TAGDATASTRING, m_TagData);
}

BEGIN_MESSAGE_MAP(CWinDlgDllTestDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//프로세서 간 통신
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	//NFC Event Msg
	ON_MESSAGE(WM_AQDEVICEEVENTMSG, OnNfcEventMessage)
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_CARDWRITE, &CWinDlgDllTestDlg::OnBnClickedCardwrite)
	ON_BN_CLICKED(IDC_AQSERIAL, &CWinDlgDllTestDlg::OnBnClickedAqserial)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_MODETEST, &CWinDlgDllTestDlg::OnBnClickedModetest)
	ON_BN_CLICKED(IDC_SOFTRESET, &CWinDlgDllTestDlg::OnBnClickedSoftreset)
	ON_WM_COPYDATA()
	ON_BN_CLICKED(IDC_DATAINQUIRY, &CWinDlgDllTestDlg::OnBnClickedDatainquiry)
	ON_BN_CLICKED(IDC_BALANCEINQUIRY, &CWinDlgDllTestDlg::OnBnClickedBalanceinquiry)
END_MESSAGE_MAP()


// CWinDlgDllTestDlg 메시지 처리기

BOOL CWinDlgDllTestDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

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

	BOOL b = AQWinMoudle.initAQModuleCmd(m_hWnd, _T("WinDlgDll.dll"), _T(""));

	strMaxData = _T("");
	strSettingLength = 0;
	bTestMode=FALSE;
	Testtype=TESTTYPE::TEST_READERMODE;
	bPollingStopOk=TRUE;

	m_TagData.SetWindowText(_T("F0F1F2F3F4F5F6F7F8F9FAFBFCFDFEFF"));
	//m_DataPrint.SetWindowPos(NULL, 0, 1680, 1080, 200, SWP_SHOWWINDOW);

	// 리소스에 추가된 bitmap 파일 로딩 
	//m_hBitmap = LoadBitmap(AfxGetApp()->m_hInstance, MAKEINTRESOURCE(IDB_BITMAP1)); 
	// 비트맵 개체에서 비트맵 헤더를 구한다. (이미지 사이즈 얻기위해)
	//GetObject(m_hBitmap, sizeof(BITMAP), &m_bBit); 
	// Dialog 위치및 크기 변경 ( full screen 만들기 위해 )
	//SetWindowPos(NULL, 0, 0, m_bBit.bmWidth, m_bBit.bmHeight, SWP_NOZORDER);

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
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트
		// 스크린과 호환되는 DC생성.
		HDC hMemDC = CreateCompatibleDC(dc);
		// 호환DC에 비트맵을 선정.
		SelectObject(hMemDC, m_hBitmap);
		// 메모리 DC에서 스크린 DC로 이미지 복사
		BitBlt(dc, 0, 0, m_bBit.bmWidth, m_bBit.bmHeight, hMemDC, 0, 0, SRCCOPY);
		// 메모리 DC삭제
		DeleteDC(hMemDC);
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
	AQWinMoudle.Release();
	if(bTestMode)
	{
		KillTimer(1); bTestMode=FALSE;
	}
	CDialog::OnClose();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CWinDlgDllTestDlg::OnIpcAtomMessage(WPARAM wParam, LPARAM lParam)
{
	switch (HIWORD(wParam))
	{
	case TMFlagH::TMFH_A:
		{
			TCHAR vc_b[MAX_COMMANDDATA]; 
			memset(vc_b, 0, MAX_COMMANDDATA);
			UINT u = GlobalGetAtomName((ATOM)LOWORD(wParam), vc_b, MAX_COMMANDDATA);

			CString str;
			str.Format(_T("%08X : %s"), logcount++, (char*)vc_b);
			AddListboxString(str);
		}break;
	case TMFlagH::TMFH_C:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);

			CString str;
			str.Format(_T("%08X : %s"), logcount++, (char*)vc_b);
			AddListboxString(str);
		}break;
	}
	return S_OK;
}
void CWinDlgDllTestDlg::AddListboxString(CString str)
{
	//Listbox 스크롤 길이 계산을 위한 값
	if(strSettingLength < str.GetLength())
	{
		strMaxData = str;
	}
	//Listbox에 추가
	m_DataPrint.AddString(str);
	//스크롤 길이 설정
	SetListBoxHorizonalScroll();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CWinDlgDllTestDlg::OnNfcEventMessage(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case NfcJusticeEventMsg::nfc_open:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("nfc_open"));
			AddListboxString(str);
			OnBnClickedAqserial();
		}break;
	case NfcJusticeEventMsg::nfc_close:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("nfc_close"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::nfc_stop:
		{
			bPollingStopOk=TRUE;
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("nfc_stop"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::nfc_openfail:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("nfc_openfail"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::card_mode:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("card_mode"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::card_transfer:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("card_transfer"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::p2p_modeclient:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("p2p_modeclient"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::firm_start:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("firm_start"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::firm_run:
		{
			CString str;
			str.Format(_T("%08X : %s, Upload :%d%%"), logcount++, _T("firm_run"), (UINT)lParam);
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::firm_stop:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("firm_stop"));
			AddListboxString(str);
		}break;
	case NfcJusticeEventMsg::firm_ready:
		{
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("firm_ready"));
			AddListboxString(str);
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
	AQWinMoudle.Release();
	if(bTestMode)
	{
		KillTimer(1); bTestMode=FALSE;
	}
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

void CWinDlgDllTestDlg::OnBnClickedCardwrite()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString str;
	m_TagData.GetWindowText(str);
	AQWinMoudle.NFCTagWrite(0, str, 1);
}

void CWinDlgDllTestDlg::OnBnClickedAqserial()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	char serial[MAX_PATH];
	int seriallen = MAX_PATH;
	AQWinMoudle.GetAQSerial(serial, seriallen);
	AddListboxString(serial);
}
void CWinDlgDllTestDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case TIMERID::TIMER_TESTLOOP:
		{
			if(bPollingStopOk)
			{
				switch(Testtype)
				{
					//reader mode
				case TESTTYPE::TEST_READERMODE:
					{
						AQWinMoudle.NFCTagRead(NfcModeType::NfcModeType_ReaderA);
						Testtype=TESTTYPE::TEST_P2PCLIENTMODE;
					}
					break;
					//p2p client mode
				case TESTTYPE::TEST_P2PCLIENTMODE:
					{
						AQWinMoudle.NFCTagWrite(NfcModeType::NfcModeType_P2PWrite, _T("F0F1F2F3F4F5F6F7F8F9FAFBFCFDFEFF"),1);
						Testtype=TESTTYPE::TEST_CARDMODE;
					}
					break;
					// p2p server mode
				case TESTTYPE::TEST_P2PSERVERMODE:
					{
						AQWinMoudle.NFCTagRead(NfcModeType::NfcModeType_P2PServer);
						Testtype=TESTTYPE::TEST_CARDMODE;
					}
					break;
					//card mode
				case TESTTYPE::TEST_CARDMODE:
					{
						AQWinMoudle.NFCTagWrite(NfcModeType::NfcModeType_Card, _T("B0B1B2B3B4B5B6B7B8B9BABBBCBDBEBF"),1);
						Testtype=TESTTYPE::TEST_READERMODE;
					}
					break;
				}
			}
			SetTimer(TIMERID::TIMER_POLLINGSTOP, 10000, NULL);
			bPollingStopOk = FALSE;
		}break;
	case TIMERID::TIMER_POLLINGSTOP:
		{
			AQWinMoudle.PollingStop(0);
			KillTimer(TIMERID::TIMER_POLLINGSTOP);
		}break;
	case TIMERID::TIMER_INITCOMPONENT:
		{
			BOOL b = AQWinMoudle.initAQModuleCmd(m_hWnd, _T("WinDlgDll.dll"), _T(""));
			bTestMode=FALSE;
			Testtype=TESTTYPE::TEST_READERMODE;
			CString str;
			str.Format(_T("%08X : %s"), logcount++, _T("AQ Component Load"));
			AddListboxString(str);
		}break;
	}
	CDialog::OnTimer(nIDEvent);
}

void CWinDlgDllTestDlg::OnBnClickedModetest()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(bTestMode)
	{
		KillTimer(TIMERID::TIMER_TESTLOOP); bTestMode=FALSE;
		CString str;
		str.Format(_T("%08X : %s"), logcount++, _T("Mode Test Kill Timer"));
		AddListboxString(str);
	}
	else
	{
		SetTimer(TIMERID::TIMER_TESTLOOP, 20000, NULL); bTestMode=TRUE;
		CString str;
		str.Format(_T("%08X : %s"), logcount++, _T("Mode Test Set Timer"));
		AddListboxString(str);
	}
}

void CWinDlgDllTestDlg::OnBnClickedSoftreset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQWinMoudle.Release();
	SetTimer(TIMERID::TIMER_INITCOMPONENT, 3000, NULL);
	CString str;
	str.Format(_T("%08X : %s"), logcount++, _T("AQ Component Free"));
	AddListboxString(str);
}

BOOL CWinDlgDllTestDlg::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	DWORD code = pCopyDataStruct->dwData;
	DWORD cbData = pCopyDataStruct->cbData;
	if((code&TrafficCard::nonecard)==TrafficCard::nonecard)
	{
		switch(code)
		{
		case TrafficCard::tmomey_data:
			{
				CString str;
				str.Format(_T("%08X : %s"), logcount++, CTypeChangHelp::byteToHexbyteValue((byte*)pCopyDataStruct->lpData, cbData));
				AddListboxString(str);
			}break;
		case TrafficCard::tmomey_balance:
			{
				CString str;
				str.Format(_T("%08X : %s"), logcount++, CTypeChangHelp::byteToHexbyteValue((byte*)pCopyDataStruct->lpData, cbData));
				AddListboxString(str);
			}break;
		case TrafficCard::tmomey_dataparser:
			{
				char vc_b[MAX_COMMANDDATA]={0,}; 
				memcpy(&vc_b[0], pCopyDataStruct->lpData, cbData);
				CString str;
				str.Format(_T("%08X : %s"), logcount++, vc_b);
				AddListboxString(str);
			}break;
		case TrafficCard::tmomey_balanceparser:
			{
				char vc_b[MAX_COMMANDDATA]={0,}; 
				memcpy(&vc_b[0], pCopyDataStruct->lpData, cbData);
				CString str;
				str.Format(_T("%08X : %s"), logcount++, vc_b);
				AddListboxString(str);
			}break;
		case TrafficCard::tmomey_combiMifare:
			{
				CString str;
				str.Format(_T("%08X : %s"), logcount++, _T("Mifare type card"));
				AddListboxString(str);
			}break;
		case TrafficCard::tmomey_nottmoneycard:
			{
				CString str;
				str.Format(_T("%08X : %s"), logcount++, _T("not T-Momey card"));
				AddListboxString(str);
			}break;
		case TrafficCard::nonecard:
			{
				CString str;
				str.Format(_T("%08X : %s"), logcount++, _T("card read error"));
				AddListboxString(str);
			}break;
		case TrafficCard::end:
			{
				CString str;
				str.Format(_T("%08X : %s"), logcount++, _T("inquiry end"));
				AddListboxString(str);
			}break;
		}
	}
	return CDialog::OnCopyData(pWnd, pCopyDataStruct);
}

void CWinDlgDllTestDlg::OnBnClickedDatainquiry()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQWinMoudle.TrafficCardService(TrafficCard::tmomey_dataparser);
}

void CWinDlgDllTestDlg::OnBnClickedBalanceinquiry()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQWinMoudle.TrafficCardService(TrafficCard::tmomey_balanceparser);
}
