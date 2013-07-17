// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "HtmlViewDlg/HtmlViewDlg.h"
#include "MainDlg.h"

// Log출력 설정
#define _LOGTEXT
//Log 출력 폴더
#ifdef _LOGTEXT
#define  DEBUGDEFAULTFOLDER "AQNfcWinDllLogFile"
#endif //_LOGTEXT

//메세지 로프 스래드
CThread CMainDlg::MessageThread;
//
CMainDlg* CMainDlg::pMainDlg=NULL;
//
BOOL CMainDlg::bInitWtl=FALSE;
//
CString CMainDlg::infofile=_T("");

//
TCHAR ExternModuleName[MAX_PATH]={0,};

DWORD WINAPI CMainDlg::MessageThreadProcess(LPVOID lphWnd)
{
	if(bInitWtl==FALSE)
	{
		HRESULT hRes = ::CoInitialize(NULL);
		// If you are running on NT 4.0 or higher you can use the following call instead to 
		// make the EXE free threaded. This means that calls come in on a random RPC thread.
		//	HRESULT hRes = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
		ATLASSERT(SUCCEEDED(hRes));
		hRes = _Module.Init(NULL, _hModule);
		ATLASSERT(SUCCEEDED(hRes));
		//
		bInitWtl=TRUE;
	}
	CMessageLoop theLoop;
	_Module.AddMessageLoop(&theLoop);
	CMainDlg dlgMain;
	pMainDlg=&dlgMain;
	if(dlgMain.Create((HWND)lphWnd) == NULL)
	{
		ATLTRACE(_T("Main dialog creation failed!\n"));
		return 0;
	}
	dlgMain.ShowWindow(SW_SHOWDEFAULT);
	int nRet = theLoop.Run();
	_Module.RemoveMessageLoop();

	if(bInitWtl)
	{
		_Module.Term();
		::CoUninitialize();
		//
		bInitWtl=FALSE;
	}
	return 0;
}
//
BOOL CMainDlg::initMainInstance(LPVOID lphWnd, LPCTSTR _infofile)
{
	//정보파일 저장
	if(_infofile!=NULL)
	{
		infofile = _infofile;
	}
	if(MessageThread.IsRunning()==FALSE)
	{
		MessageThread.Create(MessageThreadProcess, (LPVOID)lphWnd);
	}
	return TRUE;
}
//
void CMainDlg::DestroyMainInstance()
{
	if(pMainDlg)
	{
		pMainDlg->SendMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
	}
	if(MessageThread.IsRunning())
	{
		MessageThread.Release();
	}
	pMainDlg=NULL;
}
CMainDlg::CMainDlg():
parenthWnd(NULL)
,bAQStart(AQErrorCode::Any_E_NotLoadLib)
,htmldlg(NULL)
,NFCSdkName(_T(""))
,LicenseDataFileName(_T(""))
,bTransferMessage(FALSE)
,nWindowFlags(SWP_SHOWWINDOW)
{

}
void CMainDlg::init(LPVOID lphWnd)
{
	parenthWnd = (HWND)lphWnd;
}
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}

LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{

	// center the dialog on the screen
	//CenterWindow();

// 	// set icons
// 	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
// 	SetIcon(hIcon, TRUE);
// 	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
// 	SetIcon(hIconSmall, FALSE);

	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

#ifdef _LOGTEXT
	//Log 출력 폴더
	GAFileStream::FolderMake(DEBUGDEFAULTFOLDER);
#endif //_LOGTEXT

	//ModifyStyle(WS_POPUPWINDOW, WS_CHILDWINDOW);

	//윈도우 이름을 자신의 실행파일 이름으로 한다
	memset(&ExternModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ExternModuleName[0], MAX_PATH);

	TCHAR ModuleName[MAX_PATH]={0,};
	_tcscpy_s(ModuleName, MAX_PATH*sizeof(TCHAR), ExternModuleName);
	TransferMessage(ModuleName);

	vecFileStreamString didbase;
	if(infofile.Compare(_T(""))==0)
	{
		TCHAR* point = _tcsrchr(&ModuleName[0], '.');
		TCHAR * txt = _T("_dll.txt");
		_tcscpy_s(point, _tcslen(txt)+1, txt);
	}
	else
	{
		TCHAR* point = _tcsrchr(&ModuleName[0], '\\');;
		_tcscpy_s(point+1, _tcslen(infofile)+1, infofile);
	}
	//정보파일 파싱
	TransferMessage(ModuleName);
	if(GAFileStream::CreateLineReadFile(ModuleName, didbase))
	{
		TCHAR ModulePatch[MAX_PATH]={0,};
		_tcscpy_s(ModulePatch, MAX_PATH*sizeof(TCHAR), ExternModuleName);

		TCHAR* UIpoint = _tcsrchr(&ModulePatch[0], '\\');
		(UIpoint+1)[0]=NULL;
		CString FileRoot = ModulePatch;

		vector<CString> Token;
		for (int i = 0; i < (int) didbase.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(didbase[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("dllwidth"))==0)
			{
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _left);
				CTypeChangHelp::stringtoUINT(Token[2], _top);
				CTypeChangHelp::stringtoUINT(Token[3], _right);
				CTypeChangHelp::stringtoUINT(Token[4], _bottom);

				CRect pRect;
				GetParent().GetClientRect(&pRect);
				GetParent().ClientToScreen(&pRect);
				SetWindowPos(NULL,pRect.left+_left,pRect.top+_top,_right,_bottom,nWindowFlags);
			}
			else if(Token[0].Compare(_T("htmlinfo"))==0)
			{
				htmldlg = new CHtmlViewDlg();
				htmldlg->initDlg(Token[1]);
				htmldlg->Create(m_hWnd);
				htmldlg->ShowWindow(SW_SHOW);
			}
			else if(Token[0].Compare(_T("nfcsdk"))==0)
			{
				NFCSdkName = FileRoot+Token[1];
			}
			else if(Token[0].Compare(_T("datelicensefile"))==0)
			{
				LicenseDataFileName = FileRoot+Token[1];
			}
			else if(Token[0].Compare(_T("receive_dllmessage"))==0)
			{
				bTransferMessage=TRUE;
			}
		}
	}
	else
	{
		PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
		return FALSE;
	}
	if(initAQNafcModeul())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
	}
	else
	{
		TransferMessage(_T("NfcStart FILED"));
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainDlg::initAQNafcModeul(BOOL bResetDll)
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
// #ifdef _LOGFILE
// 	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll"), this);
// 
// #elif _DEBUG
// 	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Debug.dll"), this);
// #else
// 	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll.dll"), this);
// #endif

	TransferMessage(NFCSdkName);
	bAQStart = AQDevice.initAQdeviceCmd(m_hWnd, NFCSdkName, this, LicenseDataFileName.GetBuffer(0));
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
	case AQErrorCode::Any_E_SamLicense:
		{
			TransferMessage(_T("License Check Error"));
		}
		break;
	}
	return bAQStart==AQErrorCode::Any_Ok;
}
LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);

	if(bAQStart==AQErrorCode::Any_Ok)
		AQDevice.Release();
	if(htmldlg)
	{
		htmldlg->DestoryDlg();
		delete htmldlg;
		htmldlg = NULL;
	}
	return 0;
}

LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	CloseDialog(wID);
	return 0;
}


void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}

LRESULT CMainDlg::OnCreate(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CMainDlg::TransferMessage(CString dat, TMFlagH::Enum Wparamh)
{
#ifdef _LOGTEXT
	//파일 출력
	GAFileStream::DebugWriteFile(DEBUGDEFAULTFOLDER, dat+_T("\r\n"));	
#endif	//_LOGTEXT
	if(bTransferMessage)
	{
		ATOM Atom = GlobalAddAtom(dat);
		GetParent().PostMessage(WM_IPCATOM, MAKEWPARAM(Atom, Wparamh), 0);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CMainDlg::TransferMessage(byte* dat, int len, TMFlagH::Enum Wparamh)
{
	CString strdat = CTypeChangHelp::Changbytetohex(dat, len);
#ifdef _LOGTEXT
	//파일 출력
	GAFileStream::DebugWriteFile(DEBUGDEFAULTFOLDER, strdat+_T("\r\n"));	
#endif	//_LOGTEXT	
	if(bTransferMessage)
	{
		ATOM Atom = GlobalAddAtom(strdat);
		GetParent().PostMessage(WM_IPCATOM, MAKEWPARAM(Atom, Wparamh), 0);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CMainDlg::TransferSendMessage(byte* dat, int len, TMFlagH::Enum Wparamh)
{

#ifdef _LOGTEXT
	//파일 출력
	CString strdat = CTypeChangHelp::Changbytetohex(dat, len);
	//
	GAFileStream::DebugWriteFile(DEBUGDEFAULTFOLDER, strdat+_T("\r\n"));	
#endif	//_LOGTEXT	
	if(bTransferMessage)
	{
		byte data[MAX_COMMANDDATA];
		ZeroMemory(data, MAX_COMMANDDATA);
		memcpy(&data[0], &len, 4);
		memcpy(&data[4], dat, len);
		GetParent().SendMessage(WM_IPCATOM, MAKEWPARAM(0, Wparamh),(LPARAM)&data[0]);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnAppUserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch (HIWORD(wParam))
	{
	case TMFlagH::TMFH_0:
		{
// 			byte vc_b[MAX_COMMANDDATA]={0,}; 
// 			byte* data = (byte*)lParam;
// 			UINT len;
// 			memcpy(&len, &data[0], 4);
// 			memcpy(&vc_b[0], &data[4], len);
// 			delete data;
			vector<CString> scriptValue;
			scriptValue.clear();
			// 	scriptValue.push_back(_T("C++Call"));
			// 	if(htmldlg)
			// 		htmldlg->CallJScript(_T("funccalltest"), scriptValue);
			if(htmldlg)
				htmldlg->CallJScript(_T("goBack"), scriptValue);
		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnAppIPCMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch (HIWORD(wParam))
	{
	case TMFlagH::TMFH_0:
		{
// 			byte vc_b[MAX_COMMANDDATA]={0,}; 
// 			byte* data = (byte*)lParam;
// 			UINT len;
// 			memcpy(&len, &data[0], 4);
// 			memcpy(&vc_b[0], &data[4], len);
// 			delete data;
		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CMainDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CMainDlg* mdlg = (CMainDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CMainDlg::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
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
			PostMessage(WM_DLLAPPUSER, MAKEWPARAM(0, TMFlagH::TMFH_0), 0);
			TransferMessage(_T("Transaction"));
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
DWORD WINAPI CMainDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CMainDlg* mdlg = (CMainDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CMainDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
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
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CMainDlg::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	CMainDlg* mdlg = (CMainDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CMainDlg::P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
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
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CMainDlg::FirmwareUpdateEventFunc(LPVOID lpThreadParameter, FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen)
{
	CMainDlg* mdlg = (CMainDlg*)lpThreadParameter;
	return mdlg->FirmwareUpdateEventMessage(updatekind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CMainDlg::FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen)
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
BOOL CMainDlg::CardModeTagWrite(CString strMsg)
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
	if(strMsg.GetLength()>0)
	{
		//Call back Function Setting
		AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataCardWrite((char*)strMsg.GetBuffer(0), MAX_COMMANDDATA, CardEventFunc, AQPollingCardType::Card_Hostcard);
		switch(ErrCheck)
		{
		case AQErrorCode::Any_Ok:
			{
				TransferMessage(_T("===========Card Mode===================="));
				TransferMessage(_T("Card Mode Ok && Data Write 성공"));
				CString writeTag;
				writeTag.Format(_T("Tag : %s"),strMsg);
				TransferMessage(writeTag);
				b=TRUE;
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
	}
	return b;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::P2PClientModeTagWrite(CString strMsg)
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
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
BOOL CMainDlg::P2PServerMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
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
BOOL CMainDlg::ReaderModeAtypeMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("Not NFC"));
		return b;
	}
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
BOOL CMainDlg::ReaderModeBtypeMode()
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
BOOL CMainDlg::ReaderModeFelicaMode()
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
BOOL CMainDlg::ReaderModeISO15693Mode()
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
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::CallWebPage(LPCTSTR urlpage)
{
	if(htmldlg)
		htmldlg->CallWebPage(urlpage);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::DllWindowPos(int _left, int _top, int cx, int cy, int flage)
{
	UINT xPos=0;
	UINT yPos=0;
	UINT xWidth=0;
	UINT yWidth=0;
	switch(flage)
	{
	case SW_HIDE:
		{
			nWindowFlags = SWP_HIDEWINDOW;
		}
		break;
	case SW_SHOW:
		{
			CRect pRect;
			GetParent().GetClientRect(&pRect);
			GetParent().ClientToScreen(&pRect);
			xPos = pRect.left+_left;
			yPos = pRect.top+_top;
			xWidth = cx;
			yWidth = cy;
			nWindowFlags = SWP_SHOWWINDOW;
		}
		break;
	}
	SetWindowPos(NULL,xPos,yPos,xWidth,yWidth,nWindowFlags);
	htmldlg->SetHtmlWindowPos();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::NFCTagWrite(byte mode, LPCTSTR TagData)
{
	if(nWindowFlags == SWP_HIDEWINDOW)
	{
		NfcModeType::Enum ModeType = (NfcModeType::Enum)mode;
		switch(ModeType)
		{
		case NfcModeType::NfcModeType_Card:
			{
				return CardModeTagWrite(TagData);
			}
			break;
		case NfcModeType::NfcModeType_P2PWrite:
			{
				return P2PClientModeTagWrite(TagData);
			}
			break;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::NFCTagRead(byte mode)
{
	if(nWindowFlags == SWP_HIDEWINDOW)
	{
		NfcModeType::Enum ModeType = (NfcModeType::Enum)mode;
		switch(ModeType)
		{
		case NfcModeType::NfcModeType_P2PServer:
			{
				return P2PServerMode();
			}
			break;
		case NfcModeType::NfcModeType_ReaderA:
			{
				return ReaderModeAtypeMode();
			}
			break;
		case NfcModeType::NfcModeType_ReaderB:
			{
				return ReaderModeBtypeMode();
			}
			break;
		}
	}
	return FALSE;
}