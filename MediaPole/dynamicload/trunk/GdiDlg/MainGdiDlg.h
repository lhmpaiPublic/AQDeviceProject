
#ifndef __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CWTLIExplorer;
class CAdvertsDlg;
class CCompleteDlg; 
class CServeTabDlg;
class CServeManuDlg;
class CServePopDlg;
class CMainGdiDlg : public IMainGdiDlg
{
	CSuperButton videochange;
	//Command data 저장소
	CAtlmapNfcData commanddata;
	//
	CAQdeviceCmd aqde;
	vecFileStreamString mediafile;

	// CAtlMap
	typedef CAtlMap<int,CSuperButton> NfcCommand;
	typedef CAtlMap<int,CSuperButton>::CPair* NfcCommandPair;
	NfcCommand TabPopDlg;

	//
	CThread NfcThread;
public:
	//생성자
	CMainGdiDlg();
	//소멸자
	~CMainGdiDlg();
	//=================스래드 함수===========================//

	//=======================================================//
	//			변수 선언
	//======================================================//
	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind readkind, byte* eventdata, int eventdatalen);
	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen);
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind cardkind, byte* eventdata, int eventdatalen);

	DWORD  ReaderEventMessage(AQEventReaderKind readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind cardkind, byte* eventdata, int eventdatalen);
private:
	HWND hWnd;
	ULONG_PTR m_gdiplusToken;

	//======================================================//
	//			버튼 객체
	//======================================================//
	CComPtr<WMPLib::IWMPPlayer4> pWMP;
	CComPtr<WMPLib::IWMPControls> pCtrl;
	CComPtr<WMPLib::IWMPSettings> pSetting;
	//
	CSuperStatic mpw;

	//CWTLIExplorer* pBrowser;
	//쿠폰 dlg
	//CBrochureDlg* BrochureDlg;
	//contents dlg
	//CContentsMallDlg* contensmall;

	//AQ 베너 dlg
	CAdvertsDlg* AQadvertsDlg;

	CServeTabDlg* ServeTabdlg;

	CServeManuDlg* ServeManudlg;
	//
	CServePopDlg* ServePopdlg;
	//경로 저장
	CString FilePath;
	int mediafilenum;

	//완료 창
	CCompleteDlg* comdlg;
	//aq 디바이스
	void* AqDevice;
	//|=============================================
	//|카드 메시지 상태 변수
	//|==================================================
	BOOL bBrochureClick;
	BOOL bContentsMallClick;
	//NFC Data Write Type 세팅 값
	AQNFCWriteType writetype;
	//
	BOOL CommandDataWriteSetting(UINT cmdnum);
	//
	UINT cmdsettingnum;
	//디버그 출력
	void DebugEditCall(CString str);
public:
	//======================================================//
	//			일반 함수
	//======================================================//
	//그림을 다시 그리기 위해서 호출
	virtual void MainGdiinvalidateRect(CRect* Rc, BOOL bErase);

	CString   ChangeExt(CString sPathName, CString sNewExt, char find=_T('\\'));

	//NFC 전송 데이터 NDEF 파싱 저장
	void LoadCommandData(vecFileStreamString CmdLoadData);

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
	CListBox List;
	//폰트 설정
	LOGFONT fontinfo;
	//폰트 칼라
	COLORREF fontcolor;

	//======================================================//
	//			인터페이스 선언 재 정의 함수
	//======================================================//
	//클래스에 있는 객체 메모리 해제
	virtual void ControlDestroy();
	//Dlg 클래스 초기화
	virtual void initDlg(HWND _hWnd);
	//Dlg 그리기 함수
	virtual void DrawPaint();
	//버튼 클릭 메시지(버튼 클릭 전체)
	virtual BOOL ButtonClickedMessage(UINT uNotifyCode, int nID);

	//
	virtual BOOL MediaPlayTimer(UINT_PTR nIDEvent);
	
	//UI 조정 이벤트 받기 위한 함수
	virtual BOOL NfcAqDeviceMessage(WPARAM wParam);
	//UI CouponClick Msg
	virtual BOOL CouponClickMessage(WPARAM wParam);
	//
	virtual BOOL ServeTabDlgClickMessage(WPARAM wParam);
	//
	virtual BOOL ServeManuDlgClickMessage(WPARAM wParam);
	//=======================================================//
};
#endif// __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
