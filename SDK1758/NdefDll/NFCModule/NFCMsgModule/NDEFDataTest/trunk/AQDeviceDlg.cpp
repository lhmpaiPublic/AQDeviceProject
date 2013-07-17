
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
	DDX_Control(pDX, IDC_COMBO_POLLINGSTARTKIND, m_PollingReaderKind);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
	DDX_Control(pDX, IDC_EDIT1, m_tagstring);
	DDX_Control(pDX, IDC_COMBO_FIRMWAREFILE, m_Firmwarefile);
	DDX_Control(pDX, IDC_COMBO_TAGNAME, m_TagName);
}

BEGIN_MESSAGE_MAP(CAQDeviceDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	//프로세서 간 통신
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUT_POLLINGSTART, &CAQDeviceDlg::OnBnClickedButPollingstart)
	ON_BN_CLICKED(IDC_BUT_POLLINGSTOP, &CAQDeviceDlg::OnBnClickedButPollingstop)
	ON_BN_CLICKED(IDC_BUT_NDEFDATAWRITE, &CAQDeviceDlg::OnBnClickedButNdefdatawrite)
	ON_CBN_SELCHANGE(IDC_COMBO_POLLINGTYPE, &CAQDeviceDlg::OnCbnSelchangeComboPollingtype)
	ON_BN_CLICKED(IDC_BUT_FWUPDATE, &CAQDeviceDlg::OnBnClickedButFwupdate)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUT_TIMER, &CAQDeviceDlg::OnBnClickedButTimer)
	ON_BN_CLICKED(IDC_BUT_Resetinit, &CAQDeviceDlg::OnBnClickedButResetinit)
	ON_BN_CLICKED(IDC_BUT_softreset, &CAQDeviceDlg::OnBnClickedButsoftreset)
	ON_CBN_SELCHANGE(IDC_COMBO_TAGNAME, &CAQDeviceDlg::OnCbnSelchangeComboTagname)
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

	//NFC 초기화 함수
	if(initAQNafcModeul())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
	}
	else
	{
		TransferMessage(_T("NfcStart FILED"));
	}

	m_PollingType.SetItemHeight(-1,20);
	m_PollingType.AddString("Reader Mode");
	m_PollingType.AddString("P2p Mode");
	m_PollingType.AddString("Card Mode");
	m_PollingType.SetCurSel(0);

	m_PollingReaderKind.SetItemHeight(-1,20);
	m_PollingReaderKind.AddString("Reader_TypeA");
	m_PollingReaderKind.AddString("Reader_TypeB");
	m_PollingReaderKind.AddString("Reader_Felica212");
	m_PollingReaderKind.AddString("Reader_Felica424");
	m_PollingReaderKind.AddString("Reader_Iso15693");
	m_PollingReaderKind.SetCurSel(0);

	vecFileStreamString FirmwareInfo;
	if(GAFileStream::CreateLineReadFile(_T("FirmwareData.txt"), FirmwareInfo)==TRUE)
	{
		m_Firmwarefile.SetItemHeight(-1,20);
		for (int i = 0; i < (int) FirmwareInfo.size(); i++)
		{
			m_Firmwarefile.AddString(FirmwareInfo[i]);
		}
		m_Firmwarefile.SetCurSel(0);
	}

	vecFileStreamString NfcTagInfo;
	if(GAFileStream::CreateLineReadFile(_T("NfcTagData.txt"), NfcTagInfo)==TRUE)
	{

		CString TagData=_T("");
		CString Tmpstr;
		m_tagstring.GetWindowText(Tmpstr);
		m_TagName.SetItemHeight(-1,20);
		for (int i = 0; i < (int) NfcTagInfo.size(); i++)
		{
			vector<CString> posToken;
			CTypeChangHelp::FirstTokenize(NfcTagInfo[i].GetBuffer(0), posToken);
			m_TagName.AddString(posToken[0]);
			if(i==0)
			{
				m_tagstring.SetWindowText(posToken[1]);
			}
		}
		m_TagName.SetCurSel(0);
	}

	strMaxData = _T("");
	strSettingLength = 0;
	P2pSettingValue = P2PSettingType::P2pset_None;
	NfcMode=AQNfcStartMode::Mode_None;
	//
	m_nTimer = TIMERID::TIMER_NULL;
	//
	bTimerSet = FALSE;
	//
	PollingType = 0;
	//EXE에서 상태 스트링 Log 출력 폴더
	GAFileStream::FolderMake(_T("EXEFileLogMessage"));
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
		AQDevice.Release();
	m_nTimer = TIMERID::TIMER_NULL;
	KillTimer(m_nTimer);
	bTimerSet = FALSE;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQDeviceDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CAQDeviceDlg::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case AQEventCardKind::FieldOn:
		{
			TransferMessage(_T("FieldOn(RF detect)"));
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			TransferMessage(_T("CardDeactivated"));
		}break;
	case AQEventCardKind::CardActivated:
		{
			TransferMessage(_T("CardActivated"));
		}break;
	case AQEventCardKind::FieldOff:
		{
			TransferMessage(_T("FieldOff(RF Lost)"));
		}break;
	case AQEventCardKind::Transaction:
		{
			TransferMessage(_T("Transaction(data transfer)"));
		}break;
	case AQEventCardKind::LicenseError:
		{
			TransferMessage(_T("LicenseError"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQDeviceDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CAQDeviceDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	AQErrorCode::Enum error;
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			TransferMessage(_T("TargetDiscovered(Taget detect)"));

			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
					TransferMessage(_T("TypeA"));
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					TransferMessage(_T("MifareEtcTag"));

					// 받은 데이터 길이
					byte RespData[MAX_COMMANDDATA];
					//받은 데이터 길이
					int Resplen=MAX_COMMANDDATA;
					memset(&RespData[0], NULL, MAX_COMMANDDATA);
					int datapos = 0;
					error = AQDevice.MIFARERead(0, 4, &RespData[datapos], Resplen);
					if(error!=AQErrorCode::Any_Ok)
					{
						break;
					}
					if(RespData[0] == 0x03)
					{
						datapos+=Resplen;
						int readlen = RespData[1]+3;
						for (int i = 8; ; i+=4)
						{
							error = AQDevice.MIFARERead(0, i, &RespData[datapos], Resplen);
							if(error!=AQErrorCode::Any_Ok)
							{
								break;
							}
							datapos+=Resplen;
							if(datapos > readlen)
								break;
						}
						if(error==AQErrorCode::Any_Ok)
						{
							UINT len = datapos;
							TransferMessage(&RespData[0], len, TMFlagL::TMFL_0, TMFlagH::TMFH_6);
						}
					}
					else
					{
						TransferMessage(_T("Not Mifare Format!!"));
					}
				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
					TransferMessage(_T("Mifare1k4k"));
				}break;
			case ReaderModeDiscovered::TypeB:
				{
					TransferMessage(_T("TypeB"));
				}break;
			case ReaderModeDiscovered::Felica:
				{
					TransferMessage(_T("Felica"));
				}break;
			case ReaderModeDiscovered::JewelTopaz:
				{
					TransferMessage(_T("JewelTopaz"));
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					TransferMessage(_T("JewelTopaz"));
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			TransferMessage(_T("TargetEventLost(Taget Lost)"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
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
			TransferMessage(_T("NfcActivated"));
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			TransferMessage(_T("NfcDeactivated"));
		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			TransferMessage(_T("NfcReciveData"));
		}break;
	case AQEventP2PKind::NfcNppData:
		{
			TransferMessage(_T("NfcNppData(Data Recive)"));

			if(eventdatalen>=0)
			{
				//길이 카피
				int ndeflen=0;
				byte bklen[4];

				//P2P Server 수신 데이터 길이
				bklen[3] =  eventdata[0];
				bklen[2] =  eventdata[1];
				bklen[1] =  eventdata[2];
				bklen[0] =  eventdata[3];
				memcpy(&ndeflen, bklen, 4);

				TransferMessage(&eventdata[4], ndeflen, TMFlagL::TMFL_0, TMFlagH::TMFH_5);
			}
		}break;
	case AQEventP2PKind::Llcp_Activated:
		{
			TransferMessage(_T("Llcp_Activated(Taget detect)"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			TransferMessage(_T("Llcp_DeActivated(Taget Lost)"), TMFlagL::TMFL_0, TMFlagH::TMFH_7);
		}break;
	}
	return 0;
}
DWORD WINAPI CAQDeviceDlg::FirmwareUpdateEventFunc(LPVOID lpThreadParameter, FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->FirmwareUpdateEventMessage(updatekind, eventdata, eventdatalen);
}
DWORD  CAQDeviceDlg::FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen)
{
	switch(updatekind)
	{
	case FirmUpdateEventKind::FirmUpate_Start:
		{
			TransferMessage(_T("FirmUpate_Start"));
		}break;
	case FirmUpdateEventKind::FirmUpate_Run:
		{
			CString str;
			str.Format(_T("FirmUpate_Run : %s"), (char*) eventdata);
			TransferMessage(str);
		}break;
	case FirmUpdateEventKind::FirmUpate_Stop:
		{
			TransferMessage(_T("FirmUpate_Stop"));
		}break;
	case FirmUpdateEventKind::FirmUpate_BinFileLoad:
		{
			TransferMessage(_T("FirmUpate_BinFileLoad"));
		}break;
	case FirmUpdateEventKind::FirmUpate_Success:
		{
			TransferMessage(_T("FirmUpate_Success"), TMFlagL::TMFL_0, TMFlagH::TMFH_9);
		}break;
	case FirmUpdateEventKind::FirmUpate_FileSizeZero:
		{
			TransferMessage(_T("FirmUpate_FileSizeZero"));
		}break;
	case FirmUpdateEventKind::FirmUpate_UpdateComplet:
		{
			TransferMessage(_T("FirmUpate_UpdateComplet"));
		}break;
	}
	return 0;
}
void CAQDeviceDlg::OnBnClickedButPollingstart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	switch(m_PollingType.GetCurSel())
	{
		//reader mode
	case 0:
		{
			switch(m_PollingReaderKind.GetCurSel())
			{
			case 0: NfcMode = AQNfcStartMode::ReaderMode_TypeA;
				break;
			case 1: NfcMode = AQNfcStartMode::ReaderMode_TypeB;
				break;
			case 2: NfcMode = AQNfcStartMode::ReaderMode_Felica212;
				break;
			case 3: NfcMode = AQNfcStartMode::ReaderMode_Felica424;
				break;
			case 4: NfcMode = AQNfcStartMode::ReaderMode_Iso15693;
				break;
			}
			//Call back Function Setting
			AQPollingReaderType::Enum ReaderType;
			switch(m_PollingReaderKind.GetCurSel())
			{
			case 0: ReaderType = AQPollingReaderType::Reader_TypeA;
				break;
			case 1: ReaderType = AQPollingReaderType::Reader_TypeB;
				break;
			case 2: 
			case 3:ReaderType =(AQPollingReaderType::Enum) (AQPollingReaderType::Reader_Felica212|AQPollingReaderType::Reader_Felica424);
				break;
			case 4: ReaderType = AQPollingReaderType::Reader_Iso15693;
				break;
			}
			AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc, ReaderType);
			switch(ErrCheck)
			{
			case AQErrorCode::Any_Ok:
				{
					TransferMessage(_T("===========Reader Mode===================="));
					TransferMessage(_T("Reader Mode Ok"));
					switch(ReaderType)
					{
					case AQPollingReaderType::Reader_TypeA:
						{
							if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeA)==AQErrorCode::Any_Ok)
							{
								NfcMode = AQNfcStartMode::ReaderMode_TypeA;
								TransferMessage(_T("ReaderMode_TypeA"));
							}
						}break;
					case AQPollingReaderType::Reader_TypeB:
						{
							if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeB)==AQErrorCode::Any_Ok)
							{
								NfcMode = AQNfcStartMode::ReaderMode_TypeB;
								TransferMessage(_T("ReaderMode_TypeB"));
							}
						}break;
					case AQPollingReaderType::Reader_Felica212:
						{
							if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Felica212)==AQErrorCode::Any_Ok)
							{
								NfcMode = AQNfcStartMode::ReaderMode_Felica212;
								TransferMessage(_T("ReaderMode_Felica212"));
							}
						}break;
					case AQPollingReaderType::Reader_Felica424:
						{
							if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Felica424)==AQErrorCode::Any_Ok)
							{
								NfcMode = AQNfcStartMode::ReaderMode_Felica424;
								TransferMessage(_T("ReaderMode_Felica424"));
							}
						}break;
					case AQPollingReaderType::Reader_Iso15693:
						{
							if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Iso15693)==AQErrorCode::Any_Ok)
							{
								NfcMode = AQNfcStartMode::ReaderMode_Iso15693;
								TransferMessage(_T("ReaderMode_Iso15693"));
							}
						}break;
					}
				}break;
			case AQErrorCode::Any_E_NotNfcOpen:
				{
					TransferMessage(_T("NFC Not Open"));
				}break;
			case AQErrorCode::Any_FWUpdateReady:
				{
					TransferMessage(_T("FW Update Ready"));
				}break;
			default:
				{
					TransferMessage(_T("Reader Setting Error"));
				}break;
			}
		}
		break;
		//p2p mode
	case 1:
		{
			switch(m_PollingReaderKind.GetCurSel())
			{
			case 0: NfcMode = AQNfcStartMode::P2PMode_106Kpassive;
				break;
			case 1: NfcMode = AQNfcStartMode::P2PMode_212Kpassive;
				break;
			case 2: NfcMode = AQNfcStartMode::P2PMode_424Kpassive;
				break;
			case 3: NfcMode = AQNfcStartMode::P2PMode_106Kactive;
				break;
			case 4: NfcMode = AQNfcStartMode::P2PMode_212Kactive;
				break;
			case 5: NfcMode = AQNfcStartMode::P2PMode_424Kactive;
				break;
			}
			if(rand()%2 == 0)
			{
				OnBnClickedButNdefdatawrite();
				break;;
			}
			AQPollingP2PType::Enum P2pType;
			switch(NfcMode)
			{
			case AQNfcStartMode::P2PMode_106Kpassive: P2pType = AQPollingP2PType::P2P_106Kpassive;
				break;
			case AQNfcStartMode::P2PMode_212Kpassive: P2pType = AQPollingP2PType::P2P_212Kpassive;
				break;
			case AQNfcStartMode::P2PMode_424Kpassive: P2pType = AQPollingP2PType::P2P_424Kpassive;
				break;
			case AQNfcStartMode::P2PMode_106Kactive: P2pType = AQPollingP2PType::P2P_106Kactive;
				break;
			case AQNfcStartMode::P2PMode_212Kactive: P2pType = AQPollingP2PType::P2P_212Kactive;
				break;
			case AQNfcStartMode::P2PMode_424Kactive: P2pType = AQPollingP2PType::P2P_424Kactive;
				break;
			}
			AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataP2PServer(P2pEventFunc, P2pType);
			switch(ErrCheck)
			{
			case AQErrorCode::Any_Ok:
				{
					TransferMessage(_T("===========P2P Server Mode===================="));
					P2pSettingValue = P2PSettingType::P2pset_Server;
					TransferMessage(_T("P2p Server Ok"));
				}break;
			default:
				{
					P2pSettingValue = P2PSettingType::P2pset_None;
					TransferMessage(_T("P2P Server Fail"));
				}break;
			}
		}
		break;
		// card mode
	case 2:
		{
			OnBnClickedButNdefdatawrite();
		}
		break;
	}
	//AQErrorCode::Enum error = AQDevice.CommandNFCData(UriNdefDataString, MAX_COMMANDDATA ,Temp11, Temp11len);
}

void CAQDeviceDlg::OnBnClickedButPollingstop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQDevice.PollingStop();
	TransferMessage(_T("Mode Stop"));
}
void CAQDeviceDlg::OnBnClickedButNdefdatawrite()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString TagData=_T("");
	m_tagstring.GetWindowText(TagData);
	TransferMessage(TagData, TMFlagL::TMFL_0, TMFlagH::TMFH_2);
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
void CAQDeviceDlg::OnCbnSelchangeComboPollingtype()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	switch(m_PollingType.GetCurSel())
	{
	case 0:
		{
			m_PollingReaderKind.ResetContent();
			m_PollingReaderKind.AddString("Reader_TypeA");
			m_PollingReaderKind.AddString("Reader_TypeB");
			m_PollingReaderKind.AddString("Reader_Felica212");
			m_PollingReaderKind.AddString("Reader_Felica424");
			m_PollingReaderKind.AddString("Reader_Iso15693");
			m_PollingReaderKind.SetCurSel(0);
		}break;
	case 1:
		{
			m_PollingReaderKind.ResetContent();
			m_PollingReaderKind.AddString("P2P_106Kpassive");
			m_PollingReaderKind.AddString("P2P_212Kpassive");
			m_PollingReaderKind.AddString("P2P_424Kpassive");
			m_PollingReaderKind.AddString("P2P_106Kactive");
			m_PollingReaderKind.AddString("P2P_212Kactive");
			m_PollingReaderKind.AddString("P2P_424Kactive");
			m_PollingReaderKind.SetCurSel(5);
		}break;
	case 2:
		{
			m_PollingReaderKind.ResetContent();
			m_PollingReaderKind.AddString("Card_Hostcard");
			m_PollingReaderKind.AddString("Card_Swpcard");
			m_PollingReaderKind.AddString("Card_Wicard");
			m_PollingReaderKind.SetCurSel(0);
		}break;
	}
}

void CAQDeviceDlg::OnBnClickedButFwupdate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	char versionbuff[20];
	int versionlen = 20;
	if(AQDevice.GetFirmwareVersion((byte*)&versionbuff[0], versionlen)==AQErrorCode::Any_Ok)
	{
		if(versionbuff[versionlen-2]==0 || (versionbuff[versionlen-2]%2)==0)
		{
			TransferMessage(_T("No Firmware Update Version"));
			return ;
		}
	}
	CString FileName = _T("");
	m_Firmwarefile.GetLBText(m_Firmwarefile.GetCurSel(), FileName);
	AQDevice.SetFirmwareUpdateMode(FirmwareUpdateEventFunc, FileName.GetBuffer(0), FileName.GetLength());
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CAQDeviceDlg::OnIpcAtomMessage(WPARAM wParam, LPARAM lParam)
{
	switch (HIWORD(wParam))
	{
	case TMFlagH::TMFH_0:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			//출력 카운트
			static UINT logcount = 0;
			CString str;
			str.Format(_T("%08X : %s"), logcount++, (char*)vc_b);

			//Listbox 스크롤 길이 계산을 위한 값
			if(strSettingLength < str.GetLength())
			{
				strMaxData = str;
			}
			//Listbox에 추가
			m_DataPrint.AddString(str);
			//스크롤 길이 설정
			SetListBoxHorizonalScroll();
			GAFileStream::DebugWriteFile(str+_T("\r\n"));

		}break;
	case TMFlagH::TMFH_1:
		{
			if(bAQStart==AQErrorCode::Any_Ok)
			{
				TCHAR buf[MAX_COMMANDDATA];
				memset(buf, 0, MAX_COMMANDDATA);
				UINT u = GlobalGetAtomName((ATOM)wParam, buf, MAX_COMMANDDATA);
			}
		}break;
	case TMFlagH::TMFH_2:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			NfcMode=AQNfcStartMode::Mode_None;
			switch(m_PollingType.GetCurSel())
			{
			case 0:
				{
					switch(m_PollingReaderKind.GetCurSel())
					{
					case 0: NfcMode = AQNfcStartMode::ReaderMode_TypeA;
						break;
					case 1: NfcMode = AQNfcStartMode::ReaderMode_TypeB;
						break;
					case 2: NfcMode = AQNfcStartMode::ReaderMode_Felica212;
						break;
					case 3: NfcMode = AQNfcStartMode::ReaderMode_Felica424;
						break;
					case 4: NfcMode = AQNfcStartMode::ReaderMode_Iso15693;
						break;
					}
				}break;
			case 1:
				{
					switch(m_PollingReaderKind.GetCurSel())
					{
					case 0: NfcMode = AQNfcStartMode::P2PMode_106Kpassive;
						break;
					case 1: NfcMode = AQNfcStartMode::P2PMode_212Kpassive;
						break;
					case 2: NfcMode = AQNfcStartMode::P2PMode_424Kpassive;
						break;
					case 3: NfcMode = AQNfcStartMode::P2PMode_106Kactive;
						break;
					case 4: NfcMode = AQNfcStartMode::P2PMode_212Kactive;
						break;
					case 5: NfcMode = AQNfcStartMode::P2PMode_424Kactive;
						break;
					}
				}break;
			case 2:
				{
					switch(m_PollingReaderKind.GetCurSel())
					{
					case 0: NfcMode = AQNfcStartMode::CardMode_Hostcard;
						break;
					case 1: NfcMode = AQNfcStartMode::CardMode_Swpcard;
						break;
					case 2: NfcMode = AQNfcStartMode::CardMode_Wicard;
						break;
					}
				}break;
			}

			switch(NfcMode&0xF0)
			{
			case AQNfcStartMode::CardMode:
				{
					AQPollingCardType::Enum CardType;
					switch(NfcMode)
					{
					case AQNfcStartMode::CardMode_Hostcard: CardType = AQPollingCardType::Card_Hostcard;
						break;
					case AQNfcStartMode::CardMode_Swpcard: CardType = AQPollingCardType::Card_Swpcard;
						break;
					case AQNfcStartMode::CardMode_Wicard: CardType = AQPollingCardType::Card_Wicard;
						break;
					}
					//Call back Function Setting
					AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataCardWrite((char*)vc_b, MAX_COMMANDDATA, CardEventFunc, CardType);
					switch(ErrCheck)
					{
					case AQErrorCode::Any_Ok:
						{
							TransferMessage(_T("===========Card Mode===================="));
							TransferMessage(_T("Card Mode Ok && Data Write 성공"));
							switch(CardType)
							{
							case AQPollingCardType::Card_Hostcard:
								{
									TransferMessage(_T("CardMode_Hostcard"));
								}break;
							case AQPollingCardType::Card_Swpcard:
								{
									TransferMessage(_T("CardMode_Swpcard"));
								}break;
							case AQPollingCardType::Card_Wicard:
								{
									TransferMessage(_T("CardMode_Wicard"));
								}break;
							}

						}break;
					case AQErrorCode::Any_E_NotNfcOpen:
						{
							TransferMessage(_T("NFC Not Open"));
						}break;
					case AQErrorCode::Any_FWUpdateReady:
						{
							TransferMessage(_T("FW Update Ready"));
						}break;
					case AQErrorCode::Any_E_SamEmpty:
						{
							TransferMessage(_T("Sam Empty"));
						}break;
					case AQErrorCode::Any_E_SamInvalidLicense:
						{
							TransferMessage(_T("Sam Invalid License Error"));
						}break;
					default:
						{
							TransferMessage(_T("Card Setting Error"));
						}break;
					}
				}break;
			case AQNfcStartMode::P2PMode:
				{
					AQPollingP2PType::Enum P2pType;
					switch(NfcMode)
					{
					case AQNfcStartMode::P2PMode_106Kpassive: P2pType = AQPollingP2PType::P2P_106Kpassive;
						break;
					case AQNfcStartMode::P2PMode_212Kpassive: P2pType = AQPollingP2PType::P2P_212Kpassive;
						break;
					case AQNfcStartMode::P2PMode_424Kpassive: P2pType = AQPollingP2PType::P2P_424Kpassive;
						break;
					case AQNfcStartMode::P2PMode_106Kactive: P2pType = AQPollingP2PType::P2P_106Kactive;
						break;
					case AQNfcStartMode::P2PMode_212Kactive: P2pType = AQPollingP2PType::P2P_212Kactive;
						break;
					case AQNfcStartMode::P2PMode_424Kactive: P2pType = AQPollingP2PType::P2P_424Kactive;
						break;
					}
					//Call back Function Setting
					AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataP2PWrite((char*)vc_b, MAX_COMMANDDATA, P2pEventFunc, P2pType);
					if(ErrCheck==AQErrorCode::Any_Ok)
					{
						TransferMessage(_T("===========P2P Client Mode===================="));
						P2pSettingValue = P2PSettingType::P2pset_Client;
						TransferMessage(_T("P2P Client Mode Data Write 성공"));
					}
					else
					{
						P2pSettingValue = P2PSettingType::P2pset_None;
						TransferMessage(_T("P2P Client Mode Data Write 실패"));
					}
				}break;
			default:
				{
					TransferMessage(_T("Reader Mode Setting 선택 상태"));
				}break;
			}
		}break;
	case TMFlagH::TMFH_5:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			TransferMessage(_T("P2p NDEF Data Parser"));
			int lenless = len;
			int pos = 0;
			CString strvalue;
			strvalue.Format(_T("받은Hex Data : %s"), byteToHexbyteValue(&vc_b[pos], lenless));
			TransferMessage(strvalue);
			while (TRUE)
			{
				int temppos = 0;
				byte ParserTemp11[MAX_COMMANDDATA];
				int ParserTemp11len=MAX_COMMANDDATA;
				AQErrorCode::Enum er = AQDevice.NFCDataParser(&vc_b[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
				if(er == AQErrorCode::Any_Ok)
				{
					TransferMessage((char*)ParserTemp11);
					lenless -= temppos;
					pos += temppos;
					if(lenless<=0)
					{
						break;
					}
				}
				else
				{
					TransferMessage(_T("Not Ndef Format Data!!"));
					break;
				}
			}
		}break;
	case TMFlagH::TMFH_6:
		{
			// 받은 데이터 길이
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			if(vc_b[0] == 0x03)
			{
				//타입 카드 Read 했을 경우
				int lenless = vc_b[1];
				int pos = 2;

				CString strvalue;
				strvalue.Format(_T("받은Hex Data : %s"), byteToHexbyteValue(&vc_b[pos], lenless));
				TransferMessage(strvalue);

				while (TRUE)
				{
					int temppos = 0;
					byte ParserTemp11[MAX_COMMANDDATA];
					int ParserTemp11len=MAX_COMMANDDATA;
					AQErrorCode::Enum er = AQDevice.NFCDataParser(&vc_b[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
					if(er == AQErrorCode::Any_Ok)
					{
						TransferMessage(ParserTemp11, ParserTemp11len);
						lenless -= temppos;
						pos += temppos;
						if(lenless<=0)
						{
							break;
						}
					}
					else
					{
						TransferMessage(_T("Not Ndef Format Data!!"));
						break;
					}
				}
			}
			else
			{
				TransferMessage(_T("Not Ultralight Mifare Format Data!!"));
			}

		}break;
	case TMFlagH::TMFH_7:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			TransferMessage(vc_b, len);
			switch(NfcMode&0xF0)
			{
			case AQNfcStartMode::P2PMode:
				{
					switch(P2pSettingValue)
					{
					case P2PSettingType::P2pset_Client:
						{
							P2pSettingValue = P2PSettingType::P2pset_None;
						}break;
					case P2PSettingType::P2pset_Server:
						{
							P2pSettingValue = P2PSettingType::P2pset_None;
						}break;
					}
				}break;
			}
		}break;
	case TMFlagH::TMFH_9:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			TransferMessage(vc_b, len);

			if(initAQNafcModeul(TRUE))
			{
				TransferMessage(_T("NfcStart SUCCEEDED"));
			}
			else
			{
				TransferMessage(_T("NfcStart FILED"));
			}
		}break;
	case TMFlagH::TMFH_A:
		{
			TCHAR vc_b[MAX_COMMANDDATA]; 
			memset(vc_b, 0, MAX_COMMANDDATA);
			UINT u = GlobalGetAtomName((ATOM)LOWORD(wParam), vc_b, MAX_COMMANDDATA);

			//출력 카운트
			static UINT logcount = 0;
			CString str;
			str.Format(_T("%08X : %s"), logcount++, (char*)vc_b);

			//Listbox 스크롤 길이 계산을 위한 값
			if(strSettingLength < str.GetLength())
			{
				strMaxData = str;
			}
			//Listbox에 추가
			m_DataPrint.AddString(str);
			//스크롤 길이 설정
			SetListBoxHorizonalScroll();
			GAFileStream::DebugWriteFile(str+_T("\r\n"));

		}break;
	}
	return S_OK;
}
void CAQDeviceDlg::SetListBoxHorizonalScroll()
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
static char hexChar[] = {
	0x30 , 0x31 , 0x32 , 0x33 ,
	0x34 , 0x35 , 0x36 , 0x37 ,
	0x38 , 0x39 , 0x41 , 0x42 ,
	0x43 , 0x44 , 0x45 , 0x46 
};
CString CAQDeviceDlg::byteToHexbyteValue(byte* data, int len) 
{
	CString hex="";
	for (int i = 0, h = 0; i < len; i++, h+=2) {
		hex += hexChar[(data[i]&0xF0)>>4];
		hex += hexChar[(data[i]&0x0F)];
	}
	return hex;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CAQDeviceDlg::TransferMessage(CString dat, TMFlagL::Enum Wparaml, TMFlagH::Enum Wparamh)
{
	UINT len = dat.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], dat.GetBuffer(0), len);
	PostMessage(WM_IPCATOM,MAKEWPARAM(Wparaml, Wparamh),(LPARAM)data);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CAQDeviceDlg::TransferMessage(void* dat, int len, TMFlagL::Enum Wparaml, TMFlagH::Enum Wparamh)
{
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], dat, len);
	PostMessage(WM_IPCATOM,MAKEWPARAM(Wparaml, Wparamh),(LPARAM)data);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::initAQNafcModeul(BOOL bResetDll)
{
	if(bResetDll==TRUE )
	{
		AQDevice.Release(); bAQStart=AQErrorCode::Any_E_NotLoadLib;
	}
	else if(bAQStart==AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("NFC Open State"));
		return TRUE;
	}
#ifdef _LOGFILE
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this);

#elif _DEBUG
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Debug.dll"), this);
#else
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this);
#endif

	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("NFC Ok"));
			char versionbuff[20];
			int versionlen = 20;
			memset(&versionbuff[0], 0, 20);
			AQDevice.AQDeviceVersion((byte*)&versionbuff[0], versionlen);
			CString str;
			str.Format("버전:%s",versionbuff);
			SetWindowText(str);
		}
		break;
	case AQErrorCode::Any_E_NotNfcOpen:
		{
			TransferMessage(_T("NFC Open Error"));
		}
		break;
	case AQErrorCode::Any_E_NotSerialPort:
		{
			TransferMessage(_T("Serial Potr Error"));
		}
		break;
	case AQErrorCode::Any_FWUpdateReady:
		{
			TransferMessage(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_NotLoadLib:
		{
			TransferMessage(_T("DLL Load Error"));
		}
		break;
	}
	return bAQStart==AQErrorCode::Any_Ok;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::AQNafcModeulReStart()
{
	bAQStart = AQDevice.ModeReset_init();
	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("NFC Ok"));
			char versionbuff[20];
			int versionlen = 20;
			memset(&versionbuff[0], 0, 20);
			AQDevice.AQDeviceVersion((byte*)&versionbuff[0], versionlen);
			CString str;
			str.Format("버전:%s",versionbuff);
			SetWindowText(str);
		}
		break;
	case AQErrorCode::Any_E_NotNfcOpen:
		{
			TransferMessage(_T("NFC Open Error"));
		}
		break;
	case AQErrorCode::Any_E_NotSerialPort:
		{
			TransferMessage(_T("Serial Potr Error"));
		}
		break;
	case AQErrorCode::Any_FWUpdateReady:
		{
			TransferMessage(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_NotLoadLib:
		{
			TransferMessage(_T("DLL Load Error"));
		}
		break;
	}
	return bAQStart==AQErrorCode::Any_Ok;
}
void CAQDeviceDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	switch(nIDEvent)
	{
	case TIMERID::TIMER_TESTLOOP:
		{
			m_PollingType.SetCurSel(PollingType);
			OnBnClickedButPollingstart();
			PollingType++;
			PollingType = PollingType%3;
		}break;
	}
	CDialog::OnTimer(nIDEvent);
}

void CAQDeviceDlg::OnBnClickedButTimer()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(bTimerSet == FALSE)
	{
		//
		m_nTimer = TIMERID::TIMER_TESTLOOP;
		SetTimer(m_nTimer, 10000, NULL);
		bTimerSet = TRUE;
	}
	else
	{
		KillTimer(m_nTimer);
		//
		m_nTimer = TIMERID::TIMER_NULL;
		bTimerSet = FALSE;
	}
}

void CAQDeviceDlg::OnBnClickedButResetinit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(AQNafcModeulReStart())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
	}
	else
	{
		TransferMessage(_T("NfcStart FILED"));
		if(initAQNafcModeul(TRUE))
		{
			TransferMessage(_T("NfcStart SUCCEEDED"));
		}
		else
		{
			TransferMessage(_T("NfcStart FAILED"));
		}
	}
}

void CAQDeviceDlg::OnBnClickedButsoftreset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQErrorCode::Enum ErrorCode = AQDevice.SOFTReset();
	if(ErrorCode == AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Soft Reset Complete"));
	}
	else
	{
		TransferMessage(_T("Soft Reset Failed"));
	}
}

void CAQDeviceDlg::OnCbnSelchangeComboTagname()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int index = m_TagName.GetCurSel();
	vecFileStreamString ServeManuInfo;
	if(GAFileStream::CreateLineReadFile(_T("NfcTagData.txt"), ServeManuInfo)==TRUE)
	{

		if (index < (int) ServeManuInfo.size())
		{
			vector<CString> posToken;
			CTypeChangHelp::FirstTokenize(ServeManuInfo[index].GetBuffer(0), posToken);
			m_tagstring.SetWindowText(posToken[1]);
		}
	}
}
