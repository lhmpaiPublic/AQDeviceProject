// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

namespace NfcModeType
{
	enum Enum{
		NfcModeType_Card = 0x00,
		NfcModeType_P2PWrite = 0x01,
		NfcModeType_P2PServer = 0x02,
		NfcModeType_ReaderA = 0x03,
		NfcModeType_ReaderB = 0x04,
	};
}
class CMainDlg : public CDialogImpl<CMainDlg>, public CMessageFilter
{
	//Message Loop 스래드 MainDlg 생성
	static CThread MessageThread;
	static DWORD WINAPI MessageThreadProcess(LPVOID lphWnd);
	static BOOL bInitWtl;
	//생성 정보파일
	static CString infofile;
	//
	HWND parenthWnd;
	//AQ Device 객체
	CAQdeviceCmd AQDevice;
	//
	AQErrorCode::Enum bAQStart;
	//AQ NFC Module 초기화
	BOOL initAQNafcModeul(BOOL bResetDll=FALSE);
	//
	CString NFCSdkName;
	//
	CString LicenseDataFileName;
	//Tagging id
	UINT TaggingId;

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
	typedef CAtlMap<int,CRect>::CPair* TAGDATAPair;
	TAGDATA Tagdata;
	//NFC Data(Tag String)
	void NfcTagStringData(vecFileStreamString CmdLoadData);

	//스트링 저장 CAtlMap
	CString strTabActive;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> > HtmlDlgMap;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> >::CPair* HtmlDlgMapPair;
	HtmlDlgMap HtmlDlg;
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
		MESSAGE_HANDLER(WM_TAGGINGMESSAGE, OnTaggingMessage)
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

	//클래스 함수 호출
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
public:
	void init(LPVOID lphWnd);
	//윈도우 객체 생성
	static BOOL initMainInstance(LPVOID lphWnd, LPCTSTR _infofile);
	//윈도우 객체 소멸
	static void DestroyMainInstance();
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
	void CallWebPage(LPCTSTR urlpage);
	//
	void DllWindowPos(int _left, int _top, int cx, int cy, int flage);
	//
	BOOL NFCTagWrite(byte mode, LPCTSTR TagData);
	//
	BOOL NFCTagRead(byte mode);

	//Tag Data Find Write function
	BOOL   CommandDataWriteSetting(UINT cmdnum, CString _TagString);

	// Nfc Tagging 시 처리 함수
	BOOL NfcTaggingMessage(WPARAM wParam, LPARAM lParam);

	//Html dlg Tag Write Message
	void HtmlTagWriteEventMsg(WPARAM wParam, LPARAM lParam);
	//Html dlg Tag Reset Message
	void HtmlTagResetMsg(WPARAM wParam, LPARAM lParam);
};