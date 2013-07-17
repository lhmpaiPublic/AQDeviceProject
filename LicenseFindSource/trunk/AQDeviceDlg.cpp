
// AQDeviceDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "AQDevice.h"
#include "AQDeviceDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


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


// CAQDeviceDlg 대화 상자




CAQDeviceDlg::CAQDeviceDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAQDeviceDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CAQDeviceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_POLLINGTYPE, m_PollingType);
	DDX_Control(pDX, IDC_COMBO_POLLINGREADERKIND, m_PollingReaderKind);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
}

BEGIN_MESSAGE_MAP(CAQDeviceDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUT_POLLINGSTART, &CAQDeviceDlg::OnBnClickedButPollingstart)
	ON_BN_CLICKED(IDC_BUT_POLLINGSTOP, &CAQDeviceDlg::OnBnClickedButPollingstop)
	ON_BN_CLICKED(IDC_BUT_NDEFDATAWRITE, &CAQDeviceDlg::OnBnClickedButNdefdatawrite)
	ON_BN_CLICKED(IDC_BUT_SAMCOUNT, &CAQDeviceDlg::OnBnClickedButSamcount)
END_MESSAGE_MAP()


// CAQDeviceDlg 메시지 처리기

BOOL CAQDeviceDlg::OnInitDialog()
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
	if(AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll.dll")))
		bAQStart = AQDevice.AQNFCManager(this);

	switch(bAQStart)
	{
	case Any_Ok:
		{
			m_DataPrint.AddString(_T("NFC Ok"));
		}
		break;
	case Any_E_NotNfcOpen:
		{
			m_DataPrint.AddString(_T("NFC Open Error"));
		}
		break;
	case Any_E_NotSerialPort:
		{
			m_DataPrint.AddString(_T("Serial Potr Error"));
		}
		break;
	case Any_E_NotLoadLib:
		{
			m_DataPrint.AddString(_T("DLL Load Error"));
		}
		break;
	}

	m_PollingType.SetItemHeight(-1,25);
	m_PollingType.AddString("Reader Mode");
	m_PollingType.AddString("P2p Mode");
	m_PollingType.AddString("Card Mode");
	m_PollingType.SetCurSel(0);

	m_PollingReaderKind.SetItemHeight(-1,25);
	m_PollingReaderKind.AddString("Reader_TypeA");
	m_PollingReaderKind.AddString("Reader_TypeB");
	m_PollingReaderKind.AddString("Reader_Felica212");
	m_PollingReaderKind.AddString("Reader_Felica424");
	m_PollingReaderKind.AddString("Reader_Iso15693");
	m_PollingReaderKind.SetCurSel(0);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CAQDeviceDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CAQDeviceDlg::OnPaint()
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
HCURSOR CAQDeviceDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CAQDeviceDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bAQStart==Any_Ok)
		AQDevice.AQNFCDestroy();
}

DWORD WINAPI CAQDeviceDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind readkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CAQDeviceDlg::ReaderEventMessage(AQEventReaderKind readkind, byte* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case TargetDiscovered:
		{
			m_DataPrint.AddString(_T("Card Detect"));
			ReaderModeDiscovered targettype = (ReaderModeDiscovered)eventdata[0];
			switch(targettype)
			{
			case TypeA:
				{
				}break;
			case MifareEtcTag:
				{
				}break;
			case Mifare1k4k:
				{
										
				}break;
			case TypeB:
				{

				}break;
			case Felica:
				{
					
				}break;
			case Iso15693:
				{
					
				}break;
			}
		}break;
	case TargetEventLost:
		{
			m_DataPrint.AddString(_T("Card Lost"));
		}break;
	}
	return 0;
}
DWORD WINAPI CAQDeviceDlg::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CAQDeviceDlg::P2pEventMessage(AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen)
{
	switch(p2pkind)
	{
	case NfcActivated:
		{
			m_DataPrint.AddString(_T("NfcActivated"));
		}break;
	case NfcDeactivated:
		{
			m_DataPrint.AddString(_T("NfcDeactivated"));
		}break;
	case NfcReciveData:
		{
			m_DataPrint.AddString(_T("P2p Data Recive"));
		}break;
	case NfcNppData:
		{
			m_DataPrint.AddString(_T("NfcNppData Mode"));
		}break;
	case Llcp_Activated:
		{
			m_DataPrint.AddString(_T("P2p Card Detect"));
		}break;
	case Llcp_DeActivated:
		{
			m_DataPrint.AddString(_T("P2p Card Lost"));
		}break;
	}
	return 0;
}
DWORD WINAPI CAQDeviceDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind cardkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
int countsam = 0;
DWORD  CAQDeviceDlg::CardEventMessage(AQEventCardKind cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case FieldOn:
		{
			m_DataPrint.AddString(_T("Card Detect"));
		}break;
	case CardDeactivated:
		{
			m_DataPrint.AddString(_T("CardDeactivated"));
		}break;
	case CardActivated:
		{
			m_DataPrint.AddString(_T("CardActivated"));
		}break;
	case FieldOff:
		{
			m_DataPrint.AddString(_T("Card Lost"));
		}break;
	case Transaction:
		{
			m_DataPrint.AddString(_T("Card data Transfer Complet"));
		}break;
	}
	return 0;
}
void CAQDeviceDlg::OnBnClickedButPollingstart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(bAQStart!=Any_Ok)
		return;
	switch(m_PollingType.GetCurSel())
	{
		//card mode
	case 0:
		{
			//Call back Function Setting
			if(AQDevice.SetNFCCardMode(CardEventFunc)==Any_Ok)
			{
				m_DataPrint.AddString(_T("Card Mode Start Ok"));
				//Card Mode Ok
				////Ndef data Write kind Function
				//AQDevice.NDEFDataWrite;
			}
		}
		break;
		//p2p mode
	case 1:
		{
			//Call back Function Setting
			if(AQDevice.SetNFCP2PMode(P2pEventFunc)==Any_Ok)
			{
				m_DataPrint.AddString(_T("P2p Mode Start Ok"));
				////P2p Receive Call back Func NfcReciveData
				//AQDevice.NPPServer;
				////P2p Send 
				//AQDevice.NPPClient;
			}
		}
		break;
	case 2:
		{
			//Call back Function Setting
			AQPollingReaderType ReaderType;
			switch(m_PollingReaderKind.GetCurSel())
			{
			case 0: ReaderType = Reader_TypeA;
				break;
			case 1: ReaderType = Reader_TypeB;
				break;
			case 2: ReaderType = Reader_Felica212;
				break;
			case 3: ReaderType = Reader_Felica424;
				break;
			case 4: ReaderType = Reader_Iso15693;
				break;
			}
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, ReaderType)==Any_Ok)
			{
				m_DataPrint.AddString(_T("Reader Mode Start Ok"));
			}
		}
		break;
	}
	
}

void CAQDeviceDlg::OnBnClickedButPollingstop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQDevice.PollingStop();
	m_DataPrint.AddString(_T("Mode Stop"));
}

void CAQDeviceDlg::OnBnClickedButNdefdatawrite()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString googleuri = "http://www.google.co.kr";
	//AQDevice.NDEFDataWrite((byte*)googleuri.GetBuffer(), googleuri.GetLength());
	AQErrorCode error = AQDevice.ActiveUriDataWrite(header_full, (byte*)googleuri.GetBuffer() , googleuri.GetLength());
	switch(error)
	{
	case Any_Ok:m_DataPrint.AddString(_T("write ok"));
		break;
	case Any_E_SamCount:m_DataPrint.AddString(_T("Sam Count!!"));
		break;
	case Any_E_SamExpired:m_DataPrint.AddString(_T("Sam Expired!!"));
		break;
	case Any_E_SamLicense:m_DataPrint.AddString(_T("Sam License!!"));
		break;
	case Any_E_SamInvalid:m_DataPrint.AddString(_T("Sam Invalid!!"));
		break;
	case Any_E_SamEmpty:m_DataPrint.AddString(_T("Sam Empty!!"));
		break;
	case Any_E_SamInvalidLicense:m_DataPrint.AddString(_T("Sam License Invalid!!"));
		break;
	}
}
void CAQDeviceDlg::OnBnClickedButSamcount()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int samcount=0;
	AQErrorCode error = AQDevice.GetSamCount(1, samcount);
	if(error==Any_Ok)
	{
		CString str;
		str.Format("SAM Count : %d", samcount);
		m_DataPrint.AddString(str);
	}
	else
	{
		m_DataPrint.AddString(_T("Sam Card Read Error"));
	}
}
