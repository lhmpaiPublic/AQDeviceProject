
#ifndef __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CWTLIExplorer;
class CHtmlViewDlg;
class CServeManuDlg;
class CServeManuTabDlg;
class CDlgObject;
class CServePopDlg;
class CMediaDlg;
class CSpyProcess;
class CDebugDlg;
class CMainGdiDlg : public IMainGdiDlg
{
	//Ftp
	CFtpFileDownload ftpdw;
	//
	CAQdeviceCmd AQDevice;
	//
	AQErrorCode::Enum bAQStart;
	//Polling Mode

	BOOL bTrensfer;
	//Tag Data
	// CAtlMap UIRoot Event Data 정의 파일
	typedef CAtlMap<int,CString> TAGDATA;
	typedef CAtlMap<int,CString>::CPair* TAGDATAPair;
	TAGDATA Tagdata;

	//스트링 저장 CAtlMap
	CString strTabActive;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> > HtmlDlgMap;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> >::CPair* HtmlDlgMapPair;
	HtmlDlgMap HtmlDlg;

	//스트링 저장 CAtlMap
	typedef CAtlMap<CString,CServeManuDlg*,CStringElementTraits<CString> > ManuDlgMap;
	typedef CAtlMap<CString,CServeManuDlg*,CStringElementTraits<CString> >::CPair* ManuDlgMapPair;
	ManuDlgMap ManuDlg;

	//스트링 저장 CAtlMap
	typedef CAtlMap<CString,CServeManuTabDlg*,CStringElementTraits<CString> > ManuTabDlgMap;
	typedef CAtlMap<CString,CServeManuTabDlg*,CStringElementTraits<CString> >::CPair* ManuTabDlgMapPair;
	ManuTabDlgMap ManuTabDlg;

	//스트링 저장 CAtlMap
	typedef CAtlMap<CString,CDlgObject*,CStringElementTraits<CString> > DlgObjectMap;
	typedef CAtlMap<CString,CDlgObject*,CStringElementTraits<CString> >::CPair* DlgObjectMapPair;
	DlgObjectMap DlgObject;

	//ManuTab Show
	CString ManuTabDlgShow;

	// CAtlMap UIRoot Event Data 정의 파일
	typedef CAtlMap<int,CString> UIEvent;
	typedef CAtlMap<int,CString>::CPair* UIEventPair;
	UIEvent UIevent;

	// CAtlMap UIRoot Event Data 정의 파일
	typedef CAtlMap<int,CString> TaggingEvent;
	typedef CAtlMap<int,CString>::CPair* TaggingEventPair;
	TaggingEvent Taggingevent;

	// Tag Uri String 예외처리
	typedef CAtlMap<CString,CString,CStringElementTraits<CString> > CLSIDTagMap;
	typedef CAtlMap<CString,CString,CStringElementTraits<CString> >::CPair* CLSIDTagMapPair;
	CLSIDTagMap ClsidTag;

	//
	CThread NfcThread;


	CSoundPlay sound;
	//JavaScript Tag 전달 변수
	CString P2PTagString;

	//Transfer 상태
	BOOL bCardTransfer;
	//
	UINT CompletSet;

#ifdef EXCUTESPY
	//
	CSpyProcess* spyProc;
#endif //EXCUTESPY
#ifdef CONTENTLOCALSERVER
	//
	CSocketServer* Sserver;
#endif //CONTENTLOCALSERVER

#ifdef DEBBUGWRITE
	//
	CDebugDlg* debug;
#endif //DEBBUGWRITE
	
public:
	//생성자
	CMainGdiDlg();
	//소멸자
	~CMainGdiDlg();
	//=================스래드 함수===========================//

	//=======================================================//
	//			변수 선언
	//======================================================//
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
private:
	//멀티 테그 id 저장소
	vector<UINT> MultiTagId;
	HWND hWnd;
	ULONG_PTR m_gdiplusToken;

	//NFC Flag
	CString nfcFlag;
	//
	CServePopDlg* ServePopdlg;
	//경로 저장
	//Tagging id
	UINT TaggingId;
	//|=============================================
	//|카드 메시지 상태 변수
	//|==================================================
	//NFC Data Write Type 세팅 값
	AQNFCWriteType::Enum writetype;
	//
	BOOL CommandDataWriteSetting(UINT cmdnum);
	//
	BOOL   ReplaceIpCommandDataWriteSetting(UINT cmdnum);
	//
	BOOL   MultiTagCommandDataWriteSetting(UINT cmdnum, CString _Selectnum);
	//
	BOOL   CommandDataWriteSetting(UINT cmdnum, CString _TagString);
	//Html dlg Tag Write Message
	void HtmlTagWriteEventMsg(WPARAM wParam, LPARAM lParam);
	//Html dlg Tag Reset Message
	void HtmlTagResetMsg(WPARAM wParam, LPARAM lParam);
	//ServeDlg Menu 메시 처리
	void ServeMenuDlgMsg(WPARAM wParam, LPARAM lParam);
	//MediaDlg  메시 처리
	void MediaDlgMsg(WPARAM wParam, LPARAM lParam);
	//Multi Tag Select
	void MultiTagDlgMsg(WPARAM wParam, LPARAM lParam);
	//exe Active 메시지 처리
	void ActiveEXEMsg(WPARAM wParam, LPARAM lParam);
	//
	void CopyDataMessage(WPARAM wParam, LPARAM lParam);
	//
	void AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag);
	//
	//
	BOOL initAQNafcModeul( LPCTSTR dlllib, BOOL bResetDll=FALSE);
	//P2P Complet Message
	void P2PCompletEventMsg(WPARAM wParam, LPARAM lParam);
public:
	//======================================================//
	//			일반 함수
	//======================================================//
	//그림을 다시 그리기 위해서 호출
	virtual void MainGdiinvalidateRect(CRect* Rc, BOOL bErase);

	//NFC 전송 데이터 NDEF 파싱 저장
	void LoadCommandData(vecFileStreamString CmdLoadData);
	//컨트롤 이벤트 메시지 처리를 위한 데이터 저장
	void EventMsgData(vecFileStreamString eventLoadData);
	//Tagging 이벤트 처리
	void TaggingEventMsgData(vecFileStreamString TaggingeventLoadData);
	//NFC 전송 데이터 NDEF CLSID 예외 데이터 저장
	void LoadCLSIDTagData(vecFileStreamString clsidLoadData);
	//=======================================================//
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void ThreadLoopFunction();
	//
	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
	//======================================================//
	//			변수
	//======================================================//
	static  CString UIRootBackgrand;

	//======================================================//
	//			인터페이스 선언 재 정의 함수
	//======================================================//
	//클래스에 있는 객체 메모리 해제
	virtual void ControlDestroy();
	//Dlg 클래스 초기화
	virtual void initDlg(HWND _hWnd);
	//버튼 클릭 메시지(버튼 클릭 전체)
	virtual BOOL ButtonClickedMessage(UINT uNotifyCode, int nID);

	//UI 조정 이벤트 받기 위한 함수
	virtual BOOL NfcAqDeviceMessage(WPARAM wParam, LPARAM lParam);
	//=======================================================//
	virtual BOOL ServeDlgMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

	//NFC 함수
	//
	BOOL CardModeTagWrite(CString strMsg);
	//
	BOOL P2PClientModeTagWrite(CString strMsg);
	//
	BOOL P2PServerMode();
	//
	BOOL P2PServerDelayMode(int tm);
	//
	BOOL ReaderModeAtypeMode();
	//
	BOOL ReaderModeBtypeMode();
	//
	BOOL ReaderModeFelicaMode();
	//
	BOOL ReaderModeISO15693Mode();
};
#endif// __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__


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