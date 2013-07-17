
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

//AQ Device 객체
	CAQdeviceCmd AQDevice;
	//
	AQErrorCode bAQStart;
	//Polling start type


	//=======================================================//
	//			콜백 함수 정의
	//======================================================//
	//리더모드 콜백
	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind readkind, byte* eventdata, int eventdatalen);
	//P2P 모드 콜백
	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen);
	//Card 모드 콜백
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind cardkind, byte* eventdata, int eventdatalen);

	//클래스 함수 호출
	DWORD  ReaderEventMessage(AQEventReaderKind readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind cardkind, byte* eventdata, int eventdatalen);
// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
	CComboBox m_PollingType;
	CComboBox m_PollingReaderKind;
	CListBox m_DataPrint;
	afx_msg void OnBnClickedButPollingstart();
	afx_msg void OnBnClickedButPollingstop();
	afx_msg void OnBnClickedButNdefdatawrite();
	afx_msg void OnBnClickedButSamcount();
	CComboBox m_SamApduList;
	CEdit m_SamNumber;
	CEdit m_ApudCommand;
	static CString byteToHexbyteValue(byte* data, int len) ;
	static int  ChangeHexCord(CString data, BYTE* hex, int maxlen);
	afx_msg void OnCbnSelchangeComboSamapdulist();
	afx_msg void OnBnClickedBut7816start();
	afx_msg void OnBnClickedBut7816stop();
	afx_msg void OnBnClickedBut7816apdu();
	afx_msg void OnBnClickedButAqsamauth();
	afx_msg void OnBnClickedButGetparameter();
	CComboBox m_getParametervalue;
};
