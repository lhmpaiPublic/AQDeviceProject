
// AQDeviceDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"

// CAQDeviceDlg 대화 상자
class CAQDeviceDlg : public CDialog
{
// 생성입니다.
public:
	CAQDeviceDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AQDEVICE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

private:
//AQ Device 객체
	CAQdeviceCmd AQDevice;
	//
	AQErrorCode::Enum bAQStart;
	//애플릿 발급 객체 생성
	CAQApplet appletIssue;
	//T Money 객체
	CTMoneyApplet Tmoney;
public:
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
	//general 모드 콜백
	static DWORD WINAPI SharedEventFunc(LPVOID lpThreadParameter, byte mode, byte kind, byte* eventdata, int eventdatalen);

	//클래스 함수 호출
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
	DWORD  GeneralEventMessage(GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen);
	DWORD  SharedEventMessage(byte mode, byte kind, byte* eventdata, int eventdatalen);
// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
private:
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

	int strSettingLength;
	CString strMaxData;
	//
	void SetListBoxHorizonalScroll();
	//
	BOOL initAQNafcModeul(BOOL bResetDll=FALSE);
	//
	void  TransferMessage(CString dat);
	//
	void  TransferMessage(byte* dat, int len);
public:
	afx_msg void OnDestroy();
	CListBox m_DataPrint;
	// //tag string
	CEdit m_tagstring;
	//
	void AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag);
	afx_msg void OnBnClickedButFwupdate();
	//이벤트에 대한 처리 메시지 함수
	afx_msg LRESULT OnIpcAtomMessage(WPARAM wParam, LPARAM lParam);

	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg void OnBnClickedAppletdivide();
	afx_msg void OnBnClickedFirstcmd();
	//
	BOOL GetISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	//
	BOOL GetNfcApduCmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	//
	BOOL InitExternalAuth();
	//
	BOOL AppletIssue();
	afx_msg void OnBnClickedAppletdelete();
	afx_msg void OnBnClickedAppletselect();
	afx_msg void OnBnClickedAqserial();
	//
	BOOL GetAQAppletData();
	afx_msg void OnBnClickedAqserialput();
	//
	BOOL PutAQAppletData();
	//
	void TMoneyDataRead();
};
