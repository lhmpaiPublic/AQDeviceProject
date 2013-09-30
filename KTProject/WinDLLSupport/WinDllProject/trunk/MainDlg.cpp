// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "HtmlViewDlg/HtmlViewDlg.h"
#include "HttpClient/HttpApi.h"
#include "xml/MSXmlParser.h"
#include "MainDlg.h"

//메세지 로프 스래드
CThread CMainDlg::MessageThread;
//
CMainDlg* CMainDlg::pMainDlg=NULL;
//
BOOL CMainDlg::bInitWtl=FALSE;
//
CString CMainDlg::infofile=_T("");
//
BOOL CMainDlg::bAtomMSG=FALSE;

//
TCHAR ExternModuleName[MAX_PATH]={0,};
//
CString CMainDlg::SerialNumber = _T("");


//Polling 설정값
namespace MainDlgdefine
{
	enum Enum{
		None = 0x0000,
		NfcTaggingComplet = 0x1001,
		NfcTCardInquiry = 0x1002,
		NfcTCardbalance = 0x1003,
		NfcTCardbalancefail = 0x1004
	};
}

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
		pMainDlg->baseWebCall();
		CEvent Wait;
		Wait.Create();
		Wait.WaitForEvent(1000);
		pMainDlg->SendMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
	}
	if(MessageThread.IsRunning())
	{
		MessageThread.Release();
	}
	pMainDlg=NULL;
	ZipMake(TRUE);
}
void CMainDlg::ZipMake(BOOL bClose)
{
	TCHAR ModuleName[MAX_PATH]={0,};
	_tcscpy_s(ModuleName, MAX_PATH, ExternModuleName);

	TCHAR* UIpoint = _tcsrchr(&ModuleName[0], '\\');
	(UIpoint+1)[0]=NULL;
	CString FilePath = ModuleName;

	CString LogPath = FilePath+_T("AQDeviceLogFile");
	CString ZipPath = FilePath+_T("AQLogZip");

	SYSTEMTIME oleTime;
	GetLocalTime(&oleTime);
	GAFileStream::FolderMake(ZipPath);
	CString ZipName;
	ZipName.Format(_T("%s\\SDKLog_%s_%d%02d%02d.zip"),ZipPath,SerialNumber, oleTime.wYear, oleTime.wMonth, oleTime.wDay);
	if(GAFileStream::FileExist(ZipName))
	{
		HZIP hz = OpenZip(ZipName,0);
		ZIPENTRY ze; 
		GetZipItem(hz,-1,&ze); 
		int numitems=ze.index;
		for (int i=0; i<numitems; i++)
		{ 
			GetZipItem(hz,i,&ze);
			CString ZipItem = LogPath+_T('\\')+ze.name;
			if(GAFileStream::FileExist(ZipItem)==FALSE)
			{
				UnzipItem(hz,i,ZipItem);
			}
			else
			{
				vecFileStreamString ReadData;
				GAFileStream::CreateLineReadFile(ZipItem, ReadData);
				UnzipItem(hz,i,ZipItem);
				GAFileStream::CreateWriteFile(ZipItem, ReadData);
			}
		}
		CloseZip(hz);
	}
	vecFileStreamString logfile;
	GAFileStream::DirectoryFileFind(LogPath, logfile);
	HZIP hz = CreateZip(ZipName,0);
	CString LogNowFile;
	LogNowFile.Format(_T("%s\\AQSDKDebug-%02d-%02d-%02d.log"),LogPath,oleTime.wMonth, oleTime.wDay, oleTime.wHour);
	for (int i=0; i<(int)logfile.size(); i++)
	{
		if(bClose || LogNowFile.Compare(logfile[i]))
		{
			CString filename = logfile[i].Right(logfile[i].GetLength() - (logfile[i].ReverseFind(_T('\\'))+1));
			ZipAdd(hz, filename, logfile[i]);
			GAFileStream::FileDelete(logfile[i]);
		}
	}
	CloseZip(hz);
}
CMainDlg::CMainDlg():
parenthWnd(NULL)
,bAQStart(AQErrorCode::Any_E_Resp)
,NFCSdkName(_T(""))
,LicenseDataFileName(_T(""))
,AgentName(_T(""))
,P2PTagString(_T(""))
,b7816Open(FALSE)
,ModeType(NfcModeType::NfcModeType_None)
,nFlags(SW_SHOW)
,WinCaption(_T(""))
,LicenseSAMNumber(4)
,TrafficCmdKind(TrafficCard::nonecard)
{

}
void CMainDlg::init(LPVOID lphWnd)
{
	parenthWnd = (HWND)lphWnd;
}
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message==WM_KEYDOWN)
	{
		switch(pMsg->wParam)
		{
		case VK_SPACE:
			{
				GetParent().PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
			}break;
		}
		return TRUE;
	}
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

	CGdiPlusBitmapResource::GdiStart();
	CGdiPlusBitmapResource pBitmap;
	if(pBitmap.Load(IDB_BACKGRAND, _T("PNG"), _hModule))
	{
		backimage = pBitmap.GetWinBitmap();
	}
	SetWindowText(_T("AQNFCMain"));
	//Log 출력 폴더
#ifdef WINDLGLOG
	//파일 출력폴더
	memset(AQComponentDebugPath, 0, MAX_PATH);
	_tcscpy_s(AQComponentDebugPath, MAX_PATH, ExternModuleName);
	TCHAR *debugpoint =_tcsrchr(AQComponentDebugPath,'\\');
	debugpoint++;
	_tcscpy_s(debugpoint, _tcslen(DEBUGDEFAULTFOLDER)+1, DEBUGDEFAULTFOLDER);
	GAFileStream::FolderMake(AQComponentDebugPath);
#endif	

	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	//ModifyStyle(WS_POPUPWINDOW, WS_CHILDWINDOW);

	TCHAR ModuleName[MAX_PATH]={0,};
	_tcscpy_s(ModuleName, MAX_PATH, ExternModuleName);
	TransferMessage(ModuleName);

	TCHAR AQComponentPath[MAX_PATH]={0,};
	_tcscpy_s(AQComponentPath, MAX_PATH, ExternModuleName);
	CString strPVer;
	CString ver;
	GAFileStream::GetProductVersion(AQComponentPath, ver);
	strPVer.Format(_T("AQComponentVersion:%s"), ver);
	TransferMessage(strPVer);

	vecFileStreamString didbase;
	if(infofile.Compare(_T(""))==0)
	{
		TCHAR* point = _tcsrchr(&ModuleName[0], '.');
		TCHAR * txt = _T(".txt");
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
		vector<CString> Token;
		vector<CString> FirstToken;
		for (int i = 0; i < (int) didbase.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(didbase[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("dllwidth"))==0)
			{
				CTypeChangHelp::stringtoUINT(Token[1], WinDLLxPos);
				CTypeChangHelp::stringtoUINT(Token[2], WinDLLyPos);
				CTypeChangHelp::stringtoUINT(Token[3], WinDLLcxPos);
				CTypeChangHelp::stringtoUINT(Token[4], WinDLLcyPos);
				CTypeChangHelp::stringtoUINT(Token[5], nFlags);
				
				CRect pRect;
				GetParent().GetClientRect(&pRect);
				ClientToScreen(&pRect);

				CString clientsize;
				clientsize.Format(_T("%s : %d, %d, %d, %d"), _T("clientsize"),pRect.left,pRect.top,pRect.right,pRect.bottom);
				//출력
				TransferMessage(clientsize);

				if(WinDLLxPos==0 && WinDLLyPos==0 && WinDLLcxPos==0 && WinDLLcyPos==0)
				{
					WinDLLxPos=pRect.left; WinDLLyPos=pRect.top;
					WinDLLcxPos=pRect.right-pRect.left; WinDLLcyPos=pRect.bottom-pRect.top;
				}
				else
				{
					WinDLLxPos=pRect.left+WinDLLxPos; WinDLLyPos=pRect.top+WinDLLyPos;
				}
				switch(nFlags)
				{
				case SW_HIDE:
					{
						SetWindowPos(NULL,0,0,0,0,SWP_HIDEWINDOW);
					}
					break;
				case SW_SHOW:
					{
						SetWindowPos(NULL,WinDLLxPos,WinDLLyPos,WinDLLcxPos,WinDLLcyPos,SWP_SHOWWINDOW);
					}
					break;
				}
				CString windllsize;
				windllsize.Format(_T("%s : %d, %d, %d, %d"), _T("windllsize"),WinDLLxPos,WinDLLyPos,WinDLLcxPos,WinDLLcyPos);
				//출력
				TransferMessage(windllsize);
			}
			else if(Token[0].Compare(_T("winname"))==0)
			{
				WinCaption = Token[1];
				if(WinCaption.Compare(_T("")))
				{
					SetWindowText(WinCaption);
				}				
			}
			else if(Token[0].Compare(_T("nfcsdk"))==0)
			{
				TCHAR SdkName[MAX_PATH]={0,};
				_tcscpy_s(SdkName, MAX_PATH, ExternModuleName);
				TCHAR *point =_tcsrchr(SdkName,'\\');
				point++;
				_tcscpy_s(point, Token[1].GetLength()+1, Token[1].GetBuffer(0));
				if(GAFileStream::FileExist(SdkName))
				{
					NFCSdkName = SdkName;
				}
				else if(GAFileStream::FileExist(Token[1]))
				{
					NFCSdkName = Token[1];
				}
				else
				{
					MessageBox(_T("AQSDK File 누락되었습니다"), _T("WinDLL"), MB_OK);
				}
				TransferMessage(_T("nfcsdk"));
				TransferMessage(NFCSdkName);
			}
			else if(Token[0].Compare(_T("datelicensefile"))==0)
			{
				TCHAR LicenseName[MAX_PATH]={0,};
				_tcscpy_s(LicenseName, MAX_PATH, ExternModuleName);
				TCHAR *point =_tcsrchr(LicenseName,'\\');
				point++;
				_tcscpy_s(point, Token[1].GetLength()+1, Token[1].GetBuffer(0));
				if(GAFileStream::FileExist(LicenseName))
				{
					LicenseDataFileName = LicenseName;
				}
				else if(GAFileStream::FileExist(Token[1]))
				{
					LicenseDataFileName = Token[1];
				}
				else
				{
					MessageBox(_T("License File 누락되었습니다"), _T("WinDLL"), MB_OK);
				}
				TransferMessage(_T("datelicensefile"));
				TransferMessage(LicenseDataFileName);
			}
			else if(Token[0].Compare(_T("agentname"))==0)
			{
				AgentName = Token[1];
			}
			else if(Token[0].Compare(_T("firmname"))==0)
			{
				TCHAR firmName[MAX_PATH]={0,};
				_tcscpy_s(firmName, MAX_PATH, ExternModuleName);
				TCHAR *point =_tcsrchr(firmName,'\\');
				point++;
				_tcscpy_s(point, Token[1].GetLength()+1, Token[1].GetBuffer(0));
				if(GAFileStream::FolderExist(firmName))
				{
					TransferMessage(_T("firmname"));
					TransferMessage(firmName);
					GAFileStream::DirectoryFileFind(firmName, FirmName);
				}
			}
			else if(Token[0].Compare(_T("uieventfile"))==0)
			{
				TCHAR UIEventName[MAX_PATH]={0,};
				_tcscpy_s(UIEventName, MAX_PATH, ExternModuleName);
				//이벤트 데이터 로드
				vecFileStreamString EventLoadData;
				TCHAR *eventpoint =_tcsrchr(UIEventName,'\\');
				eventpoint++;
				_tcscpy_s(eventpoint, Token[1].GetLength()+1, Token[1].GetBuffer(0));
				GAFileStream::CreateLineReadFile(UIEventName, EventLoadData);
				EventMsgData(EventLoadData);
			}
			else if(Token[0].Compare(_T("taggingevetfile"))==0)
			{
				TCHAR TagDataName[MAX_PATH]={0,};
				_tcscpy_s(TagDataName, MAX_PATH, ExternModuleName);
				//이벤트 데이터 로드
				vecFileStreamString TagDataLoadData;
				TCHAR *eventpoint =_tcsrchr(TagDataName,'\\');
				eventpoint++;
				_tcscpy_s(eventpoint, Token[1].GetLength()+1, Token[1].GetBuffer(0));
				GAFileStream::CreateLineReadFile(TagDataName, TagDataLoadData);
				TaggingEventMsgData(TagDataLoadData);
			}
			else if(Token[0].Compare(_T("tagdatafile"))==0)
			{
				TCHAR TagStringName[MAX_PATH]={0,};
				_tcscpy_s(TagStringName, MAX_PATH, ExternModuleName);
				//이벤트 데이터 로드
				vecFileStreamString TagLoadData;
				TCHAR *eventpoint =_tcsrchr(TagStringName,'\\');
				eventpoint++;
				_tcscpy_s(eventpoint, Token[1].GetLength()+1, Token[1].GetBuffer(0));
				GAFileStream::CreateLineReadFile(TagStringName, TagLoadData);
				NfcTagStringData(TagLoadData);
			}
			else if(Token[0].Compare(_T("tagclsiddatafile"))==0)
			{
				TCHAR TagCLSIDStringName[MAX_PATH]={0,};
				_tcscpy_s(TagCLSIDStringName, MAX_PATH, ExternModuleName);
				//이벤트 데이터 로드
				vecFileStreamString ClsidTagLoadData;
				TCHAR *eventpoint =_tcsrchr(TagCLSIDStringName,'\\');
				eventpoint++;
				_tcscpy_s(eventpoint, Token[1].GetLength()+1, Token[1].GetBuffer(0));
				GAFileStream::CreateLineReadFile(TagCLSIDStringName, ClsidTagLoadData);
				NfcCLSIDTagStringData(ClsidTagLoadData);
			}
			else if(Token[0].Compare(_T("htmlclass"))==0)
			{
				for (int i=1; i < (int)Token.size(); i++)
				{
					CHtmlViewDlg* htmldlg=NULL;
					htmldlg = new CHtmlViewDlg();
					htmldlg->initDlg(Token[i].GetBuffer(0));
					htmldlg->Create(m_hWnd);
					htmldlg->ShowWindow(nFlags);
					HtmlDlg[Token[i]]=htmldlg;
				}
				strTabActive=Token[1];
			}
			else if(Token[0].Compare(_T("atommsg"))==0)
			{
				UINT atom;
				CTypeChangHelp::stringtoUINT(Token[1], atom);
				bAtomMSG = atom;
			}
			else if(Token[0].Compare(_T("licensesamnum"))==0)
			{
				CTypeChangHelp::stringtoUINT(Token[1], LicenseSAMNumber);
			}
			FirstToken.clear();
			CTypeChangHelp::FirstTokenize(didbase[i].GetBuffer(0), FirstToken);
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQ Component"), FirstToken[0], FirstToken[1]);
		}
	}
	else
	{
		TransferMessage(_T("@ERROR:Not Infofile"));
		MessageBox(_T("WinDLL 관련파일이 누락되었습니다"), _T("WinDLL"), MB_OK);
		SetWindowPos(NULL,0,0,0,0,SWP_HIDEWINDOW);
		return FALSE;
	}
	if(initAQNafcModeul())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
	}
	else
	{
		TransferMessage(_T("@ERROR:NfcStart FILED"));
		SetWindowPos(NULL,0,0,0,0,SWP_HIDEWINDOW);
		return FALSE;
	}
	CString winName=_T("WinName:");
	CString winStr;
	GetWindowText(winStr);
	TransferMessage(winName+winStr);
	//
	SetTimer(TimerMsg::TimeCheck,TIMECHECKLOOP,NULL);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnEraseBkgnd(CDCHandle dc)
{
	if(backimage)
	{
		// create memory DC
		dc.SetBkColor(RGB(255,0,0));
		CDC * pMemDC = new CDC;
		pMemDC -> CreateCompatibleDC(dc.m_hDC);
		CBitmapHandle pOldBitmap;

		SIZE bmSize;
		backimage.GetSize(bmSize);
		pOldBitmap = pMemDC -> SelectBitmap(backimage);
		dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
		pMemDC -> SelectBitmap(pOldBitmap);
		delete pMemDC;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainDlg::initAQNafcModeul()
{
	if(bAQStart==AQErrorCode::Any_Ok)
	{
		TransferMessage(_T("NFC Open State"));
		return TRUE;
	}
	bAQStart = AQErrorCode::Any_E_Resp;
	AQErrorCode ::Enum AQStartError = AQDevice.initAQdeviceCmd(m_hWnd, NFCSdkName, this, LicenseDataFileName.GetBuffer(0));
	switch(AQStartError)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("NFC Ok"));
			char versionbuff[20];
			int versionlen = 20;
			memset(&versionbuff[0], 0, 20);
			AQDevice.AQDeviceVersion((byte*)&versionbuff[0], versionlen);
			firmwareversion.Format("%s",versionbuff);
			TransferMessage(firmwareversion);
			char serialbuf[64];
			int seriallen = 64;
			memset(&serialbuf[0], 0, 64);
			AQDevice.SERIALNumberRead((byte*)serialbuf, seriallen);
			SerialNumber.Format("%s",serialbuf);
			TransferMessage(SerialNumber);

			if(FirmwareUpdate(firmwareversion)==0xFFFFFFFF)
			{
				GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::nfc_open, 0);
				bAQStart = AQErrorCode::Any_Ok;
			}
		}
		break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			TransferMessage(_T("@ERROR:FWUpdate Ready"));
			if(FirmwareUpdate(_T("0.51"))!=TRUE)
			{
				GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::firm_ready, 0);
			}			
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			TransferMessage(_T("@ERROR:NFC Resp Error"));
			GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::nfc_openfail, 0);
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
	if(UIevent.IsEmpty()==FALSE)
	{
		//리스트에서 모두 삭제
		UIevent.RemoveAll();
	}
	if(Taggingevent.IsEmpty()==FALSE)
	{
		//리스트에서 모두 삭제
		Taggingevent.RemoveAll();
	}
	//
	if(ClsidTag.IsEmpty()==FALSE)
	{
		POSITION pos = ClsidTag.GetStartPosition();
		//리스트에서 모두 삭제
		ClsidTag.RemoveAll();
	}
	CGdiPlusBitmapResource::GdiShut();
	KillTimer(TimerMsg::TimeCheck);
	return 0;
}

LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	CloseDialog(wID);
	return 0;
}
//
void CMainDlg::baseWebCall()
{
	if(HtmlDlg.Lookup(strTabActive))
	{
		HtmlDlg[strTabActive]->baseCallWebPage();
	}
}
void CMainDlg::CloseDialog(int nVal)
{
	if(HtmlDlg.IsEmpty()==FALSE)
	{
		POSITION pos = HtmlDlg.GetStartPosition();
		while (pos)
		{
			HtmlDlgMapPair htmlptr = NULL;
			htmlptr = HtmlDlg.GetNext(pos);
			htmlptr->m_value->DestoryDlg();
			delete htmlptr->m_value;
		}
		//리스트에서 모두 삭제
		HtmlDlg.RemoveAll();
	}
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
#ifdef WINDLGLOG
	//파일 출력
	DebugWriteFile(dat+_T("\r\n"));	
#endif	//WINDLGLOG
	if(bAtomMSG)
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
#ifdef WINDLGLOG
	//파일 출력
	DebugWriteFile(strdat+_T("\r\n"));	
#endif //WINDLGLOG
	if(bAtomMSG)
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
	CString strdat = CTypeChangHelp::Changbytetohex(dat, len);
#ifdef WINDLGLOG
	//파일 출력
	DebugWriteFile(strdat+_T("\r\n"));	
#endif //WINDLGLOG
	if(bAtomMSG)
	{
		byte data[MAX_COMMANDDATA];
		ZeroMemory(data, MAX_COMMANDDATA);
		memcpy(&data[0], &len, 4);
		memcpy(&data[4], dat, len);
		GetParent().SendMessage(WM_IPCATOM, MAKEWPARAM(0, Wparamh),(LPARAM)&data[0]);
	}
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
BOOL CMainDlg::GetWebLicenseSend32Data()
{
	BOOL b=FALSE;
	if(AQDevice.ISO7816Open(LicenseSAMNumber)==AQErrorCode::Any_Ok)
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
						HWND tohwnd=::FindWindow(NULL, AgentName);
						if(!tohwnd)
						{
							AQDevice.ISO7816Close(); b7816Open=FALSE;
							TransferMessage(_T("AQ Agent Not Find"));
							return FALSE;
						}
						byte vc_b[MAX_COMMANDDATA];
						memset(vc_b, NULL, MAX_COMMANDDATA);
						COPYDATASTRUCT MyCDS;
						MyCDS.dwData=AgentMessage::Revice_0;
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
		HWND tohwnd=::FindWindow(NULL, AgentName);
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
		MyCDS.dwData=AgentMessage::Revice_0;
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
BOOL CMainDlg::GetWebLicenseSend16Data(byte* _data, int _len)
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
			HWND tohwnd=::FindWindow(NULL, AgentName);
			if(!tohwnd)
			{
				AQDevice.ISO7816Close(); b7816Open=FALSE;
				TransferMessage(_T("AQ Agent Not Find"));
				return FALSE;
			}
			byte vc_b[MAX_COMMANDDATA];
			memset(vc_b, NULL, MAX_COMMANDDATA);
			COPYDATASTRUCT MyCDS;
			MyCDS.dwData=AgentMessage::Revice_1;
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
		HWND tohwnd=::FindWindow(NULL, AgentName);
		if(!tohwnd)
		{
			TransferMessage(_T("AQ Agent Not Find"));
			return FALSE;
		}
		byte vc_b[MAX_COMMANDDATA];
		memset(vc_b, NULL, MAX_COMMANDDATA);
		vc_b[0]=0x15;
		COPYDATASTRUCT MyCDS;
		MyCDS.dwData=AgentMessage::Revice_1;
		MyCDS.cbData = 1;
		MyCDS.lpData = &vc_b[0];

		::SendMessage(tohwnd, WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);
		TransferMessage(_T("SAM Connect Error"));

	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnAppIPCMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch(uMsg)
	{
	case WM_IPCATOM:
		{
			switch (wParam)
			{
			case AgentMessage::Revice_0:
				{
					byte vc_b[MAX_COMMANDDATA]={0,}; 
					UINT len=0;

					byte* data = (byte*)lParam;
					if(data)
					{
						memcpy(&len, &data[0], 4);
						memcpy(&vc_b[0], &data[4], len);
						delete[] data;
						CString str = CTypeChangHelp::byteToHexbyteValueSpace(vc_b, len);
						TransferMessage(str);
					}

					GetWebLicenseSend32Data();

				}break;
			case AgentMessage::Revice_1:
				{
					byte vc_b[MAX_COMMANDDATA]={0,}; 
					UINT len=0;

					byte* data = (byte*)lParam;
					if(data)
					{
						memcpy(&len, &data[0], 4);
						memcpy(&vc_b[0], &data[4], len);
						delete[] data;
						CString str = CTypeChangHelp::byteToHexbyteValueSpace(vc_b, len);
						TransferMessage(str);
					}

					GetWebLicenseSend16Data(vc_b, len);
				}break;
			case AgentMessage::Revice_2:
				{
					byte vc_b[MAX_COMMANDDATA]={0,}; 
					UINT len=0;

					byte* data = (byte*)lParam;
					if(data)
					{
						memcpy(&len, &data[0], 4);
						memcpy(&vc_b[0], &data[4], len);
						delete[] data;
						CString str = CTypeChangHelp::byteToHexbyteValueSpace(vc_b, len);
						TransferMessage(str);
					}
					if(HtmlDlg.Lookup(strTabActive))
					{		
						HtmlDlg[strTabActive]->baseCallWebPage();
					}
				}break;
			}
		}
		break;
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
			TransferMessage(_T("@CARDEVENT:FieldOn(RF detect)"));
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			TransferMessage(_T("@CARDEVENT:CardDeactivated"));
		}break;
	case AQEventCardKind::CardActivated:
		{
			TransferMessage(_T("@CARDEVENT:CardActivated"));
		}break;
	case AQEventCardKind::FieldOff:
		{
			TransferMessage(_T("@CARDEVENT:FieldOff(RF Lost)"));
		}break;
	case AQEventCardKind::Transaction:
		{
			TransferMessage(_T("@CARDEVENT:Transaction"));
			//Tagging Message
			if(nFlags==SW_SHOW)
			{
				//PostMessage(WM_TAGGINGMESSAGE, (WPARAM)MainDlgdefine::NfcTaggingComplet, NULL);
			}
			else if(ModeType==NfcModeType::NfcModeType_Card)
			{
				GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::card_transfer, 0);
				PollingStop(0);
			}
		}break;
	case AQEventCardKind::LicenseError:
		{
			TransferMessage(_T("@ERROR:LicenseError"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CMainDlg::GeneralEventFunc(LPVOID lpThreadParameter, GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
{
	CMainDlg* mdlg = (CMainDlg*)lpThreadParameter;
	return mdlg->GeneralEventMessage(kind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CMainDlg::GeneralEventMessage(GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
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
						if(ModeType!=NfcModeType::NfcModeType_None)
						{
							ModeType=NfcModeType::NfcModeType_None;
							GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::nfc_stop, 0);
						}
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
						firmwareversion.Format("%s",versionbuff);
						TransferMessage(firmwareversion);
						GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::nfc_open, 0);
						//nfc open 시 window show
						DllWindowPos(0,0,0,0,nFlags);
						bAQStart = AQErrorCode::Any_Ok;
					}
					break;
				case AQErrorCode::Any_E_FWUpdateReady:
					{
						TransferMessage(_T("@ERROR:FWUpdate Ready"));
					}
					break;
				case AQErrorCode::Any_E_Resp:
					{
						TransferMessage(_T("@ERROR:NFC Resp Error"));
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
			TransferMessage(_T("@READEREVENT:TargetDiscovered(Taget detect)"));

			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
					TransferMessage(_T("TypeA"));
					switch(TrafficCmdKind)
					{
					case TrafficCard::nonecard:
						{

						}break;
#ifdef TMONEY
					case TrafficCard::tmoney_data:
					case TrafficCard::tmoney_datahtml:
					case TrafficCard::tmoney_dataparser:
						{
							TMoneyDataRead();
						}break;
					case TrafficCard::tmoney_balance:
					case TrafficCard::tmoney_balancehtml:
					case TrafficCard::tmoney_balanceparser:
						{
							TMoneyBalance();
						}break;
#endif //TMONEY
					default:TrafficCmdKind=TrafficCard::nonecard;
						break;
					}
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					TransferMessage(_T("MifareEtcTag"));
					switch(TrafficCmdKind)
					{
#ifdef TMONEY
					case TrafficCard::tmoney_data:
					case TrafficCard::tmoney_datahtml:
					case TrafficCard::tmoney_dataparser:
					case TrafficCard::tmoney_balance:
					case TrafficCard::tmoney_balancehtml:
					case TrafficCard::tmoney_balanceparser:
						{
							PostMessage(WM_TAGGINGMESSAGE, (WPARAM)MainDlgdefine::NfcTCardbalancefail, NULL);
							SendTrafficCopyData(TrafficCard::tmoney_combiMifare, NULL, 0);
						}break;
#endif //TMONEY
					}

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
						CString TagDoc = _T("@READERTAG:");
						while (TRUE)
						{
							int temppos = 0;
							byte ParserTemp11[MAX_COMMANDDATA];
							int ParserTemp11len=MAX_COMMANDDATA;
							AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
							if(er == AQErrorCode::Any_Ok)
							{
								CString nfcdata((TCHAR*)ParserTemp11, ParserTemp11len);
								TransferMessage(TagDoc + nfcdata);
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
					switch(TrafficCmdKind)
					{
					case TrafficCard::nonecard:
						{

						}break;
#ifdef TMONEY
					case TrafficCard::tmoney_data:
					case TrafficCard::tmoney_datahtml:
					case TrafficCard::tmoney_dataparser:
					case TrafficCard::tmoney_balance:
					case TrafficCard::tmoney_balancehtml:
					case TrafficCard::tmoney_balanceparser:
						{
							PostMessage(WM_TAGGINGMESSAGE, (WPARAM)MainDlgdefine::NfcTCardbalancefail, NULL);
							SendTrafficCopyData(TrafficCard::tmoney_combiMifare, NULL, 0);
						}break;
#endif //TMONEY
					default:TrafficCmdKind=TrafficCard::nonecard;
						break;
					}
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
			TransferMessage(_T("@READEREVENT:TargetEventLost(Taget Lost)"));
			PostMessage(WM_HTMLTAGRESETMESSAGE, 5, NULL);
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
			TransferMessage(_T("@P2PEVENT:NfcActivated"));
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			TransferMessage(_T("@P2PEVENT:NfcDeactivated"));
		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			TransferMessage(_T("@P2PEVENT:NfcReciveData"));
		}break;
	case AQEventP2PKind::NfcNppData:
		{
			TransferMessage(_T("@P2PEVENT:NfcNppData(Data Recive)"));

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
				CString TagDoc = _T("@P2PTAG:");
				while (TRUE)
				{
					int temppos = 0;
					byte ParserTemp11[MAX_COMMANDDATA];
					int ParserTemp11len=MAX_COMMANDDATA;
					AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
					if(er == AQErrorCode::Any_Ok)
					{
						CString nfcdata((TCHAR*)ParserTemp11, ParserTemp11len);
						TransferMessage(TagDoc + nfcdata);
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
			TransferMessage(_T("@P2PEVENT:Llcp_Activated(Taget detect)"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			TransferMessage(_T("@P2PEVENT:Llcp_DeActivated(Taget Lost)"));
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
			TransferMessage(_T("@FIRMWAREEVENT:FirmUpate_Start"));
			GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::firm_start, 0);
		}break;
	case FirmUpdateEventKind::FirmUpate_Run:
		{
			CString str;
			str.Format(_T("@FIRMWAREEVENT:FirmUpate_Run : %s"), (char*) eventdata);
			TransferMessage(str);
			CString firmup((char*)eventdata, eventdatalen);
			vector<CString> Token;
			Token.clear();
			CTypeChangHelp::Tokenize(firmup.GetBuffer(0), Token);
			UINT Datalen=0;
			UINT Uplen=0;
			CTypeChangHelp::stringtoUINT(Token[1], Datalen);
			CTypeChangHelp::stringtoUINT(Token[2], Uplen);
			GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::firm_run, LPARAM(Uplen*100/Datalen));
		}break;
	case FirmUpdateEventKind::FirmUpate_Stop:
		{
			TransferMessage(_T("@FIRMWAREEVENT:FirmUpate_Stop"));
			GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::firm_stop, 0);
		}break;
	case FirmUpdateEventKind::FirmUpate_BinFileLoad:
		{
			TransferMessage(_T("@FIRMWAREEVENT:FirmUpate_BinFileLoad"));
		}break;
	case FirmUpdateEventKind::FirmUpate_Success:
		{
			TransferMessage(_T("@FIRMWAREEVENT:FirmUpate_Success"));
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
	case FirmUpdateEventKind::FirmUpate_FileSizeZero:
		{
			TransferMessage(_T("@FIRMWAREEVENT:FirmUpate_FileSizeZero"));
		}break;
	case FirmUpdateEventKind::FirmUpate_UpdateComplet:
		{
			TransferMessage(_T("@FIRMWAREEVENT:FirmUpate_UpdateComplet"));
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
		TransferMessage(_T("@ERROR:Not NFC"));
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
		case AQErrorCode::Any_E_SamEmpty:
			{
				TransferMessage(_T("@ERROR:Sam Empty"));
			}break;
		case AQErrorCode::Any_E_SamInvalidLicense:
			{
				TransferMessage(_T("@ERROR:Sam Invalid License Error"));
			}break;
		case AQErrorCode::Any_E_FWUpdateReady:
			{
				TransferMessage(_T("@ERROR:FWUpdate Ready"));
			}
			break;
		case AQErrorCode::Any_E_Resp:
			{
				TransferMessage(_T("@ERROR:NFC Resp Error"));
			}
			break;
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
		TransferMessage(_T("@ERROR:Not NFC"));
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
				TransferMessage(_T("===========P2P Client Mode===================="));
				TransferMessage(_T("P2P Client Mode Data Write 성공"));
				CString writeTag;
				writeTag.Format(_T("Tag : %s"),strMsg);
				TransferMessage(writeTag);
				b = TRUE;
			}break;
		case AQErrorCode::Any_E_FWUpdateReady:
			{
				TransferMessage(_T("@ERROR:FWUpdate Ready"));
			}
			break;
		case AQErrorCode::Any_E_Resp:
			{
				TransferMessage(_T("@ERROR:NFC Resp Error"));
			}
			break;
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
		TransferMessage(_T("@ERROR:Not NFC"));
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
			TransferMessage(_T("===========P2p Server Mode===================="));
			TransferMessage(_T("P2p Server 성공"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("@ERROR:P2P Server Fail"));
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
		TransferMessage(_T("@ERROR:Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_TypeA);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("===========Reader Mode Atype===================="));
			TransferMessage(_T("Reader Mode Atype Start 성공"));
			b = TRUE;
		}break;
	default:
		{
			TransferMessage(_T("@ERROR:Reader Mode Atype Start Fail"));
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
		TransferMessage(_T("@ERROR:Not NFC"));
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
			TransferMessage(_T("@ERROR:Reader Mode Btype Start Fail"));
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
		TransferMessage(_T("@ERROR:Not NFC"));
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
			TransferMessage(_T("@ERROR:Reader Mode Felica Start Fail"));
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
		TransferMessage(_T("@ERROR:Not NFC"));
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
			TransferMessage(_T("@ERROR:Reader Mode ISO15693 Start Fail"));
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
	if(HtmlDlg.Lookup(strTabActive))
	{		
		HtmlDlg[strTabActive]->CallWebPage(urlpage);
	}
	PollingStop(0);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::DllWindowPos(int _left, int _top, int cx, int cy, int flage)
{
	if(HtmlDlg.Lookup(strTabActive))
	{
		int xPos=WinDLLxPos;
		int yPos=WinDLLyPos;
		int cxPos=WinDLLcxPos;
		int cyPos=WinDLLcyPos;
		if(_left!=WinDLLxPos || _top!=WinDLLyPos || cx!=WinDLLcxPos || cy!=WinDLLcyPos)
		{
			if(_left!=0 || _top!=0 || cx!=0 || cy!=0)
			{
				xPos=_left;
				yPos=_top;
				cxPos=cx;
				cyPos=cy;
			}
		}
		switch(flage)
		{
		case SW_HIDE:
			{
				pMainDlg->baseWebCall();
				PostMessage(WM_HTMLTAGRESETMESSAGE, 5, NULL);
				SetWindowPos(NULL,0,0,0,0,SWP_HIDEWINDOW);
			}
			break;
		case SW_SHOW:
			{
				SetWindowPos(NULL,xPos,yPos,cxPos,cyPos,SWP_SHOWWINDOW);
				HtmlDlg[strTabActive]->SetHtmlWindowPos(flage);
			}
			break;
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::NFCTagWrite(byte mode, LPCTSTR TagData, int redirect)
{
	BOOL b = FALSE;
	if(nFlags == SW_HIDE)
	{
		CString strCurrentUrl;
		CString url = TagData;
		TAGDATAPair tag = Tagdata.Lookup(redirect);
		if(tag)
		{
			strCurrentUrl=tag->m_value+url;
		}
		else
		{
			CString urlh = _T("#$,URLBASE$http://aqtouch.com");
			if(urlh.Compare(url.Left(urlh.GetLength()))==0)
			{
				strCurrentUrl = url;
			}
			else
			{
				strCurrentUrl = _T("#$,URLBASE$http://aqtouch.com/");
				strCurrentUrl+=url;
			}
		}
		ModeType = (NfcModeType::Enum)mode;
		switch(ModeType)
		{
		case NfcModeType::NfcModeType_Card:
			{
				b = CardModeTagWrite(strCurrentUrl);
				if(b)
				{
					GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::card_mode, 0);
				}
			}
			break;
		case NfcModeType::NfcModeType_P2PWrite:
			{
				 b = P2PClientModeTagWrite(strCurrentUrl);
				 if(b)
				 {
					 GetParent().PostMessage(WM_AQDEVICEEVENTMSG, NfcJusticeEventMsg::p2p_modeclient, 0);
				 }
			}
			break;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::NFCTagRead(byte mode)
{
	BOOL b = FALSE;
	if(nFlags == SW_HIDE)
	{
		ModeType = (NfcModeType::Enum)mode;
		switch(ModeType)
		{
		case NfcModeType::NfcModeType_P2PServer:
			{
				b = P2PServerMode();
			}
			break;
		case NfcModeType::NfcModeType_ReaderA:
			{
				b = ReaderModeAtypeMode();
			}
			break;
		case NfcModeType::NfcModeType_ReaderB:
			{
				b = ReaderModeBtypeMode();
			}
			break;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::PollingStop(int tm)
{
	AQErrorCode::Enum error = AQDevice.AQNfcDelayPollingStop(GeneralEventFunc, tm);
	if(error == AQErrorCode::Any_Ok)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::GetAQSerial(char* _serial, int& _seiallen)
{
	AQErrorCode::Enum error = AQDevice.SERIALNumberRead((byte*)_serial, _seiallen);
	if(error == AQErrorCode::Any_Ok)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::FirmwareUpdate(char* _fileName, int _fileNamelen)
{
	CString firmfile(_fileName, _fileNamelen);
	if(GAFileStream::FileExist(firmfile)==FALSE)
	{
		for(int i = 0; i <(int) FirmName.size(); i++)
		{
			if(firmwareversion.Compare(FirmName[i].Right(8).Left(4)) < 0)
			{
				TransferMessage(_T("FirmwareUpdate"));
				TransferMessage(FirmName[i]);
				bAQStart = AQErrorCode::Any_E_FWUpdateReady;
				AQErrorCode::Enum error = AQDevice.SetFirmwareUpdateMode(FirmwareUpdateEventFunc, FirmName[i].GetBuffer(0), FirmName[i].GetLength());
				if(error == AQErrorCode::Any_Ok)
					return TRUE;
				return FALSE;
			}
		}
	}
	bAQStart = AQErrorCode::Any_E_FWUpdateReady;
	AQErrorCode::Enum error = AQDevice.SetFirmwareUpdateMode(FirmwareUpdateEventFunc, firmfile.GetBuffer(0), firmfile.GetLength());
	if(error == AQErrorCode::Any_Ok)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Firmware version
//|
//---------------------------------------------------------------
BOOL CMainDlg::GetFirmwareVersion(char* version, int& versionlen)
{
	AQErrorCode::Enum error = AQDevice.GetFirmwareVersion((byte*)version, versionlen);
	if(error == AQErrorCode::Any_Ok)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
UINT CMainDlg::FirmwareUpdate(CString v)
{
	if(v.Compare(_T("0.50"))>0)
	{
		for(int i = 0; i <(int) FirmName.size(); i++)
		{
			if(v.Compare(FirmName[i].Right(8).Left(4)) < 0)
			{
				TransferMessage(_T("FirmwareUpdate"));
				TransferMessage(FirmName[i]);
				bAQStart = AQErrorCode::Any_E_FWUpdateReady;
				AQErrorCode::Enum error = AQDevice.SetFirmwareUpdateMode(FirmwareUpdateEventFunc, FirmName[i].GetBuffer(0), FirmName[i].GetLength());
				if(error == AQErrorCode::Any_Ok)
					return TRUE;
				return FALSE;
			}
		}
	}
	return 0xFFFFFFFF;;
}
//--------------------------------------------------------------
//|
//|Html View Dlg Message
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnHtmlViewDlgMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch (uMsg)
	{
	case WM_HTMLTAGWRITEMESSAGE:
		{
			HtmlTagWriteEventMsg(wParam, lParam);
		}break;
	case WM_HTMLTAGRESETMESSAGE:
		{
			HtmlTagResetMsg(wParam, lParam);
		}break;
	case WM_HTMLTRAFFICCARDMESSAGE:
		{
			HtmlTrafficCardMsg(wParam, lParam);
		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|Tagging Messsage
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnTaggingMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch (uMsg)
	{
	case WM_TAGGINGMESSAGE:
		{            
			NfcTaggingMessage(wParam, lParam);
		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|컨트롤 이벤트 메시지 처리를 위한 데이터 저장
//|
//---------------------------------------------------------------
void CMainDlg::EventMsgData(vecFileStreamString eventLoadData)
{
	CString UIEventsize;
	UIEventsize.Format(_T("%s : %d"), _T("EventMsgData"), eventLoadData.size());
	TransferMessage(UIEventsize);

	UINT findid;
	vector<CString> eventToken;
	for (int i = 0; i < (int)eventLoadData.size(); i++)
	{
		findid=0;
		eventToken.clear();
		CTypeChangHelp::FirstTokenize(eventLoadData[i].GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], findid);
		UIevent[findid]=eventToken[1];
		TransferMessage(eventToken[1]);
	}
}
//--------------------------------------------------------------
//|
//|Taggging 시 작동값
//|
//---------------------------------------------------------------
void CMainDlg::TaggingEventMsgData(vecFileStreamString TaggingeventLoadData)
{
	CString TaggingEvent;
	TaggingEvent.Format(_T("%s : %d"), _T("TaggingEventMsgData"), TaggingeventLoadData.size());
	TransferMessage(TaggingEvent);

	UINT findid;
	vector<CString> eventToken;
	for (int i = 0; i < (int)TaggingeventLoadData.size(); i++)
	{
		findid=0;
		eventToken.clear();
		CTypeChangHelp::FirstTokenize(TaggingeventLoadData[i].GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], findid);
		Taggingevent[findid]=eventToken[1];
		TransferMessage(eventToken[1]);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::NfcTagStringData(vecFileStreamString CmdLoadData)
{
	for (int i = 0; i < (int)CmdLoadData.size(); i++)
	{
		vector<CString> tokens;
		CTypeChangHelp::FirstTokenize(CmdLoadData[i].GetBuffer(0), tokens);
		int keyint = _tcstol(tokens[0], NULL, 10); 
		Tagdata[keyint]=tokens[1];
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::NfcCLSIDTagStringData(vecFileStreamString clsidtag)
{
	for (int i = 0; i < (int)clsidtag.size(); i++)
	{
		vector<CString> tokens;
		CTypeChangHelp::FirstTokenize(clsidtag[i].GetBuffer(0), tokens);
		ClsidTag[tokens[0]]=tokens[1];
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL   CMainDlg::CommandDataWriteSetting(UINT cmdnum, CString _TagString)
{
	BOOL b=FALSE;
	BOOL bExist=FALSE;

	char MakeTagData[MAX_COMMANDDATA];
	memset(MakeTagData, 0, MAX_COMMANDDATA);
	int MakeTagDatalen = 0;
	CLSIDTagMapPair clisdtag = ClsidTag.Lookup(_TagString);
	if(clisdtag)
	{
		memcpy(&MakeTagData[MakeTagDatalen], clisdtag->m_value, clisdtag->m_value.GetLength());
		MakeTagDatalen = clisdtag->m_value.GetLength();
	}
	else if(cmdnum)
	{
		memcpy(&MakeTagData[MakeTagDatalen], Tagdata[cmdnum], Tagdata[cmdnum].GetLength());
		MakeTagDatalen = Tagdata[cmdnum].GetLength();
	}
	if(_TagString.GetLength() > 0)
	{
		memcpy(&MakeTagData[MakeTagDatalen], _TagString, _TagString.GetLength());
		MakeTagDatalen += _TagString.GetLength();
	}
	//Call back Function Setting
	TaggingId=cmdnum;
	b = CardModeTagWrite(MakeTagData);
	return b;
}
//--------------------------------------------------------------
//|
//| UI 
//|
//---------------------------------------------------------------
BOOL CMainDlg::NfcTaggingMessage(WPARAM wParam, LPARAM lParam)
{
	BOOL b=FALSE;
	switch ((MainDlgdefine::Enum)wParam)
	{
	case MainDlgdefine::NfcTaggingComplet:
		{
			CString TaggingEventdt;
			if(Taggingevent.Lookup(TaggingId, TaggingEventdt))
			{
				//Tagging Pop Dlg
				vector<CString> TaggingToken;
				CTypeChangHelp::Tokenize(TaggingEventdt.GetBuffer(0), TaggingToken);
				//complet javascript function call
				if(HtmlDlg.Lookup(strTabActive))
				{
					//완료 메시지 수신 시 진행 상태 호출
					if(TaggingToken[0].Compare(_T("00")))	
					{
						TransferMessage(TaggingToken[0].Right(4));
						if(TaggingToken[0].Right(4).CompareNoCase(_T("html"))==0)
						{
							CallWebPage(TaggingToken[0]);
							HtmlDlg[strTabActive]->CompletCall(_T("complete"));
							TransferMessage(_T("html page call"));
						}
						else
						{
							HtmlDlg[strTabActive]->CallJSripte(TaggingToken[0], P2PTagString);
							P2PTagString=_T("");
							TransferMessage(_T("html page call not"));
						}
					}
					UINT CompletSet;
					CTypeChangHelp::stringtoUINT(TaggingToken[1], CompletSet);
					if(CompletSet)
					{
						PostMessage(WM_HTMLTAGRESETMESSAGE, CompletSet, NULL);
					}
				}
				//사운드
				//GASound::SoundPlay(UIRoot+_T("\\")+TaggingToken[1]);
				//sound.SetSoundPlay(UIRoot+_T("\\")+TaggingToken[1]);
			}
		}break;
	case MainDlgdefine::NfcTCardInquiry:
		{
			HtmlDlg[strTabActive]->CallJSripte(_T("buscard"), trafficdata);
		}break;
	case MainDlgdefine::NfcTCardbalance:
		{
			HtmlDlg[strTabActive]->CallJSripte(_T("balance"), trafficbalance);
		}break;
	case MainDlgdefine::NfcTCardbalancefail:
		{
			HtmlDlg[strTabActive]->CallJSripte(_T("fail"), _T(""));
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainDlg::HtmlTagWriteEventMsg(WPARAM wParam, LPARAM lParam)
{
	if(HtmlDlg.Lookup(strTabActive))
	{
		TransferMessage(HtmlDlg[strTabActive]->HtmlActivePageName());
	}
	CString str = (LPTSTR)lParam;
	TransferMessage(str);
	if(UIevent.IsEmpty()) return;
	CString Eventdt;
	if(UIevent.Lookup(wParam, Eventdt))
	{
		UINT EventType=0;
		vector<CString> eventToken;
		CTypeChangHelp::FirstTokenize(Eventdt.GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], EventType);
		switch (EventType)
		{
		case 1:
			{
				UINT Tagid=0;
				vector<CString> TagToken;
				CTypeChangHelp::Tokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				if(CommandDataWriteSetting(Tagid, str))
				{
					TaggingId = Tagid;
					if(HtmlDlg.Lookup(strTabActive))
					{		
						if(TagToken.size()>=2 && TagToken[1].Compare(_T("00")))	
						{
							HtmlDlg[strTabActive]->CallJSripte(TagToken[1]);
						}
					}
				}
			}break;
		}
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainDlg::HtmlTagResetMsg(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case 4:
		{
			//Polling Stop
			TransferMessage(_T("html message PollingStop"));
			AQErrorCode::Enum error = AQDevice.PollingStop();

		}break;
	case 5:
		{
			//Polling Stop
			TransferMessage(_T("device event message PollingStop"));
			AQErrorCode::Enum error = AQDevice.PollingStop();
		}break;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainDlg::HtmlTrafficCardMsg(WPARAM wParam, LPARAM lParam)
{
	TransferMessage(_T("traffic card Message"));
	TrafficCmdKind=(TrafficCard::Enum)wParam;
	ReaderModeAtypeMode();
}
BOOL CMainDlg::TrafficCardService(TrafficCard::Enum traffickind)
{
	BOOL b = FALSE;
	if(nFlags == SW_HIDE)
	{
		TrafficCmdKind=traffickind;
		b=ReaderModeAtypeMode();
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnCopyData(CWindow wnd, PCOPYDATASTRUCT pCopyDataStruct)
{
	DWORD code = pCopyDataStruct->dwData;
	DWORD cbData = pCopyDataStruct->cbData;

	byte* vc_b = NULL;
	if(cbData)
	{
		vc_b = new byte[cbData+5];
		memset(&vc_b[0], NULL, cbData+5);
		memcpy(&vc_b[0], &cbData, 4);
		memcpy(&vc_b[4], pCopyDataStruct->lpData, cbData);
	}

	TransferMessage(_T("CopyData Revice"));

	PostMessage(WM_IPCATOM, code, (LPARAM)vc_b);
	return TRUE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMainDlg::SendTrafficCopyData(TrafficCard::Enum kind, byte* data, int len)
{
	byte vc_b[MAX_COMMANDDATA];
	memset(vc_b, NULL, MAX_COMMANDDATA);
	COPYDATASTRUCT MyCDS;
	MyCDS.dwData=kind;
	MyCDS.cbData = len;
	memcpy(&vc_b[0], &data[0], len); //복사
	MyCDS.lpData = &vc_b[0];
	GetParent().SendMessage(WM_COPYDATA, NULL,(LPARAM)(LPVOID)&MyCDS);
	return TRUE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMainDlg::TrafficDataParser(byte* data, int len, CString& trafficdata)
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
BOOL CMainDlg::HtmlTransferTrafficData(CString trafficdata)
{
	return TRUE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CString CMainDlg::TMoneyDataParser(byte* data, int len)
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
CString CMainDlg::TMoneyBCDDataParser(byte* data, int len)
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
CString CMainDlg::TMoneyBCDDateParser(byte* data, int len)
{
	CString returnvalue=_T("");
	if((data[0]>>4)==0x02 && (data[0] & 0x0f) == 0x00)
	{
		int yyyy= 0, MM= 0, dd= 0, hh= 0, mm= 0, ss = 0;

		CString strdata;;
		yyyy += (data[0]>>4) * 1000;
		yyyy += (data[0] & 0x0f) * 100;
		yyyy += (data[1]>>4) * 10;
		yyyy += (data[1] & 0x0f);
		strdata.Format(_T("%04d"), yyyy);
		returnvalue+=strdata;

		MM += (data[2]>>4) * 10;
		MM += (data[2] & 0x0f);
		strdata.Format(_T("%02d"), MM);
		returnvalue+=strdata;

		dd += (data[3]>>4) * 10;
		dd += (data[3] & 0x0f);
		strdata.Format(_T("%02d"), dd);
		returnvalue+=strdata;
	
		hh += (data[4]>>4) * 10;
		hh += (data[4] & 0x0f);
		strdata.Format(_T("%02d"), hh);
		returnvalue+=strdata;

		mm += (data[5]>>4) * 10;
		mm += (data[5] & 0x0f);
		strdata.Format(_T("%02d"), mm);
		returnvalue+=strdata;

		ss += (data[6]>>4) * 10;
		ss += (data[6] & 0x0f);
		strdata.Format(_T("%02d"), ss);
		returnvalue+=strdata;
	}
	else
	{
		returnvalue=_T("00000000000000");
	}
	return returnvalue;
}
void CMainDlg::SharedDebugWriteFile(CString DebugString)
{
	GAFileStream::FolderMake(_T("AQNFCSharedLog"));
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("AQNFCSharedLog/SharedLog-%02d-%02d-%02d.log"),dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour());
	CString Data;
	Data.Format(_T("%02d,%02d,%s\r\n"), dateTime.GetMinute(), dateTime.GetSecond(), DebugString);
	GAFileStream::CreateWriteFile(strtime.GetBuffer(0),(BYTE*)Data.GetBuffer(0), Data.GetLength(), FILE_END);
}
void CMainDlg::OnTimer(UINT_PTR nIDEvent)
{
	switch(TimerMsg::Enum(nIDEvent))
	{
	case TimerMsg::TimeCheck:
		{
			static CString LogPath = _T("");
			if(LogPath.Compare(_T(""))==0)
			{
				TCHAR ModuleName[MAX_PATH]={0,};
				_tcscpy_s(ModuleName, MAX_PATH, ExternModuleName);
				TCHAR* UIpoint = _tcsrchr(&ModuleName[0], '\\');
				(UIpoint+1)[0]=NULL;
				CString FilePath = ModuleName;

				LogPath = FilePath+_T("AQDeviceLogFile");
			}
			vecFileStreamString logfile;
			GAFileStream::DirectoryFileFind(LogPath, logfile);
			if(logfile.size()>=2)
			{
				ZipMake();
			}
		}break;
	}
}
#ifdef TMONEY
void CMainDlg::TMoneyDataRead()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	BOOL bInquiry=FALSE;
	if(Tmoney.AppletSelect(sendData, sendDatalen))
	{
		CString SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
		TransferMessage(SendString);
		if(AQDevice.GetNfcApduCommand(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			byte balancenum = 0x01;
			trafficdata=_T("");
			while(TRUE)
			{
				CString traffictemp=_T("");
				sendDatalen=MAX_COMMANDDATA;
				if(Tmoney.ReadRecord(balancenum, sendData, sendDatalen))
				{
					SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
					TransferMessage(SendString);
					if(AQDevice.GetNfcApduCommand(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
					{
						TransferMessage(_T("inquiry succese"));
						switch(TrafficCmdKind)
						{
						case TrafficCard::tmoney_data:
							{
								SendTrafficCopyData(TrafficCard::tmoney_data, RespData, RespDatalen);
							}break;
						case TrafficCard::tmoney_datahtml:
						case TrafficCard::tmoney_dataparser:
							{
								if(RespDatalen)
								{
									TrafficDataParser(RespData, RespDatalen, traffictemp);
									TransferMessage(CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen));
									TransferMessage(traffictemp);
									trafficdata+=traffictemp;
								}
							}break;
						}
						balancenum += 0x01;
					}
					else
					{
						if(balancenum!=0x01)
						{
							TransferMessage(_T("inquiry end"));
							switch(TrafficCmdKind)
							{
							case TrafficCard::tmoney_data:
								{
									SendTrafficCopyData(TrafficCard::end, NULL, 0);
								}break;
							case TrafficCard::tmoney_datahtml:
								{
									TransferMessage(trafficdata);
									PostMessage(WM_TAGGINGMESSAGE, (WPARAM)MainDlgdefine::NfcTCardInquiry, NULL);
									bInquiry=TRUE;
								}break;
							case TrafficCard::tmoney_dataparser:
								{
									SendTrafficCopyData(TrafficCard::tmoney_dataparser,(byte*) trafficdata.GetBuffer(0), trafficdata.GetLength());
								}break;
							}
						}
						else
						{
							TransferMessage(_T("inquiry failed"));
							switch(TrafficCmdKind)
							{
							case TrafficCard::tmoney_data:
							case TrafficCard::tmoney_dataparser:
								{
									SendTrafficCopyData(TrafficCard::nonecard, NULL, 0);
								}break;
							case TrafficCard::tmoney_datahtml:
								{
								}break;
							}
						}
						TrafficCmdKind=TrafficCard::end;
						break;
					}
				}
			}

		}
		else
		{
			SendTrafficCopyData(TrafficCard::tmoney_nottmoneycard, NULL, 0);
		}
	}
	if(bInquiry==FALSE)
	{
		PostMessage(WM_TAGGINGMESSAGE, (WPARAM)MainDlgdefine::NfcTCardbalancefail, NULL);
	}
}
void CMainDlg::TMoneyBalance()
{
	byte sendData[MAX_COMMANDDATA];
	int  sendDatalen=MAX_COMMANDDATA;
	byte RespData[MAX_COMMANDDATA];
	int  RespDatalen=MAX_COMMANDDATA;
	BOOL bbalance=FALSE;
	if(Tmoney.AppletSelect(sendData, sendDatalen))
	{
		CString SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
		TransferMessage(SendString);
		if(AQDevice.GetNfcApduCommand(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			trafficbalance=_T("");
			sendDatalen=MAX_COMMANDDATA;
			if(Tmoney.ReadBalance(sendData, sendDatalen))
			{
				SendString = CTypeChangHelp::byteToHexbyteValue(sendData, sendDatalen);
				TransferMessage(SendString);
				if(AQDevice.GetNfcApduCommand(sendData, sendDatalen, RespData, RespDatalen)==AQErrorCode::Any_Ok)
				{
					TransferMessage(_T("inquiry succese"));
					switch(TrafficCmdKind)
					{
					case TrafficCard::tmoney_balance:
						{
							SendTrafficCopyData(TrafficCard::tmoney_balance, RespData, RespDatalen);
						}break;
					case TrafficCard::tmoney_balancehtml:
						{
							trafficbalance = TMoneyDataParser(&RespData[0], 4);
							TransferMessage(trafficbalance);
							PostMessage(WM_TAGGINGMESSAGE, (WPARAM)MainDlgdefine::NfcTCardbalance, NULL);
						}break;
					case TrafficCard::tmoney_balanceparser:
						{
							trafficbalance = TMoneyDataParser(&RespData[0], 4);
							TransferMessage(trafficbalance);
							SendTrafficCopyData(TrafficCard::tmoney_balanceparser,(byte*) trafficbalance.GetBuffer(0), trafficbalance.GetLength());
						}break;
					}
					bbalance=TRUE;
				}
				else
				{
					TransferMessage(_T("inquiry failed"));
					switch(TrafficCmdKind)
					{
					case TrafficCard::tmoney_balance:
					case TrafficCard::tmoney_balanceparser:
						{
							SendTrafficCopyData(TrafficCard::nonecard, NULL, 0);
						}break;
					case TrafficCard::tmoney_balancehtml:
						{
						}break;
					}
				}
				TrafficCmdKind=TrafficCard::end;
			}
		}
		else
		{
			SendTrafficCopyData(TrafficCard::tmoney_nottmoneycard, NULL, 0);
		}
	}
	if(bbalance==FALSE)
	{
		PostMessage(WM_TAGGINGMESSAGE, (WPARAM)MainDlgdefine::NfcTCardbalancefail, NULL);
	}
}
#endif //TMONEY
#ifdef WINDLGLOG
//--------------------------------------------------------------
//|
//|에러 파일 출력 전역함수
//|
//---------------------------------------------------------------
void CMainDlg::DebugWriteFile(CString ErrorString)
{
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("%s/AQLog-%02d-%02d-%02d.log"),AQComponentDebugPath,dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour());
	GAFileStream::CreateWriteFile(strtime.GetBuffer(0),(BYTE*)ErrorString.GetBuffer(0), ErrorString.GetLength(), FILE_END);
}
#endif //WINDLGLOG