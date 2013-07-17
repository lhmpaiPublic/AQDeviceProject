
// SpyProcessDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


// CSpyProcessDlg 대화 상자
class CSpyProcessDlg : public CDialog
{
// 생성입니다.
public:
	CSpyProcessDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SPYPROCESS_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.
	BOOL FindProcess();
	BOOL ActiveExe(LPCTSTR ex);

// 구현입니다.
protected:
	HICON m_hIcon;
	BOOL bProcExecute;
	BOOL bPostMessage;
	COleDateTime execallTime;
	DWORD dwExitCode;
	GThread::GThreadMember m_hThread;
	static unsigned int __stdcall ThreadProcess(void* lpArg);
	CString execute;
	CString exepath;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg LRESULT OnProcessCallMessage( WPARAM wParam, LPARAM lParam ); 
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedSpystart();
	afx_msg void OnBnClickedSpyend();
	CEdit m_ProecssName;
	CEdit m_ProcPath;
};
