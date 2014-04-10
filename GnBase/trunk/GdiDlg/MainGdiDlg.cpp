#include "stdAfx.h"
#include "../DebugDlg/DebugDlg.h"
#include "MainGdiDlg.h"
#define MAX_COMMANDDATA 1026

#include "../HttpClient/HttpApi.h"
#include "../HttpClient/WinHttpApi.h"

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

#define GET_HINSTANCE(hWnd)    ((HINSTANCE)::GetWindowLong((hWnd), GWL_HINSTANCE)) 

#define MAINGDIDLGTHREAD_LOOPTIME 21

#define UPDATETHREAD_LOOPTIME 1000

WORD CMainGdiDlg::updateflage=CMainGdiDlg::updateflage_normal;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg()
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMainGdiDlg::~CMainGdiDlg()
{
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::ControlDestroy()
{
	if(NfcThread.IsRunning())
	{
		NfcThread.Release();
	}
	if(UpdateThread.IsRunning())
	{
		UpdateThread.Release();
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::ThreadProcess(LPVOID lpArg)
{
	CMainGdiDlg *MallDlg = (CMainGdiDlg *)lpArg;
	while (MallDlg->NfcThread.IsRunning()  && MallDlg->NfcThread.WaitForThread(MAINGDIDLGTHREAD_LOOPTIME)==FALSE)
	{
		MallDlg->ThreadLoopFunction();
	}
	MallDlg->NfcThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::ThreadLoopFunction()
{
	static int i = 0;
	CString str;
	str.Format(_T(">ThreadLoopFunction> %d"), i++);
	DebugEditCall(str);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::UpdateProcess(LPVOID lpArg)
{
	CMainGdiDlg *MallDlg = (CMainGdiDlg *)lpArg;
	while (MallDlg->UpdateThread.IsRunning()  && MallDlg->UpdateThread.WaitForThread(UPDATETHREAD_LOOPTIME)==FALSE)
	{
		MallDlg->UpdateLoopFunction();
	}
	MallDlg->UpdateThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::UpdateLoopFunction()
{
	static int i = 0;
	CString str;
	str.Format(_T(">UpdateLoopFunction> %d"), i++);
	DebugEditCall(str);
}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------
void CMainGdiDlg::initDlg(HWND _hWnd)
{
	CHttpApi httptest;
	httptest.initinternet();
	//CString httpread;
	//httptest.HttpConnectDownload(_T("http://192.168.10.177:8080/uploadFrom.jsp"), _T("uploadFrom.html"));
	httptest.HttpDownload(_T("http://192.168.10.177:8080/test/uploadFrom.jsp"), _T("uploadFrom.jsp.html"));


	/*
	TCHAR wszServerURL[100]        = _T("192.168.0.2");
	TCHAR wszServerURL[100]        = _T("abc.com");
	TCHAR wszLocalFilePath[100]    = _T("\\Program Files\\aaa\\abc");
	TCHAR wszRemoteFilePath[100]   = _T("/aaaa/abc.bmp");
	TCHAR wszLoginUserID[100]      = _T("");
	TCHAR wszLoginPassword[100]    = _T("");
	TCHAR nPort                    = 80;
	*/
	//httptest.HttpPutFile(_T("192.168.10.177"), _T("file_upload.jsp"),_T("asf-temp.png"), 8080, _T(""), _T("") );
	//GAFileStream::CreateWriteFile(_T("index.html"), (byte*)httpread.GetBuffer(0), httpread.GetLength(), FILE_BEGIN);

	//CHttpApi::HttpPutFile(_T("192.168.10.177"), _T("fileb.jsp?text2print=22222"), _T("asf-temp.png"), 8080, _T("Administrator"),_T("1234"));

	//CHttpApi::Post_Query(_T("192.168.10.177"), _T("3333333333"));

	//CHttpApi httpUpload;
	//httpUpload.UploadFile("C:\\vlogger_ipkn_0410.mp4","vlogger_ipkn_0410.mp4", "POSTtxt222222.html");

	//========================================
	// HWND 저장
	//========================================
	hWnd = _hWnd;
/*****************************************************************************************/
	//애니메이션 스래드
	NfcThread.Create(ThreadProcess, (LPVOID)this);

	//Update 스래드
	UpdateThread.Create(UpdateProcess, (LPVOID)this);

	CString str;
	str.AllocSysString();
	char ch;
	wchar_t
		char;

// 	WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
// 	PostMessage(_hWnd, WM_COMMAND, wparam, 0);
}
//--------------------------------------------------------------
//|
//| 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ButtonClickedMessage(UINT uNotifyCode, int nID)
{
	switch(nID)
	{
	case IDC_TEMP:
		{
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|강제로 다시 그리기
//|
//---------------------------------------------------------------
void CMainGdiDlg::MainGdiinvalidateRect(CRect* Rc, BOOL bErase)
{
	InvalidateRect(hWnd, Rc, bErase);
	//InvalidateRect를 강제로 바로 실행 하기 위해존제..
	UpdateWindow(hWnd);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CMainGdiDlg::DebugEditCall(CString str)
{
# if DEBUGVIEWER
	CDebugDlg::WriteDebug(str);
#endif //DEBUGVIEWER
}