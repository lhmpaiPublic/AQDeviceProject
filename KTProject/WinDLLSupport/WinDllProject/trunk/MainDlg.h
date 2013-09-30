// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CMainDlg : public CDialogImpl<CMainDlg>, public CMessageFilter
{
	//
	CBitmap backimage;
	//
	CString trafficdata;
	//
	CString trafficbalance;
	//Message Loop 스래드 MainDlg 생성
	static CThread MessageThread;
	static DWORD WINAPI MessageThreadProcess(LPVOID lphWnd);
	static BOOL bInitWtl;
	//생성 정보파일
	static CString infofile;
	//
	static BOOL bAtomMSG;
	//License SAM Number
	UINT LicenseSAMNumber;
	//
	HWND parenthWnd;
	//AQ Device 객체
	CAQdeviceCmd AQDevice;
	//
	AQErrorCode::Enum bAQStart;
	//AQ NFC Module 초기화
	BOOL initAQNafcModeul();
	//
	CString NFCSdkName;
	//
	CString LicenseDataFileName;
	//
	CString AgentName;
	//Tagging id
	UINT TaggingId;
	//펌웨어 파일
	vecFileStreamString FirmName;
	//
	TCHAR AQComponentDebugPath[MAX_PATH];

	//사운드
	CSoundPlay sound;

	// CAtlMap UIRoot Event Data 정의 파일
	typedef CAtlMap<int,CString> UIEvent;
	typedef CAtlMap<int,CString>::CPair* UIEventPair;
	UIEvent UIevent;
	void EventMsgData(vecFileStreamString eventLoadData);


	// CAtlMap UIRoot Event Data 정의 파일
	typedef CAtlMap<int,CString> TaggingEvent;
	typedef CAtlMap<int,CString>::CPair* TaggingEventPair;
	TaggingEvent Taggingevent;
	//Tagging 이벤트 처리
	void TaggingEventMsgData(vecFileStreamString TaggingeventLoadData);

	//Tag Data
	// CAtlMap UIRoot Event Data 정의 파일
	typedef CAtlMap<int,CString> TAGDATA;
	typedef CAtlMap<int,CString>::CPair* TAGDATAPair;
	TAGDATA Tagdata;
	//NFC Data(Tag String)
	void NfcTagStringData(vecFileStreamString CmdLoadData);

	//스트링 저장 CAtlMap
	CString strTabActive;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> > HtmlDlgMap;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> >::CPair* HtmlDlgMapPair;
	HtmlDlgMap HtmlDlg;

	// Tag Uri String 예외처리
	typedef CAtlMap<CString,CString,CStringElementTraits<CString> > CLSIDTagMap;
	typedef CAtlMap<CString,CString,CStringElementTraits<CString> >::CPair* CLSIDTagMapPair;
	CLSIDTagMap ClsidTag;
	//
	void NfcCLSIDTagStringData(vecFileStreamString clsidtag);
#ifdef WINDLGLOG
	//에러 파일 출력 전역함수
	void DebugWriteFile(CString ErrorString);
#endif //WINDLGLOG
public:
	static CMainDlg* pMainDlg;
	enum { IDD = IDD_MAINDLG };

	virtual BOOL PreTranslateMessage(MSG* pMsg);

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		MESSAGE_HANDLER(WM_CREATE, OnCreate)
		MESSAGE_HANDLER(WM_IPCATOM, OnAppIPCMessage)
		MESSAGE_HANDLER(WM_HTMLTAGWRITEMESSAGE, OnHtmlViewDlgMessage)
		MESSAGE_HANDLER(WM_HTMLTAGRESETMESSAGE, OnHtmlViewDlgMessage)
		MESSAGE_HANDLER(WM_HTMLTRAFFICCARDMESSAGE, OnHtmlViewDlgMessage)
		MESSAGE_HANDLER(WM_TAGGINGMESSAGE, OnTaggingMessage)
		MSG_WM_COPYDATA(OnCopyData)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_TIMER(OnTimer)
		//컨트롤로 통지 메시지
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
	//생성자
	CMainDlg();
private:
	//=======================================================//
	//			콜백 함수 정의
	//======================================================//
	//리더모드 콜백
	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	//P2P 모드 콜백
	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	//Card 모드 콜백
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	//Firmware Update 모드 콜백
	static DWORD WINAPI FirmwareUpdateEventFunc(LPVOID lpThreadParameter, FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
	//general 모드 콜백
	static DWORD WINAPI GeneralEventFunc(LPVOID lpThreadParameter, GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen);

	//클래스 함수 호출
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
	DWORD  GeneralEventMessage(GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen);
	//
	BOOL CardModeTagWrite(CString strMsg);
	//
	BOOL P2PClientModeTagWrite(CString strMsg);
	//
	BOOL P2PServerMode();
	//
	BOOL ReaderModeAtypeMode();
	//
	BOOL ReaderModeBtypeMode();
	//
	BOOL ReaderModeFelicaMode();
	//
	BOOL ReaderModeISO15693Mode();
	//
	static void ZipMake(BOOL bClose = FALSE);

	//License SAM Number
	static CString SerialNumber;
public:
	void init(LPVOID lphWnd);
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//======================================================//
	//	HtmlViewDlg Message		
	//======================================================//
	LRESULT OnHtmlViewDlgMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	//======================================================//
	//	Tagging Message		
	//======================================================//
	LRESULT OnTaggingMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	void CloseDialog(int nVal);
	LRESULT OnCreate(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//IPC Message
	LRESULT OnAppIPCMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	//
	void  TransferMessage(CString dat, TMFlagH::Enum Wparamh=TMFlagH::TMFH_A);
	//
	void  TransferMessage(byte* dat, int len, TMFlagH::Enum Wparamh=TMFlagH::TMFH_B);
	//
	void  TransferSendMessage(byte* dat, int len, TMFlagH::Enum Wparamh=TMFlagH::TMFH_C);
	//
	void OnTimer(UINT_PTR nIDEvent);
	//======================================================//
	//	
	//======================================================//
	BOOL OnEraseBkgnd(CDCHandle dc);
////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////// Interface ////////////////////////////////////////////////////
	//윈도우 객체 생성
	static BOOL initMainInstance(LPVOID lphWnd, LPCTSTR _infofile);
	//윈도우 객체 소멸
	static void DestroyMainInstance();
	//Web Page Call
	void CallWebPage(LPCTSTR urlpage);
	//Window Size, Pos 설정
	void DllWindowPos(int _left, int _top, int cx, int cy, int flage);
	//Card, P2PClient 
	BOOL NFCTagWrite(byte mode, LPCTSTR TagData, int redirect);
	//Reader, P2PServer
	BOOL NFCTagRead(byte mode);
	//Polling Stop
	BOOL PollingStop(int tm);
	//AQ Serial Num
	BOOL GetAQSerial(char* _serial, int& _seiallen);
	//Firmware Update
	BOOL FirmwareUpdate(char* _fileName, int _fileNamelen);
	//펌웨어 버전 정보 외부 노출
	//Firmware version
	BOOL  GetFirmwareVersion(char* version, int& versionlen);
	//
	void baseWebCall();
////////////////////////////////////////////////////////////////////////////////////
	static void SharedDebugWriteFile(CString DebugString);
////////////////////////////////////////////////////////////////////////////////////
private:
	//Tag Data Find Write function
	BOOL   CommandDataWriteSetting(UINT cmdnum, CString _TagString);
	// Nfc Tagging 시 처리 함수
	BOOL NfcTaggingMessage(WPARAM wParam, LPARAM lParam);
	//Html dlg Tag Write Message
	void HtmlTagWriteEventMsg(WPARAM wParam, LPARAM lParam);
	//Html dlg Tag Reset Message
	void HtmlTagResetMsg(WPARAM wParam, LPARAM lParam);
	//Html traffic card
	void HtmlTrafficCardMsg(WPARAM wParam, LPARAM lParam);
	//
	BOOL GetWebLicenseSend32Data();
	//
	BOOL GetWebLicenseSend16Data(byte* _data, int _len);
	NfcModeType::Enum ModeType;
	UINT WinDLLxPos;
	UINT WinDLLyPos;
	UINT WinDLLcxPos;
	UINT WinDLLcyPos;
	UINT nFlags;
	CString firmwareversion;
	CString WinCaption;
	//JavaScript Tag 전달 변수
	CString P2PTagString;
	//7816 Open 상태 체크
	BOOL b7816Open;
	BOOL OnCopyData(CWindow wnd, PCOPYDATASTRUCT pCopyDataStruct);
	//
	//Firmware Update
	UINT FirmwareUpdate(CString v);
///////////////////Traffic Card/////////////////////////////////////////////////////////////////////
	//교통카드 서비스 종류
	TrafficCard::Enum TrafficCmdKind;
	//부모에서 byte type data 전송하기 위한 함수(copydata Message 사용)
	BOOL SendTrafficCopyData(TrafficCard::Enum kind, byte* data, int len);
	//
	BOOL TrafficDataParser(byte* data, int len, CString& trafficdata);
	//
	BOOL HtmlTransferTrafficData(CString trafficdata);
	//
	CString TMoneyDataParser(byte* data, int len);
	//
	CString TMoneyBCDDataParser(byte* data, int len);
	//
	CString TMoneyBCDDateParser(byte* data, int len);
#ifdef TMONEY
	/////////티머니///////////////
	//T Money 객체
	CTMoneyApplet Tmoney;
	//
	void TMoneyDataRead();
	//
	void TMoneyBalance();
#endif //TMONEY
public:
	//외부에서 서비스 요청 인터페이스 함수
	BOOL TrafficCardService(TrafficCard::Enum traffickind);
};


//WTL Message Loop 변경 내용 부분
/////////////////////////////////////////////////////////////////////////////////
//// CMessageLoop - message loop implementation
////Win7 Web 페이지 Gesture Message 누락 정의 값
//#define WM_GESTURE  0x119
//class CMessageLoop
//{
//public:
//	ATL::CSimpleArray<CMessageFilter*> m_aMsgFilter;
//	ATL::CSimpleArray<CIdleHandler*> m_aIdleHandler;
//	MSG m_msg;
//
//	// Message filter operations
//	BOOL AddMessageFilter(CMessageFilter* pMessageFilter)
//	{
//		return m_aMsgFilter.Add(pMessageFilter);
//	}
//
//	BOOL RemoveMessageFilter(CMessageFilter* pMessageFilter)
//	{
//		return m_aMsgFilter.Remove(pMessageFilter);
//	}
//
//	// Idle handler operations
//	BOOL AddIdleHandler(CIdleHandler* pIdleHandler)
//	{
//		return m_aIdleHandler.Add(pIdleHandler);
//	}
//
//	BOOL RemoveIdleHandler(CIdleHandler* pIdleHandler)
//	{
//		return m_aIdleHandler.Remove(pIdleHandler);
//	}
//
//#ifndef _ATL_NO_OLD_NAMES
//	// for compatilibility with old names only
//	BOOL AddUpdateUI(CIdleHandler* pIdleHandler)
//	{
//		ATLTRACE2(atlTraceUI, 0, _T("CUpdateUIObject and AddUpdateUI are deprecated. Please change your code to use CIdleHandler and OnIdle\n"));
//		return AddIdleHandler(pIdleHandler);
//	}
//
//	BOOL RemoveUpdateUI(CIdleHandler* pIdleHandler)
//	{
//		ATLTRACE2(atlTraceUI, 0, _T("CUpdateUIObject and RemoveUpdateUI are deprecated. Please change your code to use CIdleHandler and OnIdle\n"));
//		return RemoveIdleHandler(pIdleHandler);
//	}
//#endif // !_ATL_NO_OLD_NAMES
//
//	// message loop
//	int Run()
//	{
//		BOOL bDoIdle = TRUE;
//		int nIdleCount = 0;
//		BOOL bRet;
//
//		for(;;)
//		{
//			while(bDoIdle && !::PeekMessage(&m_msg, NULL, 0, 0, PM_NOREMOVE))
//			{
//				if(!OnIdle(nIdleCount++))
//					bDoIdle = FALSE;
//			}
//
//			bRet = ::GetMessage(&m_msg, NULL, 0, 0);
//			if(m_msg.message==WM_GESTURE)
//			{
//				continue;
//			}
//			if(bRet == -1)
//			{
//				ATLTRACE2(atlTraceUI, 0, _T("::GetMessage returned -1 (error)\n"));
//				continue;   // error, don't process
//			}
//			else if(!bRet)
//			{
//				ATLTRACE2(atlTraceUI, 0, _T("CMessageLoop::Run - exiting\n"));
//				break;   // WM_QUIT, exit message loop
//			}
//
//			if(!PreTranslateMessage(&m_msg))
//			{
//				::TranslateMessage(&m_msg);
//				::DispatchMessage(&m_msg);
//			}
//
//			if(IsIdleMessage(&m_msg))
//			{
//				bDoIdle = TRUE;
//				nIdleCount = 0;
//			}
//		}
//
//		return (int)m_msg.wParam;
//	}
//
//	static BOOL IsIdleMessage(MSG* pMsg)
//	{
//		// These messages should NOT cause idle processing
//		switch(pMsg->message)
//		{
//		case WM_MOUSEMOVE:
//#ifndef _WIN32_WCE
//		case WM_NCMOUSEMOVE:
//#endif // !_WIN32_WCE
//		case WM_PAINT:
//		case 0x0118:	// WM_SYSTIMER (caret blink)
//			return FALSE;
//		}
//
//		return TRUE;
//	}
//
//	// Overrideables
//	// Override to change message filtering
//	virtual BOOL PreTranslateMessage(MSG* pMsg)
//	{
//		// loop backwards
//		for(int i = m_aMsgFilter.GetSize() - 1; i >= 0; i--)
//		{
//			CMessageFilter* pMessageFilter = m_aMsgFilter[i];
//			if(pMessageFilter != NULL && pMessageFilter->PreTranslateMessage(pMsg))
//				return TRUE;
//		}
//		return FALSE;   // not translated
//	}
//
//	// override to change idle processing
//	virtual BOOL OnIdle(int /*nIdleCount*/)
//	{
//		for(int i = 0; i < m_aIdleHandler.GetSize(); i++)
//		{
//			CIdleHandler* pIdleHandler = m_aIdleHandler[i];
//			if(pIdleHandler != NULL)
//				pIdleHandler->OnIdle();
//		}
//		return FALSE;   // don't continue
//	}
//};