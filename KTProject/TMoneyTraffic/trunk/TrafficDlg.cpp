
// TrafficDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "Traffic.h"
#include "TrafficDlg.h"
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


// CTrafficDlg 대화 상자




CTrafficDlg::CTrafficDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTrafficDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTrafficDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
}

BEGIN_MESSAGE_MAP(CTrafficDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	//프로세서 간 통신
	ON_WM_DESTROY()
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	ON_WM_COPYDATA()
	ON_BN_CLICKED(IDC_BALANCE, &CTrafficDlg::OnBnClickedBalance)
	ON_BN_CLICKED(IDC_TRAFFICDATA, &CTrafficDlg::OnBnClickedTrafficdata)
END_MESSAGE_MAP()


// CTrafficDlg 메시지 처리기
BOOL CTrafficDlg::OnInitDialog()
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

	DataSelect = TrafficKind::None;

	//NFC 초기화 함수
	if(initAQNafcModeul())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
	}
	else
	{
		TransferMessage(_T("NfcStart FILED"));
	}


	strMaxData = _T("");
	strSettingLength = 0;
	NfcMode=AQNfcStartMode::Mode_None;
	//
	b7816Open = FALSE;
	//EXE에서 상태 스트링 Log 출력 폴더
	GAFileStream::FolderMake(_T("EXEFileLogMessage"));
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CTrafficDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CTrafficDlg::OnPaint()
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
HCURSOR CTrafficDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CTrafficDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
 	if(bAQStart==AQErrorCode::Any_Ok)
 		AQNfcModule.Release();

	_CrtMemDumpAllObjectsSince(0); 
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CTrafficDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CTrafficDlg* mdlg = (CTrafficDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CTrafficDlg::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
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
			AQNfcModule.PollingStop();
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
DWORD WINAPI CTrafficDlg::GeneralEventFunc(LPVOID lpThreadParameter, GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
{
	CTrafficDlg* mdlg = (CTrafficDlg*)lpThreadParameter;
	return mdlg->GeneralEventMessage(kind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CTrafficDlg::GeneralEventMessage(GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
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
						AQNfcModule.TrafficVersion((byte*)&versionbuff[0], versionlen);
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
DWORD WINAPI CTrafficDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CTrafficDlg* mdlg = (CTrafficDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CTrafficDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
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
					switch(DataSelect)
					{
					case TrafficKind::Balance:
						{
							TMoneyBalance();
						}break;
					case TrafficKind::TrafficData:
						{
							TMoneyDataRead();
						}break;
					}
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
					error = AQNfcModule.MIFARERead(0, 4, &RespData[datapos], Resplen);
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
							error = AQNfcModule.MIFARERead(0, i, &RespData[datapos], Resplen);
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
							AQErrorCode::Enum er = AQNfcModule.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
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
					switch(DataSelect)
					{
					case TrafficKind::Balance:
						{
							TMoneyBalance();
						}break;
					case TrafficKind::TrafficData:
						{
							TMoneyDataRead();
						}break;
					}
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
DWORD WINAPI CTrafficDlg::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	CTrafficDlg* mdlg = (CTrafficDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CTrafficDlg::P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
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
					AQErrorCode::Enum er = AQNfcModule.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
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

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CTrafficDlg::AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag)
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

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CTrafficDlg::OnIpcAtomMessage(WPARAM wParam, LPARAM lParam)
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
			AQErrorCode::Enum error = AQNfcModule.PollingStop();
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
			AQErrorCode::Enum error = AQNfcModule.AQNfcDelayNfcOpen(GeneralEventFunc, 1000);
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
void CTrafficDlg::SetListBoxHorizonalScroll()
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
CString CTrafficDlg::byteToHexbyteValue(byte* data, int len) 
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
void  CTrafficDlg::TransferMessage(CString dat, TMFlagL::Enum Wparaml, TMFlagH::Enum Wparamh)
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
void  CTrafficDlg::TransferMessage(void* dat, int len, TMFlagL::Enum Wparaml, TMFlagH::Enum Wparamh)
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
BOOL CTrafficDlg::initAQNafcModeul(BOOL bResetDll)
{
	if(bResetDll==TRUE )
	{
		AQNfcModule.Release(); bAQStart=AQErrorCode::Any_E_Resp;
	}
	else if(bAQStart==AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("NFC Open State"));
		return TRUE;
	}
#ifdef _LOGFILE
	bAQStart = AQNfcModule.initTrafficCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this, _T("lic.dat"));

#elif _DEBUG
	bAQStart = AQNfcModule.initTrafficCmd(m_hWnd, _T("AQdeviceDll_Debug.dll"), this, _T("lic.dat"));
#else
	bAQStart = AQNfcModule.initTrafficCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this, _T("lic.dat"));
#endif

	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("NFC Ok"));
			char versionbuff[20];
			int versionlen = 20;
			memset(&versionbuff[0], 0, 20);
			AQNfcModule.TrafficVersion((byte*)&versionbuff[0], versionlen);
			CString str;
			str.Format("버전:%s",versionbuff);
			TransferMessage(str);
			byte serialnum[MAX_COMMANDDATA];
			int serialnumlen = MAX_COMMANDDATA;
			AQNfcModule.SERIALNumberRead(serialnum, serialnumlen);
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
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CTrafficDlg::CardModeTagWrite(CString strMsg)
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
		AQErrorCode::Enum ErrCheck = AQNfcModule.TrafficNFCDataCardWrite((char*)strMsg.GetBuffer(0), MAX_COMMANDDATA, CardEventFunc, AQPollingCardType::Card_Hostcard);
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
BOOL CTrafficDlg::P2PClientModeTagWrite(CString strMsg)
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
		AQErrorCode::Enum ErrCheck = AQNfcModule.TrafficNFCDataP2PWrite((char*)strMsg.GetBuffer(0), MAX_COMMANDDATA, P2pEventFunc,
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
BOOL CTrafficDlg::P2PServerMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	TransferMessage(_T("===========P2P Server Mode===================="));
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQNfcModule.TrafficNFCDataP2PServer(P2pEventFunc,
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
BOOL CTrafficDlg::T_MoneyTrafficCardMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	TransferMessage(_T("===========Reader traffic Mode===================="));
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQNfcModule.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_TypeA|AQPollingReaderType::Reader_TypeB);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("Traffic Mode Start Ok"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("Traffic Mode Start Fail"));
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CTrafficDlg::ReaderModeAtypeMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
TransferMessage(_T("===========Reader Atype Mode===================="));
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQNfcModule.SetNFCReaderMode(ReaderEventFunc,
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
BOOL CTrafficDlg::ReaderModeBtypeMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQNfcModule.SetNFCReaderMode(ReaderEventFunc,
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
BOOL CTrafficDlg::ReaderModeFelicaMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQNfcModule.SetNFCReaderMode(ReaderEventFunc,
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
BOOL CTrafficDlg::ReaderModeISO15693Mode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQNfcModule.SetNFCReaderMode(ReaderEventFunc,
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

byte websend16[] = {0x00, 0x94, 0x00, 0x00, 0x10};
CString websend16Str = _T("0094000010");

BOOL CTrafficDlg::GetISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	BOOL b = FALSE;
	if(AQNfcModule.ISO7816CmdResp(cmddata, len, respdata, resplen)==AQErrorCode::Any_Ok)
	{
		CString str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
		TransferMessage(str9000);
		CString str61 = str9000.Right(4);
		if(str61.Left(2).Compare(_T("61"))==0)
		{
			byte sendData[MAX_COMMANDDATA];
			int  sendDatalen=MAX_COMMANDDATA;
			sendDatalen = CTypeChangHelp::ChangeHexCord(resp61Str+str9000.Right(2), sendData, sendDatalen);
			if(AQNfcModule.ISO7816CmdResp(sendData, sendDatalen, respdata, resplen)==AQErrorCode::Any_Ok)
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

BOOL CTrafficDlg::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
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
void CTrafficDlg::TMoneyDataRead()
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
BOOL CTrafficDlg::GetNfcApduCmdResp(byte* cmddata, int len, byte* respdata, int& resplen, AQErrorCode::Enum ECodeCheck)
{
	BOOL b = FALSE;
	AQErrorCode::Enum ECode = AQNfcModule.NfcApduCommand(cmddata, len, respdata, resplen);
	if(ECode==AQErrorCode::Any_Ok)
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
			if(AQNfcModule.NfcApduCommand(sendData, sendDatalen, respdata, resplen)==AQErrorCode::Any_Ok)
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
	else if(ECode==ECodeCheck)
	{
		if(resplen)
		{
			CString str9000 = CTypeChangHelp::byteToHexbyteValue(respdata, resplen);
			TransferMessage(str9000);
		}
		b = TRUE;
	}
	return b;
}
void CTrafficDlg::TMoneyBalance()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	if(Tmoney.AppletSelect(sendData, sendDatalen))
	{
		CString SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
		TransferMessage(SendString);
		if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen, AQErrorCode::Any_E_Timeout))
		{
			sendDatalen=MAX_COMMANDDATA;
			if(Tmoney.ReadBalance(sendData, sendDatalen))
			{
				SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
				TransferMessage(SendString);
				if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
				{
					TransferMessage(_T("잔액조회 성공"));
					CString bal;
					bal.Format(_T("금액: %s원"),TMoneyDataParser(&RespData[0], 4));
					TransferMessage(bal);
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
BOOL CTrafficDlg::TrafficDataParser(byte* data, int len, CString& trafficdata)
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
CString CTrafficDlg::TMoneyDataParser(byte* data, int len)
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
CString CTrafficDlg::TMoneyBCDDataParser(byte* data, int len)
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
CString CTrafficDlg::TMoneyBCDDateParser(byte* data, int len)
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
void CTrafficDlg::OnBnClickedBalance()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//ReaderModeAtypeMode();
	//ReaderModeBtypeMode();
	T_MoneyTrafficCardMode();
	DataSelect = TrafficKind::Balance;
}

void CTrafficDlg::OnBnClickedTrafficdata()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//ReaderModeAtypeMode();
	//ReaderModeBtypeMode();
	T_MoneyTrafficCardMode();
	DataSelect = TrafficKind::TrafficData;
}
