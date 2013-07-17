// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HttpClient/HttpApi.h"
#include "HttpClient/WinHttpApi.h"

#include <MsXml2.h>
#include "xml/MSXmlParser.h"
#include "GdiDlg/MainGdiDlg.h"

#include "DebugDlg/DebugDlg.h"
#include "MainDlg.h"

CString MyName=_T("");
//
ATOM Atom=0;
//
CString AtomData=_T("");

//
#define  TRAYICON_TIP _T("NfcProc")
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainDlg::CMainDlg():
gdi(NULL),
CallAppName(_T("Defult")),
NFCTagMessage(_T(""))
{}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message==WM_LBUTTONDBLCLK)
	{
		return TRUE;
	}
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnIdle()
{
	return FALSE;
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	CenterWindow();

	memset(&fontinfo, 0, sizeof(LOGFONT));
	fontinfo.lfHeight   = 20;
	fontinfo.lfWeight   = 10;
	fontinfo.lfWeight   = FW_BOLD;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("MS UI Gothic"));

	fontcolor=0;

	//윈도우 이름 등록
	SetWindowText(MyName);
	// set icons
	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
	SetIcon(hIconSmall, FALSE);

	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	pLoop->AddIdleHandler(this);

	UIAddChildWindowContainer(m_hWnd);
	//=============================================
	//  Gdiplus 사용 시작
	//=============================================
	CGdiPlusBitmap::GdiStart();
	//=============================================
	// 오브젝트 생성
	//=============================================
	CreateObject();
	//=============================================

	if(AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll.dll")))
		bAQStart = AQDevice.AQNFCManager(this);
	BOOL b = FALSE;
	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
// 			//Call back Function Setting
// 			if(AQDevice.SetNFCCardMode(CardEventFunc)==Any_Ok)
// 			{
// 				b = TRUE;
// 			}
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeA)==AQErrorCode::Any_Ok)
			{
				b = TRUE;
			}
		}
		break;
	case AQErrorCode::Any_E_NotNfcOpen:
		{
			
		}
		break;
	case AQErrorCode::Any_E_NotSerialPort:
		{
			
		}
		break;
	case AQErrorCode::Any_E_NotLoadLib:
		{
			
		}
		break;
	}
	if(b==FALSE)
	{
		MessageBox(_T("AQNFC Error"), _T("Error"), MB_OK);
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		PostMessage(WM_COMMAND, wparam);
	}
	SetTrayIcon(NIM_ADD,IDI_ICON_TRAY,TRAYICON_TIP);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|객체 생성 함수
//|
//---------------------------------------------------------------
BOOL CMainDlg::CreateObject() 
{
# if DEBUGVIEWER
	CDebugDlg::CreateDebug();
#endif //DEBUGVIEWER
	//======================================
	// Main Dlg Gdi 클래스
	//======================================
	gdi = new CMainGdiDlg;
	if(gdi)
	{
		//======================================
		//=============================================
		// UI 초기화(윈도우 핸들을 넘긴다)
		//=============================================
		//SetWindowPos(NULL,0,0,1080, 1920,SWP_SHOWWINDOW);
		gdi->initDlg(m_hWnd);
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|오브젝트 객체 소멸 함수
//|
//---------------------------------------------------------------
void CMainDlg::Release()
{
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	pLoop->RemoveIdleHandler(this);
	//=============================================
	//  버튼 컨트롤 생성 제거
	//=============================================
	if(gdi)
	{
		gdi->ControlDestroy();
		delete ((CMainGdiDlg*)gdi);	gdi=NULL;
	}
	//AQ Device 실행 상태 이면 ?? Destroy
	if(bAQStart==AQErrorCode::Any_Ok)
		AQDevice.AQNFCDestroy();
	//|=============================================
	//|디버그 출력 창을 제일 나중에 종료한다
	//|==================================================
# if DEBUGVIEWER
	CDebugDlg::ReleaseDebug();
#endif //DEBUGVIEWER
	//=============================================
	//  Gdiplus 사용 종료
	//=============================================
	CGdiPlusBitmap::GdiShut();
	SetTrayIcon(NIM_DELETE,IDI_ICON_TRAY,TRAYICON_TIP);
	//
// 	COleDateTime dateTime;
// 	dateTime = COleDateTime::GetCurrentTime();
// 	CString strtime;
// 	strtime.Format(_T("%d년%02d월%02d일%02d시%02d분"),dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
// 	GAFileStream::CreateWriteFile(_T("DIDClose.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_BEGIN);
	return 0;
}
//--------------------------------------------------------------
//|
//|종료 버튼
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	//오브젝트 클래스 멤버 메모리 해제
	Release();
	//Dlg 종료 함수
	CloseDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnOpen(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	ShowWindow(SW_SHOW);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnHide(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	ShowWindow(SW_HIDE);
	return 0;
}
//--------------------------------------------------------------
//|
//|DLG 종료 함수
//|
//---------------------------------------------------------------
void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	if(gdi)
	{
		if(gdi->ButtonClickedMessage(uNotifyCode,nID)==FALSE)
			SetMsgHandled(FALSE);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
// 	RECT rc;
// 	GetClientRect(&rc);
// 	if(rc.top+50>point.y)
// 		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
}

void CMainDlg::OnGetMinMaxInfo(LPMINMAXINFO lpMMI)
{
	CRect rc; 
	GetWindowRect( rc ); 

	lpMMI->ptMaxSize.x = rc.right - rc.left; 
	lpMMI->ptMaxSize.y = rc.bottom - rc.top; 
	lpMMI->ptMaxTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMaxTrackSize.y = rc.bottom - rc.top; 
	lpMMI->ptMinTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMinTrackSize.y = rc.bottom - rc.top; 
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
	PostMessage(WM_COMMAND, wparam, 0);

	//DID 실행파일을 종료 메시지 전달
	HWND hDidWnd=::FindWindow(NULL, gdi->GetSpyExeText());
	if(hDidWnd)
	{
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		SendMessage(hDidWnd, WM_COMMAND, wparam, 0);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnMainDlgUserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	if(gdi)
	{
		gdi->MainDlgUserMessage(uMsg, wParam, lParam);
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnIpcAtomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	AQErrorCode::Enum error;
	switch (HIWORD(wParam))
	{
	case 0:
		{
			WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
			PostMessage(WM_COMMAND, wparam);
		}break;
	case 1:
		{
			if(bAQStart==AQErrorCode::Any_Ok)
			{
				TCHAR buf[BUFFSIZE_1024];
				memset(buf, 0, BUFFSIZE_1024);
				UINT u = GlobalGetAtomName((ATOM)wParam, buf, BUFFSIZE_1024);
				NFCTagMessage = buf;
				if(NFCTagMessage.GetLength())
				{
					PostMessage(WM_IPCATOM, MAKEWPARAM(0, 2));
				}
			}
		}break;
	case 2:
		{
			error = AQDevice.AQDeviceNFCData(NFCTagMessage.GetBuffer(0), MAX_COMMANDDATA);
			if(error==AQErrorCode::Any_Ok)
			{
			}
		}break;
	case 3:
		{
			TCHAR buf[BUFFSIZE_1024];
			memset(buf, 0, BUFFSIZE_1024);
			UINT u = GlobalGetAtomName((ATOM)wParam, buf, BUFFSIZE_1024);
			CallAppName = buf;
		}break;
	case 5:
		{
			HWND tohwnd=::FindWindow(NULL, CallAppName);
			if(tohwnd)
			{
				ATOM Atom = GlobalAddAtom(_T("SUCCESS"));
				if(Atom)
				{
					::SendMessage(tohwnd, WM_IPCATOM, MAKEWPARAM(Atom, 4), 0);
					GlobalDeleteAtom(Atom);
				}
			}
		}break;
	case 6:
		{
			byte vc_b[BUFFSIZE_2048]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			byte ParserTemp11[MAX_COMMANDDATA];
			CString TransString = _T("");
			if(vc_b[0]==0x03)
			{
				int lenless = vc_b[1];
				int pos = 2;
				if(lenless > 5 && (vc_b[pos]== 0xD1 || vc_b[pos]== 0xD2 || vc_b[pos]== 0x91 || vc_b[pos]== 0x92))
				{
					while (TRUE)
					{
						int temppos = 0;
						int ParserTemp11len=MAX_COMMANDDATA;
						AQErrorCode::Enum er = AQDevice.NFCDataParser(&vc_b[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
						if(er == AQErrorCode::Any_Ok)
						{
							TransString.Append((char*)ParserTemp11, ParserTemp11len);
							lenless -= temppos;
							pos += temppos;
							if(lenless<=0)
							{
								break;
							}
							else
							{
								TransString.Append(_T(","));
							}
						}
					}
				}
				else
				{
					TransString.Append((char*)&vc_b[pos], lenless);
				}
			}
			else
			{
				int lenless = vc_b[0];
				TransString.Append((char*)&vc_b[1], lenless);
			}

			HWND tohwnd=::FindWindow(NULL, CallAppName);
			if(tohwnd)
			{
				ATOM Atom = GlobalAddAtom(TransString);
				if(Atom)
				{
					::SendMessage(tohwnd, WM_IPCATOM, MAKEWPARAM(Atom, 4), 0);
					GlobalDeleteAtom(Atom);
				}
			}
		}break;
	case 7:
		{
			byte vc_b[BUFFSIZE_2048]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			HWND tohwnd=::FindWindow(NULL, CallAppName);
			if(tohwnd)
			{
				ATOM Atom = GlobalAddAtom((char*)vc_b);
				if(Atom)
				{
					::SendMessage(tohwnd, WM_IPCATOM, MAKEWPARAM(Atom, 4), 0);
					GlobalDeleteAtom(Atom);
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
BOOL CMainDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(gdi->GetBkImage(), _T("PNG"));
	CBitmap backimage = pBitmap.GetWinBitmap();
	// create memory DC
	dc.SetBkColor(RGB(255,0,0));
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(dc.m_hDC);
	CBitmapHandle pOldBitmap;

	SIZE bmSize;
	backimage.GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(backimage);
	//DrawWhiteText(pMemDC);
	dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	pMemDC -> SelectBitmap(pOldBitmap);
	delete pMemDC;
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::DrawWhiteText(CDC* pDC)
{
	CString bkText;
	bkText = gdi->GetBkText();
	if(bkText==_T("")) return;

	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);
	//충전 금액
	pDC->DrawText (bkText, -1, CRect(48,0,136,46), DT_SINGLELINE | DT_LEFT |DT_VCENTER);
	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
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
		}break;
	case AQEventCardKind::CardDeactivated:
		{
		}break;
	case AQEventCardKind::CardActivated:
		{
		}break;
	case AQEventCardKind::FieldOff:
		{
		}break;
	case AQEventCardKind::Transaction:
		{
			PostMessage(WM_IPCATOM, MAKEWPARAM(0, 5));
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
DWORD  CMainDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	AQErrorCode::Enum error;
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					// 받은 데이터 길이
					byte RespData[MAX_COMMANDDATA];
					//받은 데이터 길이
					int Resplen=MAX_COMMANDDATA;
					memset(&RespData[0], NULL, MAX_COMMANDDATA);
					int datapos = 0;
					for (int i = 4; i <= 12; i+=4)
					{
						error = AQDevice.MIFARERead(0, i, &RespData[datapos], Resplen);
						datapos+=Resplen;
					}
					if(error==AQErrorCode::Any_Ok)
					{
						UINT len = datapos;
						byte* data = new byte[len+5];
						ZeroMemory(data, len+5);
						memcpy(&data[0], &len, 4);
						memcpy(&data[4], RespData, len);
						PostMessage(WM_IPCATOM,MAKEWPARAM(0, 6),(LPARAM)data);
					}
				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
					//DebugEditCall(_T("Mifare1k4k"));
				}break;
			case ReaderModeDiscovered::TypeB:
				{
					//DebugEditCall(_T("TypeB"));
				}break;
			case ReaderModeDiscovered::Felica:
				{
					//DebugEditCall(_T("Felica"));
				}break;
			case ReaderModeDiscovered::JewelTopaz:
				{
					//DebugEditCall(_T("JewelTopaz"));
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					//DebugEditCall(_T("Iso15693"));
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			//DebugEditCall(_T("TargetEventLost"));
			if(AQDevice.PollingReStart()!=AQErrorCode::Any_Ok)
			{
				//전체 디바이스 Rest
				if(AQDevice.ModeReset_init())
				{
				}
			}
			CString MsgTagLost = _T("TagLost");
			UINT len = MsgTagLost.GetLength();
			byte* data = new byte[len+5];
			ZeroMemory(data, len+5);
			memcpy(&data[0], &len, 4);
			memcpy(&data[4], MsgTagLost.GetBuffer(0), len);
			PostMessage(WM_IPCATOM,MAKEWPARAM(0, 7),(LPARAM)data);

		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|WM_TRAYICON_MS 메세지를 받으면 구동 부분
//|
//---------------------------------------------------------------
LRESULT CMainDlg::TrayIconMsg(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{

	// 등록된 TrayIcon 클릭하면 Show....
	if(lParam == WM_LBUTTONDBLCLK)
	{
	}
	else if(lParam == WM_RBUTTONUP)
	{
		CMenu popup;
		CMenu MyMenu;
		CPoint pos;
		GetCursorPos(&pos);
		popup.LoadMenu(IDR_MENU_TRYICON);
		MyMenu=popup.GetSubMenu(0);    //'1'로 하면 두번째 메뉴가 나타난다.
		SetForegroundWindow(m_hWnd);
		MyMenu.TrackPopupMenu( TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON, pos.x, pos.y, this->m_hWnd );
		PostMessage(WM_NULL,0,0);
		SetForegroundWindow(m_hWnd);
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|트라이 아이콘 등록
//|
//---------------------------------------------------------------
void CMainDlg::SetTrayIcon(int nTrayFlag, UINT uTrayIconResource, CString strTooltip)
{
	NOTIFYICONDATA  nid;
	nid.cbSize = sizeof(nid);

	switch(nTrayFlag)
	{
	case NIM_ADD:
		{
			if(m_bIsTrayIcon == TRUE)
				return;
			nid.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;
		}break;
	case NIM_DELETE:
		{
			if(m_bIsTrayIcon == FALSE)
				return;
			nid.uFlags = 0;
		}break;
	case NIM_MODIFY:
		{
			nid.uFlags = NIF_TIP|NIF_ICON;
		}break;
	}
	if(strTooltip.GetLength())
	{
		_tcscpy_s(nid.szTip, sizeof(nid.szTip), strTooltip.GetBuffer(0));
		strTooltip.ReleaseBuffer();
	}
	nid.hWnd = this->m_hWnd; // 메인 윈도우 핸들
	nid.uID = uTrayIconResource;  // 아이콘 리소스 ID
	nid.uCallbackMessage = WM_TRAYICON_MSG; // 콜백메시지 설정
	if(nTrayFlag!=NIM_DELETE)
	{
		nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP; // 플래그 설정
		nid.hIcon = AtlLoadIconImage(uTrayIconResource); // 아이콘 로드	
	}
	else
		nid.uFlags = 0; 
	Shell_NotifyIcon(nTrayFlag, &nid);
	if(nTrayFlag==NIM_ADD)
		m_bIsTrayIcon = TRUE;
	else if(nTrayFlag==NIM_DELETE)
		m_bIsTrayIcon = FALSE;

}