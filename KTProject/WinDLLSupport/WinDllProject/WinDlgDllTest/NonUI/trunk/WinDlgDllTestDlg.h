
// WinDlgDllTestDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"

namespace TIMERID
{
	enum Enum{
		TIMER_NULL = 0x0000,
		TIMER_TESTLOOP = 0x0001,
		TIMER_POLLINGSTOP = 0x0002,
		TIMER_INITCOMPONENT = 0x0003
	};
}
namespace TESTTYPE
{
	enum Enum{
		TEST_NULL = 0x0000,
		TEST_CARDMODE = 0x0001,
		TEST_READERMODE = 0x0002,
		TEST_P2PCLIENTMODE = 0x0003,
		TEST_P2PSERVERMODE = 0x0004,
	};
}
// CWinDlgDllTestDlg 대화 상자
class CWinDlgDllTestDlg : public CDialog
{
	CAQWinModule AQWinMoudle;
	//
	int strSettingLength;
	CString strMaxData;
	//
	void SetListBoxHorizonalScroll();
// 생성입니다.
	HBITMAP m_hBitmap; // Dialog에 배경이미지 입히기 위한 변수.
	BITMAP m_bBit;  // bitmap이미지 정보담는 변수.
public:
	CWinDlgDllTestDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WINDLGDLLTEST_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

	TESTTYPE::Enum Testtype;

// 구현입니다.
protected:
	HICON m_hIcon;
	BOOL bPollingStopOk;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	//User 이벤트에 대한 처리 메시지 함수
	afx_msg LRESULT OnIpcAtomMessage(WPARAM wParam, LPARAM lParam);
	//nfc event
	afx_msg LRESULT OnNfcEventMessage(WPARAM wParam, LPARAM lParam);
	CListBox m_DataPrint;
protected:
	virtual void OnOK();
	void AddListboxString(CString str);
	static UINT logcount;
	BOOL bTestMode;
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedCardwrite();
	afx_msg void OnBnClickedAqserial();
	CEdit m_TagData;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedModetest();
	afx_msg void OnBnClickedSoftreset();
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg void OnBnClickedDatainquiry();
	afx_msg void OnBnClickedBalanceinquiry();
};
