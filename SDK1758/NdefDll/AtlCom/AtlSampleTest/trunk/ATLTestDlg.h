
// ATLTestDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"

namespace AQNfcStartMode
{
	enum Enum{
		ReaderMode_TypeA = 0x11,
		ReaderMode_TypeB = 0x12,
		ReaderMode_Felica212 = 0x13,
		ReaderMode_Felica424 = 0x14,
		ReaderMode_Iso15693 = 0x15,
		P2PMode_106Kpassive = 0x41,
		P2PMode_212Kpassive = 0x42,
		P2PMode_424Kpassive = 0x43,
		P2PMode_106Kactive = 0x44,
		P2PMode_212Kactive = 0x45,
		P2PMode_424Kactive = 0x46,
		CardMode_Hostcard = 0x81,
		CardMode_Swpcard = 0x82,
		CardMode_Wicard = 0x83
	};
}

// CATLTestDlg 대화 상자
class CATLTestDlg : public CDialog
{
	IAQModulePtr m_MyPtr;
	DWORD m_Cookie;
	AQNfcStartMode::Enum StartMode;
// 생성입니다.
public:
	CATLTestDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ATLTEST_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg LRESULT OnNfcRecvData(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	CListBox m_listView;
	CComboBox m_Modelist;
};
