
// WinDlgDllTestDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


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
	afx_msg LRESULT OnIpcAtomMessage(WPARAM wParam, LPARAM lParam);
	//nfc event
	afx_msg LRESULT OnNfcEventMessage(WPARAM wParam, LPARAM lParam);
	CListBox m_DataPrint;
protected:
	virtual void OnOK();
	void AddListboxString(CString str);
	static UINT logcount;
public:
	afx_msg void OnBnClickedWindowhide();
	afx_msg void OnBnClickedWindowshow();
	afx_msg void OnBnClickedWebcall();
	CEdit m_url;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedCardwrite();
	afx_msg void OnBnClickedAqserial();
	CEdit m_TagData;
	afx_msg void OnBnClickedPollingstop();
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
};
