
// AQDeviceDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "AQDevice.h"
#include "AQDeviceDlg.h"
#include "Encryption/DES.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include <crtdbg.h>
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
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	ON_BN_CLICKED(IDC_BUT_POLLINGSTART, &CAQDeviceDlg::OnBnClickedButPollingstart)
	ON_BN_CLICKED(IDC_BUT_POLLINGSTOP, &CAQDeviceDlg::OnBnClickedButPollingstop)
	ON_BN_CLICKED(IDC_BUT_NDEFDATAWRITE, &CAQDeviceDlg::OnBnClickedButNdefdatawrite)
	ON_BN_CLICKED(IDC_BUT_FWUPDATE, &CAQDeviceDlg::OnBnClickedButFwupdate)
	ON_BN_CLICKED(IDC_BUT_TIMER, &CAQDeviceDlg::OnBnClickedButTimer)
	ON_BN_CLICKED(IDC_BUT_softreset, &CAQDeviceDlg::OnBnClickedButsoftreset)
	ON_CBN_SELCHANGE(IDC_COMBO_TAGNAME, &CAQDeviceDlg::OnCbnSelchangeComboTagname)
	ON_BN_CLICKED(IDC_WEBLICENSE, &CAQDeviceDlg::OnBnClickedWeblicense)
	ON_BN_CLICKED(IDC_SHAREDCMD, &CAQDeviceDlg::OnBnClickedSharedcmd)
	ON_WM_COPYDATA()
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
// 
//	AQNDEFParser.initAQNFCParser(m_hWnd, _T("NFCParser.dll"));
	// TODO: 여기에 추가 초기화 작업을 추가합니다.

	TCHAR ModulePath[MAX_PATH];
	GetModuleFileName(NULL, &ModulePath[0], MAX_PATH);
	CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\Application\\TestApp"), _T("general"), ModulePath);

// 	CAQLicenseCheck ck;
// 	ck.initAQLicenseCmd(_T("liccheck.dll"), _T("lic.dat"));
	//NFC 초기화 함수
	if(initAQNafcModeul())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
	}
	else
	{
		TransferMessage(_T("NfcStart FILED"));
	}

// 	AQErrorCode::Enum openstate = AQDevice.AQNfcOpenStateCmd(_T("AQdeviceDll_Logfile.dll"));
// 	if(openstate==AQErrorCode::Any_Ok)
// 	{
// 		TransferMessage(_T("openstate SUCCEEDED"));
// 	}
// 	else
// 	{
// 		TransferMessage(_T("openstate FILED"));
// 	}

// 	AQErrorCode::Enum error = AQDevice.initDelayAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this, GeneralEventFunc, 10, _T(""));
// 	if(error==AQErrorCode::Any_Ok)
// 	{
// 		TransferMessage(_T("NFC Delay Setting SUCCEEDED"));
// 	}
// 	else
// 	{
// 		TransferMessage(_T("NFC Delay Setting FILED"));
// 	}

// 	sharedstate = AQDevice.AQNfcSharedStateCmd(_T("AQdeviceDll_Logfile.dll"), this, SharedEventFunc);
// 	if(sharedstate==AQErrorCode::Any_Ok)
// 	{
// 		TransferMessage(_T("sharedstate Setting SUCCEEDED"));
// 	}
// 	else
// 	{
// 		TransferMessage(_T("sharedstate Setting FILED"));
// 	}

	m_PollingType.SetItemHeight(-1,20);
	m_PollingType.AddString("Reader Mode");
	m_PollingType.AddString("P2p Mode");
	m_PollingType.AddString("Card Mode");
	m_PollingType.SetCurSel(0);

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
	PollingType = 2;
	//
	b7816Open = FALSE;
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

	if(bTimerSet == TRUE)
	{
		KillTimer(m_nTimer);
		//
		m_nTimer = TIMERID::TIMER_NULL;
		bTimerSet = FALSE;
	}
	_CrtMemDumpAllObjectsSince(0); 
	if(sharedstate==AQErrorCode::Any_Ok)
	{
		AQDevice.ReleaseAQNfcShared();
	}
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
			AQDevice.PollingStop();
		}break;
	case AQEventCardKind::LicenseError:
		{
			TransferMessage(_T("LicenseError"));
		}break;
	case AQEventCardKind::DelayConnectSuccess:
		{
			TransferMessage(_T("DelayConnectSuccess"));
		}break;
	case AQEventCardKind::DelayConnectFailed:
		{
			TransferMessage(_T("DelayConnectFailed"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQDeviceDlg::GeneralEventFunc(LPVOID lpThreadParameter, GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->GeneralEventMessage(kind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CAQDeviceDlg::GeneralEventMessage(GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
{
	switch(kind)
	{
	case GeneralEventKind::PollingStopMsg:
		{
			TransferMessage(_T("PollingStopMsg"));
			if(eventdatalen > 0)
			{
				AQErrorCode::Enum error = (AQErrorCode::Enum)eventdata[0];
				switch(error)
				{
				case AQErrorCode::Any_Ok:
					{
						TransferMessage(_T("PollingStop Success"));
					}break;
				default:
					{
						TransferMessage(_T("PollingStop Failed"));
					}break;
				}
			}

		}break;
	case GeneralEventKind::NFCOpenMsg:
		{
			TransferMessage(_T("NFCOpenMsg"));
			if(eventdatalen > 0)
			{
				bAQStart = (AQErrorCode::Enum)eventdata[0];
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
						TransferMessage(str);
						SetWindowText(_T("AQNFCMain"));
					}
					break;
				case AQErrorCode::Any_E_FWUpdateReady:
					{
						TransferMessage(_T("FWUpdate Ready"));
					}
					break;
				}
			}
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
					TMoneyDataRead();
					//TMoneyBalance();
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
						//타입 카드 Read 했을 경우
						int lenless = RespData[1];
						int pos = 2;
						while (TRUE)
						{
							int temppos = 0;
							byte ParserTemp11[MAX_COMMANDDATA];
							int ParserTemp11len=MAX_COMMANDDATA;
							AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
							if(er == AQErrorCode::Any_Ok)
							{
								CString nfcdata((TCHAR*)ParserTemp11, ParserTemp11len);
								TransferMessage(nfcdata);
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
	case AQEventReaderKind::DelayConnectSuccess:
		{
			TransferMessage(_T("DelayConnectSuccess"));
		}break;
	case AQEventReaderKind::DelayConnectFailed:
		{
			TransferMessage(_T("DelayConnectFailed"));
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

			if(eventdatalen>=4)
			{
				byte bklen[4];
				// 받은 데이터 길이
				byte RespData[MAX_COMMANDDATA];
				//받은 데이터 길이
				int Resplen=MAX_COMMANDDATA;
				memset(&RespData[0], NULL, MAX_COMMANDDATA);

				//P2P Server 수신 데이터 길이
				bklen[3] =  eventdata[0];
				bklen[2] =  eventdata[1];
				bklen[1] =  eventdata[2];
				bklen[0] =  eventdata[3];
				//Ndef data 길이
				memcpy(&Resplen, bklen, 4);
				//길이 data를 뺀 ndef data 복사
				memcpy(&RespData[0], &eventdata[4], Resplen);
				CString strvalue;
				strvalue.Format(_T("받은Hex Data : %s"), CTypeChangHelp::Changbytetohex(&RespData[0], Resplen));
				TransferMessage(strvalue);
				//남은 길이
				int lenless = Resplen;
				int pos = 0;
				while (TRUE)
				{
					int temppos = 0;
					byte ParserTemp11[MAX_COMMANDDATA];
					int ParserTemp11len=MAX_COMMANDDATA;
					AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
					if(er == AQErrorCode::Any_Ok)
					{
						CString nfcdata((TCHAR*)ParserTemp11, ParserTemp11len);
						TransferMessage(nfcdata);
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
		}break;
	case AQEventP2PKind::Llcp_Activated:
		{
			TransferMessage(_T("Llcp_Activated(Taget detect)"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			TransferMessage(_T("Llcp_DeActivated(Taget Lost)"), TMFlagL::TMFL_0, TMFlagH::TMFH_7);
		}break;
	case AQEventP2PKind::DelayConnectSuccess:
		{
			TransferMessage(_T("DelayConnectSuccess"));
		}break;
	case AQEventP2PKind::DelayConnectFailed:
		{
			TransferMessage(_T("DelayConnectFailed"));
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
			ReaderModeAtypeMode();
		}
		break;
		//p2p mode
	case 1:
		{
			P2PServerMode();
		}
		break;
		// card mode
	case 2:
		{
			CString TagData=_T("");
			m_tagstring.GetWindowText(TagData);
			CardModeTagWrite(TagData);
		}
		break;
	}
}

void CAQDeviceDlg::OnBnClickedButPollingstop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQErrorCode::Enum error = AQDevice.AQNfcDelayPollingStop(GeneralEventFunc, 0);
	TransferMessage(_T("Mode Stop"));
}
void CAQDeviceDlg::OnBnClickedButNdefdatawrite()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString TagData=_T("");
	m_tagstring.GetWindowText(TagData);
	switch(m_PollingType.GetCurSel())
	{
		//p2p mode
	case 1:
		{
			P2PClientModeTagWrite(TagData);
		}
		break;
		// card mode
	case 2:
		{
			CardModeTagWrite(TagData);
		}
		break;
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
	switch(wParam)
	{
	case 0x40000001:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete [] data;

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

			GetWedSend32Data(4);
		}return S_OK;
	case 0x40000002:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete [] data;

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

			GetWedSend16Data(vc_b, len);
		}return S_OK;
	}
	switch (HIWORD(wParam))
	{
	case TMFlagH::TMFH_0:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete [] data;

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
	case TMFlagH::TMFH_7:
		{
			AQErrorCode::Enum error = AQDevice.PollingStop();
			TransferMessage(_T("Mode Stop"));
		}break;
	case TMFlagH::TMFH_9:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete [] data;

			TransferMessage(vc_b, len);
			AQErrorCode::Enum error = AQDevice.AQNfcDelayNfcOpen(GeneralEventFunc, 1000);
			if(error==AQErrorCode::Any_Ok)
			{
				TransferMessage(_T("NFC Delay Setting SUCCEEDED"));
			}
			else
			{
				TransferMessage(_T("NFC Delay Setting FILED"));
			}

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
	for (int i = 0; i < len; i++) {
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
		AQDevice.Release(); bAQStart=AQErrorCode::Any_E_Resp;
	}
	else if(bAQStart==AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("NFC Open State"));
		return TRUE;
	}
#ifdef _LOGFILE
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this, _T("lic.dat"));

#elif _DEBUG
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Debug.dll"), this, _T("lic.dat"));
#else
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll.dll"), this, _T("lic.dat"));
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
			TransferMessage(str);
			byte serialnum[MAX_COMMANDDATA];
			int serialnumlen = MAX_COMMANDDATA;
			AQDevice.SERIALNumberRead(serialnum, serialnumlen);
			CString sirialnumstr;
			sirialnumstr.Format(_T("AQSN:%s"),(char*)serialnum);
			TransferMessage(sirialnumstr);
			SetWindowText(_T("AQNFCMain"));
		}
		break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			TransferMessage(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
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
			switch(PollingType)
			{
				//reader mode
			case 0:
				{
					ReaderModeAtypeMode();
				}
				break;
				//p2p mode
			case 1:
				{
					static int P2pSelect = 0;
					if(P2pSelect%2)
					{
						P2PServerMode();
					}
					else
					{
						CString TagData=_T("");
						m_tagstring.GetWindowText(TagData);
						P2PClientModeTagWrite(TagData);
					}
					P2pSelect++;
				}
				break;
				// card mode
			case 2:
				{
					CString TagData=_T("");
					m_tagstring.GetWindowText(TagData);
					CardModeTagWrite(TagData);
				}
				break;
			}
			PollingType++;
			PollingType = PollingType%3;
		}break;
	case TIMERID::TIMER_CARDMODE:
		{
			KillTimer(m_nTimer);
			m_nTimer = TIMERID::TIMER_POLLINGSTOP;
			SetTimer(m_nTimer, 5000, NULL);

			CString TagData=_T("");
			m_tagstring.GetWindowText(TagData);
			CardModeTagWrite(TagData);
		}break;
	case TIMERID::TIMER_POLLINGSTOP:
		{
			KillTimer(m_nTimer);
			m_nTimer = TIMERID::TIMER_CARDMODE;
			SetTimer(m_nTimer, 5000, NULL);

			AQErrorCode::Enum error = AQDevice.PollingStop();
			TransferMessage(_T("Mode Stop"));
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
		m_nTimer = TIMERID::TIMER_CARDMODE;
		SetTimer(m_nTimer, 5000, NULL);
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
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::CardModeTagWrite(CString strMsg)
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
TransferMessage(_T("===========Card Mode===================="));
	if(strMsg.GetLength()>0)
	{
		//Call back Function Setting
		AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataCardWrite((char*)strMsg.GetBuffer(0), MAX_COMMANDDATA, CardEventFunc, AQPollingCardType::Card_Hostcard);
		switch(ErrCheck)
		{
		case AQErrorCode::Any_Ok:
			{
				TransferMessage(_T("Card Mode Ok && Data Write 성공"));
				CString writeTag;
				writeTag.Format(_T("Tag : %s"),strMsg);
				TransferMessage(writeTag);
				b=TRUE;
			}break;
		case AQErrorCode::Any_E_FWUpdateReady:
			{
				TransferMessage(_T("FW Update Ready"));
			}break;
		default:
			{
				TransferMessage(_T("Card Setting Error"));
			}break;
		}
	}
	return b;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::P2PClientModeTagWrite(CString strMsg)
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
TransferMessage(_T("===========Reader Mode===================="));
	if(strMsg.GetLength()>0)
	{
		//Call back Function Setting
		AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataP2PWrite((char*)strMsg.GetBuffer(0), MAX_COMMANDDATA, P2pEventFunc,
			AQPollingP2PType::P2P_106Kpassive|
			AQPollingP2PType::P2P_212Kpassive|
			AQPollingP2PType::P2P_424Kpassive|
			AQPollingP2PType::P2P_106Kactive|
			AQPollingP2PType::P2P_212Kactive|
			AQPollingP2PType::P2P_424Kactive);
		switch(ErrCheck)
		{
		case AQErrorCode::Any_Ok:
			{
				TransferMessage(_T("P2P Client Mode Data Write 성공"));
				CString writeTag;
				writeTag.Format(_T("Tag : %s"),strMsg);
				TransferMessage(writeTag);
				b = TRUE;
			}break;
		default:
			{
				TransferMessage(_T("P2P Client Mode Data Write 실패"));
			}break;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::P2PServerMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	TransferMessage(_T("===========P2P Server Mode===================="));
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataP2PServer(P2pEventFunc,
		AQPollingP2PType::P2P_106Kpassive|
		AQPollingP2PType::P2P_212Kpassive|
		AQPollingP2PType::P2P_424Kpassive|
		AQPollingP2PType::P2P_106Kactive|
		AQPollingP2PType::P2P_212Kactive|
		AQPollingP2PType::P2P_424Kactive);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("P2p Server Ok"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("P2P Server Fail"));
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::ReaderModeAtypeMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
TransferMessage(_T("===========Reader Atype Mode===================="));
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_TypeA);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("Reader Mode Atype Start Ok"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("Reader Mode Atype Start Fail"));
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::ReaderModeBtypeMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_TypeB);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("Reader Mode Btype Start Ok"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("Reader Mode Btype Start Fail"));
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::ReaderModeFelicaMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_Felica212|
		AQPollingReaderType::Reader_Felica424);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("Reader Mode Felica Start Ok"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("Reader Mode Felica Start Fail"));
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::ReaderModeISO15693Mode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_Iso15693);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("Reader Mode ISO15693 Start Ok"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("Reader Mode ISO15693 Start Fail"));
		}break;
	}
	return b;
}
byte samselect[13]={0x00, 0xA4, 0x04, 0x00, 0x08, 0xD4, 0x10, 0x09, 0x31, 0x37, 0x00, 0x00, 0x01};
CString samslectStr = _T("00A4040008D410093137000001");
byte samcount[5]={0x00, 0xCA, 0x00, 0x02, 0x04};
CString samcountStr = _T("00CA000204");
byte websend32[] = {0x00, 0x92, 0x00, 0x00, 0x20};
CString websend32Str = _T("0092000020");
byte resp61[] = {0x00, 0xC0, 0x00, 0x00};
CString resp61Str =  _T("00C00000");
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::GetWedSend32Data(byte samIndex)
{
	BOOL b=FALSE;
	if(AQDevice.ISO7816Open(samIndex)==AQErrorCode::Any_Ok)
	{
		b7816Open = TRUE;
		byte sendData[MAX_COMMANDDATA];
		int  sendDatalen=MAX_COMMANDDATA;
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		sendDatalen = CTypeChangHelp::ChangeHexCord(samslectStr, sendData, sendDatalen);
		if(AQDevice.ISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			CString str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
			TransferMessage(str9000);
			CString str61 = str9000.Right(4);
			if(str61.Left(2).Compare(_T("61"))==0)
			{
				sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
				if(AQDevice.ISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
				{
					str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
					TransferMessage(str9000);
				}
			}
			if(str9000.Right(4).Compare(_T("9000"))==0)
			{
				sendDatalen = CTypeChangHelp::ChangeHexCord(websend32Str, sendData, sendDatalen);
				if(AQDevice.ISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
				{
					str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
					TransferMessage(str9000);
					str61 = str9000.Right(4);
					if(str61.Left(2).Compare(_T("61"))==0)
					{
						sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
						if(AQDevice.ISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
						{
							str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
							TransferMessage(str9000);
						}
					}
					if(str9000.Right(4).Compare(_T("9000"))==0)
					{
						HWND tohwnd=::FindWindow(NULL, _T("AQ Agent"));
						if(!tohwnd)
						{
							AQDevice.ISO7816Close(); b7816Open=FALSE;
							TransferMessage(_T("AQ Agent Not Find"));
							return FALSE;
						}
						byte vc_b[MAX_COMMANDDATA];
						memset(vc_b, NULL, MAX_COMMANDDATA);
						COPYDATASTRUCT MyCDS;
						MyCDS.dwData=0x40000001;
						MyCDS.cbData = RespDatalen-3;
						memcpy(&vc_b[0], &RespData[1], MyCDS.cbData); //복사
						MyCDS.lpData = &vc_b[0];

						::SendMessage(tohwnd, WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);
						CString sendt = CTypeChangHelp::byteToHexbyteValue(vc_b, MyCDS.cbData);
						TransferMessage(sendt);

						b=TRUE;
					}

				}
			}
		}
		//AQDevice.ISO7816Close();
	}
	if(!b)
	{
		HWND tohwnd=::FindWindow(NULL, _T("AQ Agent"));
		if(!tohwnd)
		{
			if(b7816Open)
			{
				AQDevice.ISO7816Close(); b7816Open=FALSE;
			}
			TransferMessage(_T("AQ Agent Not Find"));
			return FALSE;
		}
		byte vc_b[MAX_COMMANDDATA];
		memset(vc_b, NULL, MAX_COMMANDDATA);
		vc_b[0]=0x15;
		COPYDATASTRUCT MyCDS;
		MyCDS.dwData=0x40000001;
		MyCDS.cbData = 1;
		MyCDS.lpData = &vc_b[0];

		::SendMessage(tohwnd, WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);
		TransferMessage(_T("SAM Connect Error"));

		if(b7816Open)
		{
			AQDevice.ISO7816Close(); b7816Open=FALSE;
		}
	}
	return b;
}
byte websend16[] = {0x00, 0x94, 0x00, 0x00, 0x10};
CString websend16Str = _T("0094000010");
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::GetWedSend16Data(byte* _data, int _len)
{
	BOOL b=FALSE;
	if(b7816Open)
	{
		byte sendData[MAX_COMMANDDATA];
		int  sendDatalen=MAX_COMMANDDATA;
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		sendDatalen = CTypeChangHelp::ChangeHexCord(websend16Str, sendData, sendDatalen);
		memcpy(&sendData[sendDatalen], _data, _len);
		sendDatalen+=_len;
		if(AQDevice.ISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			CString str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
			TransferMessage(str9000);
			CString str61 = str9000.Right(4);
			if(str61.Left(2).Compare(_T("61"))==0)
			{
				sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
				if(AQDevice.ISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
				{
					str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
					TransferMessage(str9000);
				}
			}
			HWND tohwnd=::FindWindow(NULL, _T("AQ Agent"));
			if(!tohwnd)
			{
				AQDevice.ISO7816Close(); b7816Open=FALSE;
				TransferMessage(_T("AQ Agent Not Find"));
				return FALSE;
			}
			byte vc_b[MAX_COMMANDDATA];
			memset(vc_b, NULL, MAX_COMMANDDATA);
			COPYDATASTRUCT MyCDS;
			MyCDS.dwData=0x40000002;
			MyCDS.cbData = RespDatalen-1;
			memcpy(&vc_b[0], &RespData[1], MyCDS.cbData); //복사
			MyCDS.lpData = &vc_b[0];

			::SendMessage(tohwnd, WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);
			CString sendt = CTypeChangHelp::byteToHexbyteValue(vc_b, MyCDS.cbData);
			TransferMessage(sendt);
			b=TRUE;
		}
		AQDevice.ISO7816Close(); b7816Open=FALSE;
	}
	if(!b)
	{
		HWND tohwnd=::FindWindow(NULL, _T("AQ Agent"));
		if(!tohwnd)
		{
			TransferMessage(_T("AQ Agent Not Find"));
			return FALSE;
		}
		byte vc_b[MAX_COMMANDDATA];
		memset(vc_b, NULL, MAX_COMMANDDATA);
		vc_b[0]=0x15;
		COPYDATASTRUCT MyCDS;
		MyCDS.dwData=0x40000002;
		MyCDS.cbData = 1;
		MyCDS.lpData = &vc_b[0];

		::SendMessage(tohwnd, WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);
		TransferMessage(_T("SAM Connect Error"));

	}
	return b;
}
//
BOOL CAQDeviceDlg::GetISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	BOOL b = FALSE;
	if(AQDevice.ISO7816CmdResp(cmddata, len, respdata, resplen)==AQErrorCode::Any_Ok)
	{
		CString str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
		TransferMessage(str9000);
		CString str61 = str9000.Right(4);
		if(str61.Left(2).Compare(_T("61"))==0)
		{
			byte sendData[MAX_COMMANDDATA];
			int  sendDatalen=MAX_COMMANDDATA;
			sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
			if(AQDevice.ISO7816CmdResp(sendData, sendDatalen, respdata, resplen)==AQErrorCode::Any_Ok)
			{
				str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
				TransferMessage(str9000);
			}
		}
		if(str9000.Right(4).Compare(_T("9000"))==0)
		{
			b = TRUE;
		}
	}
	return b;
}
void CAQDeviceDlg::OnBnClickedWeblicense()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetWedSend32Data(4);
}

BOOL CAQDeviceDlg::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	DWORD code = pCopyDataStruct->dwData;
	DWORD cbData = pCopyDataStruct->cbData;

	byte* vc_b;
	vc_b = new byte[cbData+5];
	memset(&vc_b[0], NULL, cbData+5);
	memcpy(&vc_b[0], &cbData, 4);
	memcpy(&vc_b[4], pCopyDataStruct->lpData, cbData);

	TransferMessage(_T("CopyData Revice"));

	PostMessage(WM_IPCATOM, code, (LPARAM)vc_b);
	return CDialog::OnCopyData(pWnd, pCopyDataStruct);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQDeviceDlg::SharedEventFunc(LPVOID lpThreadParameter, byte mode, byte kind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->SharedEventMessage(mode, kind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CAQDeviceDlg::SharedEventMessage(byte mode, byte kind, byte* eventdata, int eventdatalen)
{
	switch(mode)
	{
	case SharedFuncType::cmd_nonevalue:
		{
			TransferMessage(_T("cmd resp no value"));
			switch(kind)
			{
			case AQCmdKind::NfcOpen:TransferMessage(_T("NfcOpen"));break;
			case AQCmdKind::NfcClose:TransferMessage(_T("NfcClose"));break;
			case AQCmdKind::PollingLoopStart:TransferMessage(_T("PollingLoopStart"));break;
			case AQCmdKind::PollingLoopStop:TransferMessage(_T("PollingLoopStop"));break;
			case AQCmdKind::SessionClose:TransferMessage(_T("SessionClose"));break;
			case AQCmdKind::NdefDataWrite:TransferMessage(_T("NdefDataWrite"));break;
			case AQCmdKind::Iso7816Open:TransferMessage(_T("Iso7816Open"));break;
			case AQCmdKind::Iso7816Close:TransferMessage(_T("Iso7816Close"));break;
			case AQCmdKind::NfcIp1Send:TransferMessage(_T("NfcIp1Send"));break;
			case AQCmdKind::NppServer:TransferMessage(_T("NppServer"));break;
			case AQCmdKind::NppClient:TransferMessage(_T("NppClient"));break;
			case AQCmdKind::MifareAuth:TransferMessage(_T("MifareAuth"));break;
			case AQCmdKind::MifareWrite:TransferMessage(_T("MifareWrite"));break;
			case AQCmdKind::FwUpdateRequest:TransferMessage(_T("FwUpdateRequest"));break;
			case AQCmdKind::SerialNumberWrite:TransferMessage(_T("SerialNumberWrite"));break;
			case AQCmdKind::SoftReset:TransferMessage(_T("SoftReset"));break;
			}
		}break;
	case SharedFuncType::cmd_value:
		{
			TransferMessage(_T("cmd resp value"));
			switch(kind)
			{
			case AQCmdKind::ReadReaderVersion:TransferMessage(_T("ReadReaderVersion"));break;
			case AQCmdKind::NdefDataRead:TransferMessage(_T("NdefDataRead"));break;
			case AQCmdKind::NfcApduCmdResp:TransferMessage(_T("NfcApduCmdResp"));break;
			case AQCmdKind::Iso7816ApduCmdResp:TransferMessage(_T("Iso7816ApduCmdResp"));break;
			case AQCmdKind::FelicaCmdResp:TransferMessage(_T("FelicaCmdResp"));break;
			case AQCmdKind::JewelTopazCmdResp:TransferMessage(_T("JewelTopazCmdResp"));break;
			case AQCmdKind::Iso15693CmdResp:TransferMessage(_T("Iso15693CmdResp"));break;
			case AQCmdKind::MifareRead:TransferMessage(_T("MifareRead"));break;
			case AQCmdKind::SerialNumberRead:TransferMessage(_T("SerialNumberRead"));break;
			case AQCmdKind::AqSamInit:TransferMessage(_T("AqSamInit"));break;
			case AQCmdKind::AqSamVerify:TransferMessage(_T("AqSamVerify"));break;
			}
		}break;
	case SharedFuncType::event_reader:
		{
			TransferMessage(_T("event_reader"));
			switch(kind)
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
			case AQEventReaderKind::DelayConnectSuccess:
				{
					TransferMessage(_T("DelayConnectSuccess"));
				}break;
			case AQEventReaderKind::DelayConnectFailed:
				{
					TransferMessage(_T("DelayConnectFailed"));
				}break;
			}
		}break;
	case SharedFuncType::event_p2p:
		{
			TransferMessage(_T("event_p2p"));
			switch(kind)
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
				}break;
			case AQEventP2PKind::Llcp_Activated:
				{
					TransferMessage(_T("Llcp_Activated(Taget detect)"));
				}break;
			case AQEventP2PKind::Llcp_DeActivated:
				{
					TransferMessage(_T("Llcp_DeActivated(Taget Lost)"), TMFlagL::TMFL_0, TMFlagH::TMFH_7);
				}break;
			case AQEventP2PKind::DelayConnectSuccess:
				{
					TransferMessage(_T("DelayConnectSuccess"));
				}break;
			case AQEventP2PKind::DelayConnectFailed:
				{
					TransferMessage(_T("DelayConnectFailed"));
				}break;
			}
		}break;
	case SharedFuncType::event_card:
		{
			TransferMessage(_T("event_card"));
			switch(kind)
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
			case AQEventCardKind::DelayConnectSuccess:
				{
					TransferMessage(_T("DelayConnectSuccess"));
				}break;
			case AQEventCardKind::DelayConnectFailed:
				{
					TransferMessage(_T("DelayConnectFailed"));
				}break;
			}
		}break;
	}
	return 0;
}
void CAQDeviceDlg::OnBnClickedSharedcmd()
{
	if(sharedstate==AQErrorCode::Any_Ok)
	{
		// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
		AQErrorCode::Enum error = AQDevice.SharedCommand(AQCmdKind::NppServer, 0, 0);
		switch(error)
		{
		case AQErrorCode::Any_Ok: TransferMessage(_T("Any_Ok"));
			break;
		}
	}
}
void CAQDeviceDlg::TMoneyDataRead()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	if(Tmoney.AppletSelect(sendData, sendDatalen))
	{
		CString SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
		TransferMessage(SendString);
		if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
		{
			byte balancenum = 0x01;
			CString inq = _T("");
			while(TRUE)
			{
				sendDatalen=MAX_COMMANDDATA;
				if(Tmoney.ReadRecord(balancenum, sendData, sendDatalen))
				{
					SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
					TransferMessage(SendString);
					if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
					{
						TransferMessage(_T("거래내역조회 성공"));
						balancenum += 0x01;
						TrafficDataParser(RespData, RespDatalen, inq);
					}
					else
					{
						TransferMessage(inq);
						break;
					}
				}
			}

		}
	}
}
BOOL CAQDeviceDlg::GetNfcApduCmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	BOOL b = FALSE;
	if(AQDevice.NfcApduCommand(cmddata, len, respdata, resplen)==AQErrorCode::Any_Ok)
	{
		CString str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
		TransferMessage(str9000);
		CString str61 = str9000.Right(4);
		if(str61.Left(2).Compare(_T("61"))==0)
		{
			byte sendData[MAX_COMMANDDATA];
			int  sendDatalen=MAX_COMMANDDATA;
			CString resp61Str =  _T("00C00000");
			sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
			if(AQDevice.NfcApduCommand(sendData, sendDatalen, respdata, resplen)==AQErrorCode::Any_Ok)
			{
				str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
				TransferMessage(str9000);
			}
		}
		if(str9000.Right(4).Compare(_T("9000"))==0)
		{
			b = TRUE;
		}
	}
	return b;
}
void CAQDeviceDlg::TMoneyBalance()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	if(Tmoney.AppletSelect(sendData, sendDatalen))
	{
		CString SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
		TransferMessage(SendString);
		if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
		{
			sendDatalen=MAX_COMMANDDATA;
			if(Tmoney.ReadBalance(sendData, sendDatalen))
			{
				SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
				TransferMessage(SendString);
				if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
				{
					TransferMessage(_T("잔액조회 성공"));
				}
			}
		}
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CAQDeviceDlg::TrafficDataParser(byte* data, int len, CString& trafficdata)
{
	trafficdata+= TMoneyBCDDateParser(&data[26], 7);
	trafficdata+= _T(",");
	trafficdata+= TMoneyDataParser(&data[0], 1);
	trafficdata+= _T(",");
	trafficdata+= TMoneyDataParser(&data[2], 4);
	trafficdata+= _T(",");
	trafficdata+= TMoneyDataParser(&data[10], 4);
	trafficdata+= _T(";");
	return TRUE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CString CAQDeviceDlg::TMoneyDataParser(byte* data, int len)
{
	int result = 0;   
	for (int i= 0, point = len-1; i < len; i++, point--)
	{
		result |= (data[i] & (int)0xFF)<<8*point;   
	}
	CString returnvalue;
	returnvalue.Format(_T("%d"), result);
	return returnvalue;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CString CAQDeviceDlg::TMoneyBCDDataParser(byte* data, int len)
{
	CString returnvalue=_T("");
	for (int i= 0; i < len; i++)
	{
		LONG64 result = 0;
		CString str;
		result += (data[i] >> 4) * 10; 
		result += (data[i] & 0x0F); 
		str.Format(_T("%d"), result);
		returnvalue+=str;
	}
	return returnvalue;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CString CAQDeviceDlg::TMoneyBCDDateParser(byte* data, int len)
{
	CString returnvalue=_T("");
	if(data[0]==0x0F)
	{
		int yyyy= 0, MM= 0, dd= 0, hh= 0, mm= 0, ss = 0;

		CString strdata;;
		yyyy += (data[0]>>4) * 1000;
		yyyy += (data[0] & 0x0f) * 100;
		yyyy += (data[1]>>4) * 10;
		yyyy += (data[1] & 0x0f);
		strdata.Format(_T("%04d"), yyyy);
		returnvalue+=strdata;
		returnvalue+=_T("-");

		MM += (data[2]>>4) * 10;
		MM += (data[2] & 0x0f);
		strdata.Format(_T("%02d"), MM);
		returnvalue+=strdata;
		returnvalue+=_T("-");

		dd += (data[3]>>4) * 10;
		dd += (data[3] & 0x0f);
		strdata.Format(_T("%02d"), dd);
		returnvalue+=strdata;
		returnvalue+=_T("-");

		hh += (data[4]>>4) * 10;
		hh += (data[4] & 0x0f);
		strdata.Format(_T("%02d"), hh);
		returnvalue+=strdata;
		returnvalue+=_T("-");

		mm += (data[5]>>4) * 10;
		mm += (data[5] & 0x0f);
		strdata.Format(_T("%02d"), mm);
		returnvalue+=strdata;
		returnvalue+=_T("-");

		ss += (data[6]>>4) * 10;
		ss += (data[6] & 0x0f);
		strdata.Format(_T("%02d"), ss);
		returnvalue+=strdata;
	}
	else
	{
		returnvalue=_T("0000-00-00-00-00-00");
	}
	return returnvalue;
}