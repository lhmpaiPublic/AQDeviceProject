
// AQNFCNdefTestDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


// CAQNFCNdefTestDlg 대화 상자
class CAQNFCNdefTestDlg : public CDialog
{
// 생성입니다.
public:
	CAQNFCNdefTestDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AQNFCNDEFTEST_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

	void AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag);
public:
	CComboBox m_NdefMessage;
	afx_msg void OnBnClickedTransfer();
	afx_msg LRESULT OnIpcAtomMessage(WPARAM wParam, LPARAM lParam);
};
