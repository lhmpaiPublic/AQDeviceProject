// Baseclass.cpp : main source file for Baseclass.exe
//

#include "stdafx.h"
#include "MainDlg.h"

CAppModule _Module;

int Run(LPTSTR /*lpstrCmdLine*/ = NULL, int nCmdShow = SW_SHOWDEFAULT)
{
	CMessageLoop theLoop;
	_Module.AddMessageLoop(&theLoop);

	CMainDlg dlgMain;

	if(dlgMain.Create(NULL) == NULL)
	{
		ATLTRACE(_T("Main dialog creation failed!\n"));
		return 0;
	}
	dlgMain.ShowWindow(nCmdShow);
	int nRet = theLoop.Run();

	_Module.RemoveMessageLoop();
	return nRet;
}

int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE /*hPrevInstance*/, LPTSTR lpstrCmdLine, int nCmdShow)
{
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("Start>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
	GAFileStream::CreateWriteFile(_T("DIDClose.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
	HWND tohwnd=FindWindow(NULL, "AQDID");
	if(tohwnd)
	{
		return FALSE;
	}
	int nRet;

	HRESULT hRes = ::CoInitialize(NULL);
	// If you are running on NT 4.0 or higher you can use the following call instead to 
	// make the EXE free threaded. This means that calls come in on a random RPC thread.
	//	HRESULT hRes = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
	ATLASSERT(SUCCEEDED(hRes));

	// this resolves ATL window thunking problem when Microsoft Layer for Unicode (MSLU) is used
	::DefWindowProc(NULL, 0, 0, 0L);

	AtlInitCommonControls(ICC_BAR_CLASSES);	// add flags to support other controls

	hRes = _Module.Init(NULL, hInstance);
	ATLASSERT(SUCCEEDED(hRes));

	nRet = Run(lpstrCmdLine, nCmdShow);

	_Module.Term();
	::CoUninitialize();

	dateTime = COleDateTime::GetCurrentTime();
	strtime=_T("");
	strtime.Format(_T("End>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
	GAFileStream::CreateWriteFile(_T("DIDClose.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);

	return nRet;
}
