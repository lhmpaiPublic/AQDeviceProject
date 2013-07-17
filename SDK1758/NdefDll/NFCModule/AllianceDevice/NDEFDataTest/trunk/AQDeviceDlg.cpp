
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
}

BEGIN_MESSAGE_MAP(CAQDeviceDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	//프로세서 간 통신
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CAQDeviceDlg 메시지 처리기
byte Temp11[MAX_COMMANDDATA];
int Temp11len=MAX_COMMANDDATA;
TCHAR* UriNdefDataString = _T("URLBASE,http://aqtouch.com/");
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

	char* findchar = strstr(UriNdefDataString, "http://aqtouch.com");
// 	if(findchar == NULL)
// 		return TRUE;
	//NFC 초기화 함수

	//EXE에서 상태 스트링 Log 출력 폴더
	GAFileStream::FolderMake(_T("EXEFileLogMessage"));
	bAQStart = AQErrorCode::Any_E_NotLoadLib;
	if(initAQNafcModeul())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
		//Call back Function Setting
		AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataCardWrite(UriNdefDataString, MAX_COMMANDDATA, CardEventFunc, AQPollingCardType::Card_Hostcard);
		CString str;
		str.Format(_T("Errorcode : %x"), ErrCheck);
		TransferMessage(str);
		switch(ErrCheck)
		{
		case AQErrorCode::Any_Ok:
			{
				TransferMessage(_T("===========Card Mode===================="));
				TransferMessage(_T("Card Mode Ok && Data Write 성공"));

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
		case AQErrorCode::Any_E_UrlCheck:
			{
				TransferMessage(_T("Url Check Error"));
			}break;
		default:
			{
				TransferMessage(_T("Card Setting Error"));
			}break;
		}
	}
	else
	{
		TransferMessage(_T("NfcStart FILED"));
	}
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

			GAFileStream::DebugWriteFile(str+_T("\r\n"));

		}break;
	}
	return S_OK;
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
		AQDevice.Release(); bAQStart=AQErrorCode::Any_E_NotLoadLib;
	}
	else if(bAQStart==AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("NFC Open State"));
		return TRUE;
	}
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this, _T("lic.dat"));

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
