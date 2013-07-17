
// AQDeviceDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "AQDevice.h"
#include "AQDeviceDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//
#define WM_IPCATOM WM_APP + 11
//
//
// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.
#define MAX_COMMANDDATA 1024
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
	DDX_Control(pDX, IDC_EDIT1, m_tagstring);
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
END_MESSAGE_MAP()


// CAQDeviceDlg 메시지 처리기
byte Temp11[MAX_COMMANDDATA];
int Temp11len=MAX_COMMANDDATA;
TCHAR* UriNdefDataString = _T("URLN,http://www.naver.com,http://imyq.co.kr,http://www.google.co.kr");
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
// 
//	AQNDEFParser.initAQNFCParser(m_hWnd, _T("NFCParser.dll"));
	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	if(AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll.dll")))
		bAQStart = AQDevice.AQNFCManager(this);

	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
			m_DataPrint.AddString(_T("NFC Ok"));
		}
		break;
	case AQErrorCode::Any_E_NotNfcOpen:
		{
			m_DataPrint.AddString(_T("NFC Open Error"));
		}
		break;
	case AQErrorCode::Any_E_NotSerialPort:
		{
			m_DataPrint.AddString(_T("Serial Potr Error"));
		}
		break;
	case AQErrorCode::Any_E_NotLoadLib:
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

	m_tagstring.SetWindowText(_T("http://www.google.co.kr"));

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
	if(bAQStart==AQErrorCode::Any_Ok)
		AQDevice.AQNFCDestroy();
}

DWORD WINAPI CAQDeviceDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CAQDeviceDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			m_DataPrint.AddString(_T("Card Detect"));
			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
										
				}break;
			case ReaderModeDiscovered::TypeB:
				{

				}break;
			case ReaderModeDiscovered::Felica:
				{
					
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			m_DataPrint.AddString(_T("Card Lost"));
		}break;
	}
	return 0;
}
DWORD WINAPI CAQDeviceDlg::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CAQDeviceDlg::P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	switch(p2pkind)
	{
	case AQEventP2PKind::NfcActivated:
		{
			m_DataPrint.AddString(_T("NfcActivated"));
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			m_DataPrint.AddString(_T("NfcDeactivated"));
		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			m_DataPrint.AddString(_T("P2p Data Recive"));
		}break;
	case AQEventP2PKind::NfcNppData:
		{
			m_DataPrint.AddString(_T("NfcNppData Mode"));
		}break;
	case AQEventP2PKind::Llcp_Activated:
		{
			m_DataPrint.AddString(_T("P2p Card Detect"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			m_DataPrint.AddString(_T("P2p Card Lost"));
		}break;
	}
	return 0;
}
DWORD WINAPI CAQDeviceDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}

DWORD  CAQDeviceDlg::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case AQEventCardKind::FieldOn:
		{
			m_DataPrint.AddString(_T("Card Detect"));
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			m_DataPrint.AddString(_T("CardDeactivated"));
		}break;
	case AQEventCardKind::CardActivated:
		{
			m_DataPrint.AddString(_T("CardActivated"));
		}break;
	case AQEventCardKind::FieldOff:
		{
			m_DataPrint.AddString(_T("Card Lost"));
		}break;
	case AQEventCardKind::Transaction:
		{
			m_DataPrint.AddString(_T("Card data Transfer Complet"));
		}break;
	}
	return 0;
}
void CAQDeviceDlg::OnBnClickedButPollingstart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(bAQStart!=AQErrorCode::Any_Ok)
		return;
	switch(m_PollingType.GetCurSel())
	{
		//card mode
	case 0:
		{
			//Call back Function Setting
			if(AQDevice.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Hostcard)==AQErrorCode::Any_Ok)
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
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_424Kactive)==AQErrorCode::Any_Ok)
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
			AQPollingReaderType::Enum ReaderType;
			switch(m_PollingReaderKind.GetCurSel())
			{
			case 0: ReaderType = AQPollingReaderType::Reader_TypeA;
				break;
			case 1: ReaderType = AQPollingReaderType::Reader_TypeB;
				break;
			case 2: ReaderType = AQPollingReaderType::Reader_Felica212;
				break;
			case 3: ReaderType = AQPollingReaderType::Reader_Felica424;
				break;
			case 4: ReaderType = AQPollingReaderType::Reader_Iso15693;
				break;
			}
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, ReaderType)==AQErrorCode::Any_Ok)
			{
				m_DataPrint.AddString(_T("Reader Mode Start Ok"));
			}
		}
		break;
	}
	AQErrorCode::Enum error = AQDevice.CommandNFCData(UriNdefDataString, MAX_COMMANDDATA ,Temp11, Temp11len);
}

void CAQDeviceDlg::OnBnClickedButPollingstop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQDevice.PollingStop();
	m_DataPrint.AddString(_T("Mode Stop"));
}
void CAQDeviceDlg::OnBnClickedButNdefdatawrite()
{
	//AtomSendMessage(_T("AQNFCProcess.exe"), _T("MIMEAPP,aq-contents,music:psy"), 1);
	//AtomSendMessage(_T("AQNFCProcess.exe"), _T("GENURLN,aq-contents,music:psy,http://smartaq.com,http://www.naver.com,http://imyq.co.kr,http://www.google.co.kr"), 1);
	//AtomSendMessage(_T("AQNFCProcess.exe"), _T("URLN,http://smartaq.com,http://www.naver.com,http://imyq.co.kr,http://www.google.co.kr"), 1);
	//AtomSendMessage(_T("AQNFCProcess.exe"), _T("URLBASE,http://www.google.co.kr"), 1);
	//AtomSendMessage(_T("AQNFCProcess.exe"), _T("GEN,aq-contents,music:psy,http://market.android.com/details?id=kr.co.aqnfcapp"), 1);
	//AtomSendMessage(_T("AQNFCProcess.exe"), _T("SMARTPOSTER,Smart Poster,http://cs.nfc.olleh.com:9201/taginfo.do?type=html&tagid=20120206161511_618,urn:mcode:id:2730.6.25.1.58,kt.com:nfccode"), 1);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//AQErrorCode error = AQDevice.AQDeviceNFCData(_T("GEN,aq-contents,mp3:http://121.254.234.134/p/sk_planet/mp3/the_sea_kor.mp3,http://market.android.com/details?id=kr.co.aqnfcapp"), MAX_COMMANDDATA);
//	AQErrorCode error = AQDevice.AQDeviceNFCData(_T("URLN,http://www.naver.com,http://imyq.co.kr,http://www.google.co.kr"), MAX_COMMANDDATA);
	byte ParserTemp11[MAX_COMMANDDATA];
	int ParserTemp11len=MAX_COMMANDDATA;
	int pos = 0;
	int lenless = Temp11len;
	int temppos = 0;
	AQErrorCode::Enum er = AQDevice.NFCDataParser(&Temp11[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
	lenless -= temppos;
	pos = temppos;
	byte ParserTemp12[MAX_COMMANDDATA];
	int ParserTemp12len=MAX_COMMANDDATA;
	er = AQDevice.NFCDataParser(&Temp11[pos], lenless, temppos, ParserTemp12, ParserTemp12len);
	lenless -= temppos;
	pos += temppos;
	byte ParserTemp13[MAX_COMMANDDATA];
	int ParserTemp13len=MAX_COMMANDDATA;
	er = AQDevice.NFCDataParser(&Temp11[pos], lenless, temppos, ParserTemp13, ParserTemp13len);
	lenless -= temppos;
	if(er==AQErrorCode::Any_Ok)
	{
		//MessageBox(_T("write ok"));
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQDeviceDlg::AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag)
{

	HWND tohwnd=::FindWindow(NULL, win);
	if(tohwnd)
	{
		ATOM Atom = GlobalAddAtom(senddata);
		if(Atom)
		{
			::SendMessage(tohwnd, WM_IPCATOM, MAKEWPARAM(Atom, flag), 0);
			GlobalDeleteAtom(Atom);
		}
	}
}