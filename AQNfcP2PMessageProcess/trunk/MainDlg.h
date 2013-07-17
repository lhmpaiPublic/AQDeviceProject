// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CMainDlg : public CDialogImpl<CMainDlg>, public CUpdateUI<CMainDlg>,
		public CMessageFilter, public CIdleHandler
{
	//폰트 설정
	LOGFONT fontinfo;
	COLORREF fontcolor;

	//AQ Device 객체
	CAQdeviceCmd AQDevice;
	//실행 상태 판단
	AQErrorCode::Enum bAQStart;

	//P2P 서버 타입, 클라이언트 타입 구분
	BOOL bP2PServerStart;

	CString CallAppName;

	CString NFCTagMessage;
	// 트라이 아이콘이 생성된 상태인가를 판단하는 변수
	BOOL  m_bIsTrayIcon;

	//
	AQNfcStartMode::Enum NfcMode;
public:
	enum { IDD = IDD_MAINDLG };

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnIdle();

	BEGIN_UPDATE_UI_MAP(CMainDlg)
	END_UPDATE_UI_MAP()

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		COMMAND_ID_HANDLER(ID_MENU_END, OnOK)
		COMMAND_ID_HANDLER(ID_MENU_OPEN, OnOpen)
		COMMAND_ID_HANDLER(ID_MENU_HIDE, OnHide)
		MSG_WM_GETMINMAXINFO(OnGetMinMaxInfo) 
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MESSAGE_HANDLER(WM_MAINDLGMESSAGE, OnMainDlgUserMessage)
		MESSAGE_HANDLER(WM_TRAYICON_MSG, TrayIconMsg)
		//프로세서 간 통신
		MESSAGE_HANDLER(WM_IPCATOM, OnIpcAtomMessage)
		//
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		//컨트롤로 통지 메시지
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
	//======================================================//
	//			생성자
	//======================================================//
	CMainDlg();
	//======================================================//
	//			동적 생성 객체
	//======================================================//
	//===========Class 객체 생성 클래스=====================//
	//메인 gdi
	CMainGdiDlg* gdi;
	//======================================================//
	//			일반 함수
	//======================================================//
	//======================================================//
	//			변수
	//======================================================//

	//===========Class 객체 생성 함수=====================//
	BOOL CreateObject();
	//===========Class 객체 소멸=====================//
	void Release();
	//
	void DrawWhiteText(CDC* pDC);
	//======================================================//
	//			메시지 함수
	//======================================================//
	//======================================================//
	//			초기화
	//======================================================//
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			종료버튼
	//======================================================//
	LRESULT OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//트라이아이콘 Open
	LRESULT OnOpen(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//트라이아이콘 Hide
	LRESULT OnHide(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//======================================================//
	//			종료 함수
	//======================================================//
	void CloseDialog(int nVal);
	//======================================================//
	//			버튼의 클릭 메시지 받는다
	//======================================================//
	void OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl);
	//======================================================//
	//			
	//======================================================//
	void OnMouseMove(UINT nFlags, CPoint point);
	//======================================================//
	//			
	//======================================================//
	//======================================================//
	//			
	//======================================================//
	void OnGetMinMaxInfo(LPMINMAXINFO lpMMI);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnLButtonDown(UINT nFlags, CPoint point);
	//======================================================//
	//	USER 메시지 함수		
	//======================================================//
	LRESULT OnMainDlgUserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);

	//======================================================//
	//	did app 메시지 함수		
	//======================================================//
	LRESULT OnIpcAtomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	//======================================================//
	//			
	//======================================================//
	BOOL OnEraseBkgnd(CDCHandle dc);

	//Card 모드 콜백
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);

	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);

	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	//======================================================//
	//	try icon 메시지 함수		
	//======================================================//
	LRESULT TrayIconMsg(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);

	//트라이이이콘 등록 해제 함수
	void SetTrayIcon(int nTrayFlag, UINT uTrayIconResource, CString strTooltip);
	//
	BOOL NfcStartMode(BYTE StartMode);
};
