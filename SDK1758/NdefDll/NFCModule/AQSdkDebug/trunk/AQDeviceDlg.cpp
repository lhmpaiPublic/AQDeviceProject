
// AQDeviceDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "AQDevice.h"
#include "AQDeviceDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CString SamCmdListString[]=
{
	"5F8AC2D2DC870D71091C6A02595F999B"
};
//
#define WM_IPCATOM WM_APP + 11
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
	DDX_Control(pDX, IDC_COMBO_PARAMETER, m_getParametervalue);
}

BEGIN_MESSAGE_MAP(CAQDeviceDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUT_POLLINGSTART, &CAQDeviceDlg::OnBnClickedButPollingstart)
	ON_BN_CLICKED(IDC_BUT_POLLINGSTOP, &CAQDeviceDlg::OnBnClickedButPollingstop)
	ON_BN_CLICKED(IDC_BUT_NDEFDATAWRITE, &CAQDeviceDlg::OnBnClickedButNdefdatawrite)
	ON_BN_CLICKED(IDC_BUT_SAMCOUNT, &CAQDeviceDlg::OnBnClickedButSamcount)
	ON_BN_CLICKED(IDC_BUT_AQSAMAUTH, &CAQDeviceDlg::OnBnClickedButAqsamauth)
	ON_BN_CLICKED(IDC_BUT_GETPARAMETER, &CAQDeviceDlg::OnBnClickedButGetparameter)
	ON_BN_CLICKED(IDC_BUT_FIRMWAREUPDATE, &CAQDeviceDlg::OnBnClickedButFirmwareupdate)
END_MESSAGE_MAP()


// CAQDeviceDlg 메시지 처리기

// #include <locale.h>
// #include <wctype.h>
HWND ghWnd=NULL;
BOOL CAQDeviceDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	//char * ch = _com_util::ConvertBSTRToString(L"한글깨짐현상");
	//::CoTaskMemAlloc()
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

	//AfxSetAllocStop(1221);

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	ghWnd = m_hWnd;
	//
	AQDevice = CDeviceCmd::getInstance();
	AQErrorCode::Enum bAQStart = AQDevice->initAQNFC(this);
	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
			DebugWrite(_T("NFC Ok"));
			char versionbuff[20];
			int versionlen = 20;
			memset(&versionbuff[0], 0, 20);
			AQDevice->AQDeviceVersion((byte*)&versionbuff[0], versionlen);
			CString str;
			str.Format("버전:%s",versionbuff);
			SetWindowText(str);
		}
		break;
	case AQErrorCode::Any_E_NotNfcOpen:
		{
			DebugWrite(_T("NFC Open Error"));
		}
		break;
	case AQErrorCode::Any_E_NotSerialPort:
		{
			DebugWrite(_T("Serial Potr Error"));
		}
	case AQErrorCode::Any_FWUpdateReady:
		{
			DebugWrite(_T("FWUpdate Ready"));
		}
		break;
	default:
		{
			MessageBox(_T("AQNFC Error"), _T("Error"), MB_OK);
			WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
			PostMessage(WM_COMMAND, wparam);
			return FALSE;
		}break;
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

	m_getParametervalue.SetItemHeight(-1,25);
	m_getParametervalue.AddString("getparametercmdreader_typea_dataratemax");
	m_getParametervalue.AddString("getparametercmdreader_typea_uid");
	m_getParametervalue.AddString("getparametercmdreader_typea_sak");
	m_getParametervalue.AddString("getparametercmdreader_typea_atqa");
	m_getParametervalue.AddString("getparametercmdreader_typea_aplicationdata");
	m_getParametervalue.AddString("getparametercmdreader_typea_fwisfgt");
	m_getParametervalue.AddString("getparametercmdreader_typeb_higherlayerresponse");
	m_getParametervalue.AddString("getparametercmdreader_typeb_afi");
	m_getParametervalue.AddString("getparametercmdreader_typeb_pup");
	m_getParametervalue.AddString("getparametercmdreader_typeb_applicationdata");
	m_getParametervalue.AddString("getparametercmdreader_typeb_higherlayerdata");
	m_getParametervalue.AddString("getparametercmdreader_pelica_systemcode");
	m_getParametervalue.AddString("getparametercmdreader_pelica_polreqsyscode");
	m_getParametervalue.AddString("getparametercmdreader_pelica_currentidm");
	m_getParametervalue.AddString("getparametercmdreader_pelica_currentpmm");
	m_getParametervalue.SetCurSel(0);

	strMaxData = _T("");
	strSettingLength = 0;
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
	AQDevice->ReleaseInstance();
}

DWORD WINAPI CAQDeviceDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
//byte FelicaData[]={0x00, 0xFF, 0xFF, 0x01, 0x00};
byte FelicaData[]={0xFF, 0x00, 0x06, 0x00, 0xFF, 0xFF, 0x01, 0x00};
DWORD  CAQDeviceDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			DebugWrite(_T("Card Detect"));
			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
					DebugWrite(_T("TypeA Card Detect"));
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					AQErrorCode::Enum error;
					DebugWrite(_T("MifareEtcTag Card Detect"));
					// 받은 데이터 길이
					byte RespData[MAX_COMMANDDATA];
					//받은 데이터 길이
					int Resplen=MAX_COMMANDDATA;
					memset(&RespData[0], NULL, Resplen);
					int datapos = 0;
					for (int i = 4; i <= 12; i+=4)
					{
						error = AQDevice->MIFARERead(0, i, &RespData[datapos], Resplen);
						datapos+=Resplen;
					}
					if(error==AQErrorCode::Any_Ok)
					{
						UINT len = RespData[1];
						byte* data = new byte[len+5];
						ZeroMemory(data, len+5);
						memcpy(&data[0], &len, 4);
						memcpy(&data[4], &RespData[2], len);
						PostMessage(WM_IPCATOM,MAKEWPARAM(0, 6),(LPARAM)data);
					}
				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
					DebugWrite(_T("Mifare1k4k Card Detect"));										
				}break;
			case ReaderModeDiscovered::TypeB:
				{
					DebugWrite(_T("TypeB Card Detect"));
				}break;
			case ReaderModeDiscovered::Felica:
				{
					DebugWrite(_T("Felica Card Detect"));
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					DebugWrite(_T("Iso15693 Card Detect"));
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			DebugWrite(_T("TargetEventLost"));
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
			DebugWrite(_T("NfcActivated"));
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			DebugWrite(_T("NfcDeactivated"));
		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			DebugWrite(_T("NfcReciveData"));
		}break;
	case AQEventP2PKind::NfcNppData:
		{
			CString MsgTagLost = _T("NfcNppData");

			if(eventdatalen>=0)
			{
// 				byte Parserbuf[MAX_COMMANDDATA];
// 				memset(Parserbuf, 0, MAX_COMMANDDATA);
// 				memcpy(&Parserbuf[0], eventdata, eventdatalen);

				//길이 카피
				int ndeflen=0;
				byte bklen[4];
				//임시 예외처리
				bklen[3] =  eventdata[0];
				bklen[2] =  eventdata[1];
				bklen[1] =  eventdata[2];
				bklen[0] =  eventdata[3];
				memcpy(&ndeflen, bklen, 4);
				byte* data = new byte[ndeflen+5];
				ZeroMemory(data, ndeflen+5);
				memcpy(&data[0], &ndeflen, 4);
				memcpy(&data[4], &eventdata[4], ndeflen);
				PostMessage(WM_IPCATOM,MAKEWPARAM(0, 6),(LPARAM)data);

// 				byte buf[MAX_COMMANDDATA];
// 				memset(buf, 0, MAX_COMMANDDATA);
// 				memcpy(buf, &data[4], ndeflen);
			}
		}break;                                                                    
	case AQEventP2PKind::Llcp_Activated:
		{
			DebugWrite(_T("Llcp_Activated"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			DebugWrite(_T("Llcp_DeActivated"));
			PostMessage(WM_IPCATOM,MAKEWPARAM(0, AQEventP2PKind::Llcp_DeActivated),0);
		}break;
	default:
		{
			DebugWrite(_T("default"));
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
			DebugWrite(_T("FieldOn"));
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			DebugWrite(_T("CardDeactivated"));
		}break;
	case AQEventCardKind::CardActivated:
		{
			DebugWrite(_T("CardActivated"));
		}break;
	case AQEventCardKind::FieldOff:
		{
			DebugWrite(_T("FieldOff"));
		}break;
	case AQEventCardKind::Transaction:
		{
			DebugWrite(_T("Card data Transfer Complet"));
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
			DebugWrite(_T("FirmUpate_Start"));
		}break;
	case FirmUpdateEventKind::FirmUpate_Run:
		{
			CString str;
			str.Format(_T("FirmUpate_Run : %s"), (char*) eventdata);
			DebugWrite(str);
		}break;
	case FirmUpdateEventKind::FirmUpate_Stop:
		{
			DebugWrite(_T("FirmUpate_Stop"));
		}break;
	case FirmUpdateEventKind::FirmUpate_BinFileLoad:
		{
			DebugWrite(_T("FirmUpate_BinFileLoad"));
		}break;
	case FirmUpdateEventKind::FirmUpate_UpdateComplet:
		{
			DebugWrite(_T("FirmUpate_UpdateComplet"));
			PostMessage(WM_IPCATOM,MAKEWPARAM(0, 9), 0);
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
			AQErrorCode::Enum ErrCheck = AQDevice->SetNFCReaderMode(ReaderEventFunc, ReaderType);
			switch(ErrCheck)
			{
			case AQErrorCode::Any_Ok:
				{
					DebugWrite(_T("Reader Mode Start Ok"));
				}break;
			case AQErrorCode::Any_E_NotNfcOpen:
				{
					DebugWrite(_T("NFC Not Open"));
				}break;
			case AQErrorCode::Any_FWUpdateReady:
				{
					DebugWrite(_T("FWUpdateReady"));
				}break;
			}
		}
		break;
		//p2p mode
	case 1:
		{
			//Call back Function Setting
			AQErrorCode::Enum ErrCheck = AQDevice->SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_424Kactive);
			switch(ErrCheck)
			{
			case AQErrorCode::Any_Ok:
				{
					DebugWrite(_T("P2p Mode Start Ok"));
					ErrCheck = AQDevice->NPPServer();
					switch(ErrCheck)
					{
					case AQErrorCode::Any_Ok:
						{
							DebugWrite(_T("P2p Server Ok"));

						}break;
					}
				}break;
			case AQErrorCode::Any_E_NotNfcOpen:
				{
					DebugWrite(_T("NFC Not Open"));
				}break;
			case AQErrorCode::Any_FWUpdateReady:
				{
					DebugWrite(_T("FWUpdateReady"));
				}break;
			}
		}
		break;
		// card mode
	case 2:
		{
			//Call back Function Setting
			AQErrorCode::Enum ErrCheck = AQDevice->SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Hostcard);
			switch(ErrCheck)
			{
			case AQErrorCode::Any_Ok:
				{
					DebugWrite(_T("Card Mode Start Ok"));
				}break;
			case AQErrorCode::Any_E_NotNfcOpen:
				{
					DebugWrite(_T("NFC Not Open"));
				}break;
			case AQErrorCode::Any_FWUpdateReady:
				{
					DebugWrite(_T("FWUpdateReady"));
				}break;
			}
		}
		break;
	}
	
}

void CAQDeviceDlg::OnBnClickedButPollingstop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQDevice->PollingStop();
	DebugWrite(_T("Mode Stop"));
}

void CAQDeviceDlg::OnBnClickedButNdefdatawrite()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//CString p2pdata = _T("MIMEAPP,aq-contents,phone-ctrl");
	//CString TagSample = _T("URLN,http://www.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890,http://www.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890,http://www.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890.12345678901234567890123456789012345678901234567890");
	CString TagSample = _T("URLN,http://www.naver.com,http://www.google.co.kr"); 
	AQErrorCode::Enum error = AQDevice->AQDeviceNFCData(TagSample.GetBuffer(0), TagSample.GetLength());
	if(error == AQErrorCode::Any_Ok)
	{
		DebugWrite(_T("P2p Client Ok"));
	}
// 	CString googleuri = "http://www.google.co.kr";
// 	//AQDevice->NDEFDataWrite((byte*)googleuri.GetBuffer(), googleuri.GetLength());
// 	AQErrorCode::Enum error = AQDevice->ActiveUriDataWrite(NfcHeader::header_full, (byte*)googleuri.GetBuffer() , googleuri.GetLength());
	switch(error)
	{
	case AQErrorCode::Any_Ok:DebugWrite(_T("write ok"));
		break;
	case AQErrorCode::Any_E_SamCount:DebugWrite(_T("Sam Count!!"));
		break;
	case AQErrorCode::Any_E_SamExpired:DebugWrite(_T("Sam Expired!!"));
		break;
	case AQErrorCode::Any_E_SamLicense:DebugWrite(_T("Sam License!!"));
		break;
	case AQErrorCode::Any_E_SamInvalid:DebugWrite(_T("Sam Invalid!!"));
		break;
	case AQErrorCode::Any_E_SamEmpty:DebugWrite(_T("Sam Empty!!"));
		break;
	case AQErrorCode::Any_E_SamInvalidLicense:DebugWrite(_T("Sam License Invalid!!"));
		break;
	}
}
void CAQDeviceDlg::OnBnClickedButSamcount()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int samcount=0;
	AQErrorCode::Enum error = AQDevice->GetSamCount(1, samcount);
	CString str;
	str.Format("SAM Count : %X", (DWORD)samcount);
	DebugWrite(str);
}

void CAQDeviceDlg::OnBnClickedButAqsamauth()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString cmdData;
	int cmdBytelen=MAX_PATH;
	int recvlen=MAX_PATH;
	byte cmdByteData[MAX_PATH];
	byte cmdRecvData[MAX_PATH];
	AQErrorCode::Enum error = AQDevice->AQAuthSamInit(cmdRecvData, recvlen);
	if(error==AQErrorCode::Any_Ok)
	{
		CString str;
		str.Format("Resp Data : %s", CTypeChangHelp::byteToHexbyteValue(cmdRecvData, recvlen));
		DebugWrite(str);
		cmdBytelen = CTypeChangHelp::ChangeHexCord(SamCmdListString[0], &cmdByteData[0], cmdBytelen);
		AQErrorCode::Enum error = AQDevice->AQAuthVerify(&cmdByteData[0], cmdBytelen, cmdRecvData, recvlen);
		if(error==AQErrorCode::Any_Ok)
		{
			str="";
			str.Format("Resp Data : %s", CTypeChangHelp::byteToHexbyteValue(cmdRecvData, recvlen));
			DebugWrite(str);
		}
	}
}
//--------------------------------------------------------------
//|
//|디버그 출력
//|
//---------------------------------------------------------------
void  CAQDeviceDlg::DebugWrite(CString dat)
{
	UINT len = dat.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], dat.GetBuffer(0), len);
	PostMessage(WM_IPCATOM,MAKEWPARAM(0, 5),(LPARAM)data);
}
void CAQDeviceDlg::OnBnClickedButGetparameter()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString str;
	int recvlen=MAX_PATH;
	byte cmdRecvData[MAX_PATH];
	GetParameterCmdType::Enum param;
	switch (m_getParametervalue.GetCurSel())
	{
	case 0: param = GetParameterCmdType::getparametercmdreader_typea_dataratemax; break;
	case 1: param = GetParameterCmdType::getparametercmdreader_typea_uid; break;
	case 2: param = GetParameterCmdType::getparametercmdreader_typea_sak; break;
	case 3: param = GetParameterCmdType::getparametercmdreader_typea_atqa; break;
	case 4: param = GetParameterCmdType::getparametercmdreader_typea_aplicationdata; break;
	case 5: param = GetParameterCmdType::getparametercmdreader_typea_fwisfgt; break;
	case 6: param = GetParameterCmdType::getparametercmdreader_typeb_pup; break;
	case 7: param = GetParameterCmdType::getparametercmdreader_typeb_applicationdata; break;
	case 8: param = GetParameterCmdType::getparametercmdreader_typeb_higherlayerdata; break;
	case 9: param = GetParameterCmdType::getparametercmdreader_pelica_systemcode; break;
	case 10: param = GetParameterCmdType::getparametercmdreader_pelica_polreqsyscode; break;
	case 11: param = GetParameterCmdType::getparametercmdreader_pelica_currentidm; break;
	case 12: param = GetParameterCmdType::getparametercmdreader_pelica_currentpmm; break;
	}
	AQErrorCode::Enum error = AQDevice->GetParameter(param, cmdRecvData, recvlen);
	if(error==AQErrorCode::Any_Ok)
	{
		str="";
		str.Format("Resp Data : %s", CTypeChangHelp::byteToHexbyteValue(cmdRecvData, recvlen));
		DebugWrite(str);
	}
}

void CAQDeviceDlg::OnBnClickedButFirmwareupdate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQDevice->SetFirmwareUpdateMode(FirmwareUpdateEventFunc, "uart_int.v0.45.1758.bin", 23);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CAQDeviceDlg::OnIpcAtomMessage(WPARAM wParam, LPARAM lParam)
{
	AQErrorCode::Enum error;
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

			switch(NfcMode&0xF0)
			{
			case AQNfcStartMode::CardMode:
				{
					error = AQDevice.AQDeviceNFCData((char*)vc_b, MAX_COMMANDDATA);
					if(error==AQErrorCode::Any_Ok)
					{
						TransferMessage(_T("Card Mode Data Write 성공"));
					}
					else
					{
						TransferMessage(_T("Card Mode Data Write 실패"));
					}
				}break;
			case AQNfcStartMode::P2PMode:
				{
					error = AQDevice.AQDeviceNFCData((char*)vc_b, MAX_COMMANDDATA);
					if(error==AQErrorCode::Any_Ok)
					{
						bP2pClientMode = TRUE;
						TransferMessage(_T("P2P Client Mode Data Write 성공"));
					}
					else
					{
						bP2pClientMode = FALSE;
						TransferMessage(_T("P2P Client Mode Data Write 실패"));
					}
				}break;
			default:
				{
					TransferMessage(_T("write 가능한 Mode가 아니다"));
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
			strvalue.Format(_T("받은Hex Data : %s"), CTypeChangHelp::byteToHexbyteValue(&vc_b[pos], lenless));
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
				}

				TransferMessage(_T("MifareEtcTag"));
				//타입 카드 Read 했을 경우
				int lenless = RespData[1];
				int pos = 2;

				CString strvalue;
				strvalue.Format(_T("받은Hex Data : %s"), CTypeChangHelp::byteToHexbyteValue(&RespData[pos], lenless));
				TransferMessage(strvalue);

				while (TRUE)
				{
					int temppos = 0;
					byte ParserTemp11[MAX_COMMANDDATA];
					int ParserTemp11len=MAX_COMMANDDATA;
					AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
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

			CString str(vc_b);
			if(str.Compare(_T("Llcp_DeActivated"))==0)
			{
				switch(NfcMode&0xF0)
				{
				case AQNfcStartMode::P2PMode:
					{
						if(bP2pClientMode)
						{
							CString TagSample = _T("URLN,secnfc://,ad:galaxy note");
							TransferMessage(TagSample, TMFlagL::TMFL_0, TMFlagH::TMFH_2);
						}
						else
						{
							//P2P 서버모드 세팅
							AQErrorCode::Enum error = AQDevice.NPPServer();
							if(error == AQErrorCode::Any_Ok)
							{
								TransferMessage(_T("P2P Server Ok"));

							}
							else
							{
								TransferMessage(_T("P2P Server Fail"));
							}
						}
					}break;
				}
			}
		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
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