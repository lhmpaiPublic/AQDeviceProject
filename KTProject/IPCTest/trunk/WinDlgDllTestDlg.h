
// WinDlgDllTestDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


// CWinDlgDllTestDlg 대화 상자
class CWinDlgDllTestDlg : public CDialog
{
	//
	int strSettingLength;
	CString strMaxData;
	//
	void SetListBoxHorizonalScroll();
public:
	CWinDlgDllTestDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WINDLGDLLTEST_DIALOG };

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
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	//User 이벤트에 대한 처리 메시지 함수
	afx_msg LRESULT OnAppIPCMessage(WPARAM wParam, LPARAM lParam);
	CListBox m_DataPrint;
protected:
	virtual void OnOK();
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedIpcsend();
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
};
