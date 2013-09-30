
// TrafficDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


namespace TMFlagH
{
	enum Enum{
		TMFH_0 = 0x0000,
		TMFH_1 = 0x0001,
		TMFH_2 = 0x0002,
		TMFH_3 = 0x0003,
		TMFH_4 = 0x0004,
		TMFH_5 = 0x0005,
		TMFH_6 = 0x0006,
		TMFH_7 = 0x0007,
		TMFH_8 = 0x0008,
		TMFH_9 = 0x0009
	};
}
namespace TMFlagL
{
	enum Enum{
		TMFL_0 = 0x0000,
		TMFL_1 = 0x0001,
		TMFL_2 = 0x0002,
		TMFL_3 = 0x0003,
		TMFL_4 = 0x0004,
		TMFL_5 = 0x0005,
		TMFL_6 = 0x0006,
		TMFL_7 = 0x0007,
		TMFL_8 = 0x0008,
		TMFL_9 = 0x0009
	};
}
namespace TIMERID
{
	enum Enum{
		TIMER_NULL = 0x0000,
		TIMER_TESTLOOP = 0x0001,
	};
}
namespace TrafficKind
{
	enum Enum{
		None = 0x00,
		Balance = 0x01,
		TrafficData = 0x02
	};
}
// CTrafficDlg 대화 상자
class CTrafficDlg : public CDialog
{
// 생성입니다.
public:
	CTrafficDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_Traffic_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

private:
//AQ Device 객체
	CAQDeviceCmd AQNfcModule;
	//
	AQErrorCode::Enum bAQStart;
	//
	TrafficKind::Enum DataSelect;

	//CAQNFCParser AQNDEFParser;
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
	//general 모드 콜백
	static DWORD WINAPI GeneralEventFunc(LPVOID lpThreadParameter, GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen);

	//클래스 함수 호출
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  GeneralEventMessage(GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen);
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
	BOOL T_MoneyTrafficCardMode();
	//
	BOOL ReaderModeBtypeMode();
	//
	BOOL ReaderModeFelicaMode();
	//
	BOOL ReaderModeISO15693Mode();
	//
	AQNfcStartMode::Enum NfcMode;

	int strSettingLength;
	CString strMaxData;
	//
	void SetListBoxHorizonalScroll();
	//
	CString byteToHexbyteValue(byte* data, int len);
	//
	BOOL initAQNafcModeul(BOOL bResetDll=FALSE);
	//
	void  TransferMessage(CString dat, TMFlagL::Enum Wparaml=TMFlagL::TMFL_0, TMFlagH::Enum Wparamh=TMFlagH::TMFH_0);
	//
	void  TransferMessage(void* dat, int len, TMFlagL::Enum Wparaml=TMFlagL::TMFL_0, TMFlagH::Enum Wparamh=TMFlagH::TMFH_0);
public:
	afx_msg void OnDestroy();
	CListBox m_DataPrint;
	//
	void AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag);
	//이벤트에 대한 처리 메시지 함수
	afx_msg LRESULT OnIpcAtomMessage(WPARAM wParam, LPARAM lParam);
	//
	BOOL GetISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);

	//
	BOOL b7816Open;

	BOOL GetNfcApduCmdResp(byte* cmddata, int len, byte* respdata, int& resplen, AQErrorCode::Enum ECodeCheck=AQErrorCode::Any_Ok);
	//
	void TMoneyDataRead();
	//T Money 객체
	CTMoneyApplet Tmoney;
	//
	void TMoneyBalance();
	//
	BOOL TrafficDataParser(byte* data, int len, CString& trafficdata);
	//
	CString TMoneyDataParser(byte* data, int len);
	//
	CString TMoneyBCDDataParser(byte* data, int len);
	//
	CString TMoneyBCDDateParser(byte* data, int len);
	afx_msg void OnBnClickedBalance();
	afx_msg void OnBnClickedTrafficdata();
};
