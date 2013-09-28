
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

CAQDeviceDlg::CAQDeviceDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAQDeviceDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CAQDeviceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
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
	ON_WM_COPYDATA()
	ON_BN_CLICKED(IDC_APPLETDIVIDE, &CAQDeviceDlg::OnBnClickedAppletdivide)
	ON_BN_CLICKED(IDC_FIRSTCMD, &CAQDeviceDlg::OnBnClickedFirstcmd)
	ON_BN_CLICKED(IDC_APPLETDELETE, &CAQDeviceDlg::OnBnClickedAppletdelete)
	ON_BN_CLICKED(IDC_APPLETSELECT, &CAQDeviceDlg::OnBnClickedAppletselect)
	ON_BN_CLICKED(IDC_AQSERIAL, &CAQDeviceDlg::OnBnClickedAqserial)
	ON_BN_CLICKED(IDC_AQSERIALPUT, &CAQDeviceDlg::OnBnClickedAqserialput)
END_MESSAGE_MAP()


// CAQDeviceDlg 메시지 처리기
BOOL CAQDeviceDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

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
	strMaxData = _T("");
	strSettingLength = 0;
	//EXE에서 상태 스트링 Log 출력 폴더
	GAFileStream::FolderMake(_T("EXEFileLogMessage"));

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CAQDeviceDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	CDialog::OnSysCommand(nID, lParam);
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
	_CrtMemDumpAllObjectsSince(0); 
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
			TransferMessage(_T("Llcp_DeActivated(Taget Lost)"));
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
			TransferMessage(_T("FirmUpate_Success"));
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

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CAQDeviceDlg::OnIpcAtomMessage(WPARAM wParam, LPARAM lParam)
{
	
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
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CAQDeviceDlg::TransferMessage(CString dat)
{
	//Listbox 스크롤 길이 계산을 위한 값
	if(strSettingLength < dat.GetLength())
	{
		strMaxData = dat;
	}
	//Listbox에 추가
	m_DataPrint.AddString(dat);
	//스크롤 길이 설정
	SetListBoxHorizonalScroll();
	GAFileStream::DebugWriteFile(dat+_T("\r\n"));
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CAQDeviceDlg::TransferMessage(byte* dat, int len)
{
	CString str = CTypeChangHelp::byteToHexbyteValue(dat, len);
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
					TransferMessage(_T("Llcp_DeActivated(Taget Lost)"));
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
				}break;			case AQEventCardKind::CardDeactivated:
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

void CAQDeviceDlg::OnBnClickedAppletdivide()
{
	if(appletIssue.initAQApplet(_T("lic.cap"))==FALSE)
	{
		return ;
	}
	int AppNum = 0;
	BOOL bLoop = TRUE;
	while(bLoop)
	{
		byte buff[MAX_COMMANDDATA];
		int bufflen = MAX_COMMANDDATA;
		byte flag = appletIssue.GetAppletWriteData(AppNum, buff, bufflen);
		switch(flag)
		{
		case 0:return;
		case 1:
			{
				AppNum++;
			}
			break;
		case 2:
			{
				bLoop = FALSE;
			}
			break;
		}
		TransferMessage(buff, bufflen);
	}
}

void CAQDeviceDlg::OnBnClickedFirstcmd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(GetAQAppletData())
	{
		TransferMessage(_T("Applet Data Read 성공"));
		if(AQDevice.ISO7816Open(4)==AQErrorCode::Any_Ok)
		{
			byte sendData[MAX_COMMANDDATA];
			int  sendDatalen=MAX_COMMANDDATA;
			byte RespData[MAX_COMMANDDATA];
			int  RespDatalen=MAX_COMMANDDATA;
			appletIssue.GetIssueState(sendData, sendDatalen);
			if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
			{
				if(InitExternalAuth())
				{
					if(AppletIssue())
					{
						TransferMessage(_T("Applet Update Succes"));
					}
				}
			}
			AQDevice.ISO7816Close();
		}
		if(PutAQAppletData())
		{
			TransferMessage(_T("Applet Data Write 성공"));
		}
	}
	//InitExternalAuthTest();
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
			CString resp61Str =  _T("00C00000");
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
BOOL CAQDeviceDlg::InitExternalAuth()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	appletIssue.GetHostRandom(sendData, sendDatalen);
	if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
	{
		byte sendData2[MAX_COMMANDDATA];
		int  sendDatalen2=MAX_COMMANDDATA;
		byte RespData2[MAX_COMMANDDATA];
		int  RespDatalen2=MAX_COMMANDDATA;
		appletIssue.GetExternalAuth(&RespData[0x0D], &RespData[0x15], sendData2, sendDatalen2);
		if(GetISO7816CmdResp(sendData2, sendDatalen2, RespData2, RespDatalen2))
		{
			return TRUE;
		}
	}
	return FALSE;
}
//
BOOL CAQDeviceDlg::AppletIssue()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;

	sendDatalen=MAX_COMMANDDATA;
	if(appletIssue.GetAppletDeleteData(sendData, sendDatalen))
	{
		TransferMessage(sendData, sendDatalen);
		if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==FALSE)
		{
			return FALSE;
		}
	}
	sendDatalen=MAX_COMMANDDATA;
	if(appletIssue.GetAppletUpdateSelect(sendData, sendDatalen))
	{
		TransferMessage(sendData, sendDatalen);
		if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==FALSE)
		{
			return FALSE;
		}
		int AppNum = 0;
		BOOL bLoop = TRUE;
		while(bLoop)
		{
			sendDatalen=MAX_COMMANDDATA;
			byte flag = appletIssue.GetAppletWriteData(AppNum, sendData, sendDatalen);
			switch(flag)
			{
			case 0:return FALSE;
			case 1:
				{
					AppNum++;
				}
				break;
			case 2:
				{
					bLoop = FALSE;
				}
				break;
			}
			TransferMessage(sendData, sendDatalen);
			if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==FALSE)
			{
				return FALSE;
			}
		}
		sendDatalen=MAX_COMMANDDATA;
		if(appletIssue.AppletRegister(sendData, sendDatalen))
		{
			TransferMessage(sendData, sendDatalen);
			if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==FALSE)
			{
				return FALSE;
			}
		}
	}
	return TRUE;
}
void CAQDeviceDlg::OnBnClickedAppletdelete()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(AQDevice.ISO7816Open(4)==AQErrorCode::Any_Ok)
	{
		byte sendData[MAX_COMMANDDATA];
		int  sendDatalen=MAX_COMMANDDATA;
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		if(appletIssue.GetAppletDeleteData(sendData, sendDatalen))
		{
			TransferMessage(sendData, sendDatalen);
			if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==FALSE)
			{
				TransferMessage(_T("Applet Delete Failed"));
			}
		}
	}
}

void CAQDeviceDlg::OnBnClickedAppletselect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(AQDevice.ISO7816Open(4)==AQErrorCode::Any_Ok)
	{
		byte sendData[MAX_COMMANDDATA];
		int  sendDatalen=MAX_COMMANDDATA;
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		if(appletIssue.AppletSelect(sendData, sendDatalen))
		{
			TransferMessage(sendData, sendDatalen);
			if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen)==FALSE)
			{
				TransferMessage(_T("Applet Select Error"));
			}
		}
		AQDevice.ISO7816Close();
	}
}

void CAQDeviceDlg::OnBnClickedAqserial()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	if(GetAQAppletData())
	{
		TransferMessage(_T("Applet Data Read 성공"));
	}
}
BOOL CAQDeviceDlg::GetAQAppletData()
{
	BOOL b=FALSE;
	if(appletIssue.initAQApplet(_T("lic.cap"))==FALSE)
	{
		return b;
	}
	if(AQDevice.ISO7816Open(4)==AQErrorCode::Any_Ok)
	{
		byte sendData[MAX_COMMANDDATA];
		int  sendDatalen=MAX_COMMANDDATA;
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		if(appletIssue.AppletSelect(sendData, sendDatalen))
		{
			TransferMessage(sendData, sendDatalen);
			if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
			{
				sendDatalen=MAX_COMMANDDATA;
				if(appletIssue.GetAppletData(0x01, sendData, sendDatalen))
				{
					TransferMessage(sendData, sendDatalen);
					TransferMessage(_T("시리얼번호"));
					if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
					{
						int datalen = appletIssue.AppletInfoData(0x01, &RespData[1], RespDatalen-1);
						if(datalen)
						{
							TransferMessage(&RespData[1], datalen);
							b=TRUE;
						}
					}
				}
				if(b==FALSE)
				{
					AQDevice.ISO7816Close();
					return b;
				}
				b=FALSE;
				sendDatalen=MAX_COMMANDDATA;
				if(appletIssue.GetAppletData(0x02, sendData, sendDatalen))
				{
					TransferMessage(sendData, sendDatalen);
					TransferMessage(_T("라이선스 카운트"));
					if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
					{
						int datalen = appletIssue.AppletInfoData(0x02, &RespData[1], RespDatalen-1);
						if(datalen)
						{
							TransferMessage(&RespData[1], datalen);
							b=TRUE;
						}
					}
				}
				if(b==FALSE)
				{
					AQDevice.ISO7816Close();
					return b;
				}
				b=FALSE;
				sendDatalen=MAX_COMMANDDATA;
				if(appletIssue.GetAppletData(0x03, sendData, sendDatalen))
				{
					TransferMessage(sendData, sendDatalen);
					TransferMessage(_T("라이선스 기간"));
					if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
					{
						int datalen = appletIssue.AppletInfoData(0x03, &RespData[1], RespDatalen-1);
						if(datalen)
						{
							TransferMessage(&RespData[1], datalen);
							b=TRUE;
						}
					}
				}
				if(b==FALSE)
				{
					AQDevice.ISO7816Close();
					return b;
				}
				b=FALSE;
				sendDatalen=MAX_COMMANDDATA;
				if(appletIssue.GetAppletData(0x04, sendData, sendDatalen))
				{
					TransferMessage(sendData, sendDatalen);
					TransferMessage(_T("라이선스 구분자"));
					if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
					{
						int datalen = appletIssue.AppletInfoData(0x04, &RespData[1], RespDatalen-1);
						if(datalen)
						{
							TransferMessage(&RespData[1], datalen);
							b=TRUE;
						}
					}
				}
			}
		}
		AQDevice.ISO7816Close();
	}
	return b;
}
void CAQDeviceDlg::OnBnClickedAqserialput()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(PutAQAppletData())
	{
		TransferMessage(_T("Applet Data Write 성공"));
	}
}
BOOL CAQDeviceDlg::PutAQAppletData()
{
	BOOL b=FALSE;
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	if(appletIssue.AppletSelect(sendData, sendDatalen))
	{
		TransferMessage(sendData, sendDatalen);
		if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
		{
			sendDatalen=MAX_COMMANDDATA;
			if(appletIssue.AQAppletPinCertification(sendData, sendDatalen))
			{
				if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
				{
					TransferMessage(RespData, RespDatalen);
					TransferMessage(_T("Applet Pin 인증"));
					sendDatalen=MAX_COMMANDDATA;
					if(appletIssue.PutAppletData(0x01, sendData, sendDatalen))
					{
						TransferMessage(sendData, sendDatalen);
						TransferMessage(_T("시리얼번호"));
						if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
						{
							TransferMessage(RespData, RespDatalen);
							b=TRUE;
						}
					}
					if(b==FALSE)
					{
						AQDevice.ISO7816Close();
						return b;
					}
					b=FALSE;
					sendDatalen=MAX_COMMANDDATA;
					if(appletIssue.PutAppletData(0x02, sendData, sendDatalen))
					{
						TransferMessage(sendData, sendDatalen);
						TransferMessage(_T("라이선스 카운트"));
						if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
						{
							TransferMessage(RespData, RespDatalen);
							b=TRUE;
						}
					}
					if(b==FALSE)
					{
						AQDevice.ISO7816Close();
						return b;
					}
					b=FALSE;
					sendDatalen=MAX_COMMANDDATA;
					if(appletIssue.PutAppletData(0x03, sendData, sendDatalen))
					{
						TransferMessage(sendData, sendDatalen);
						TransferMessage(_T("라이선스 기간"));
						if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
						{
							TransferMessage(RespData, RespDatalen);
							b=TRUE;
						}
					}
					if(b==FALSE)
					{
						AQDevice.ISO7816Close();
						return b;
					}
					b=FALSE;
					sendDatalen=MAX_COMMANDDATA;
					if(appletIssue.PutAppletData(0x04, sendData, sendDatalen))
					{
						TransferMessage(sendData, sendDatalen);
						TransferMessage(_T("라이선스 구분자"));
						if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
						{
							TransferMessage(RespData, RespDatalen);
							b=TRUE;
						}
					}
				}
			}
		}
		AQDevice.ISO7816Close();
	}
	return b;
}
void CAQDeviceDlg::TMoneyDataRead()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	if(Tmoney.AppletSelect(sendData, sendDatalen))
	{
		TransferMessage(sendData, sendDatalen);
		if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
		{
			sendDatalen=MAX_COMMANDDATA;
			if(Tmoney.FidSelect(sendData, sendDatalen))
			{
				TransferMessage(sendData, sendDatalen);
				if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
				{
					sendDatalen=MAX_COMMANDDATA;
					if(Tmoney.ReadRecord(0x01, sendData, sendDatalen))
					{
						TransferMessage(sendData, sendDatalen);
						if(GetNfcApduCmdResp(sendData, sendDatalen, RespData, RespDatalen))
						{
							sendDatalen=MAX_COMMANDDATA;

						}
					}

				}
			}
		}
	}
}