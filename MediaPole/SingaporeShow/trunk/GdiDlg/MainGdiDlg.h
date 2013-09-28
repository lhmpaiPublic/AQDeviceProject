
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
	typedef CAtlMap<int,CRect>::CPair* TAGDATAPair;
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

	//
	CThread NfcThread;


	CSoundPlay sound;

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

	//클래스 함수 호출
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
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
