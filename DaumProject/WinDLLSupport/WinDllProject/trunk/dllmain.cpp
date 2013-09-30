// dllmain.cpp : DLL 응용 프로그램의 진입점을 정의합니다.
#include "stdafx.h"

#include "resource.h"
#include "HtmlViewDlg/HtmlViewDlg.h"
#include "HttpClient/HttpApi.h"
#include "xml/MSXmlParser.h"
#include "MainDlg.h"
CAppModule _Module;
HMODULE _hModule;
BOOL APIENTRY DllMain( HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		{
			_hModule = hModule;
			//
			SYSTEMTIME oleTime;
			GetLocalTime(&oleTime);
			CString ExeTime = _T("");
			ExeTime.Format(_T("%d:%02d:%02d:%02d:%02d:%02d"), oleTime.wYear, oleTime.wMonth, oleTime.wDay, oleTime.wHour, oleTime.wMinute, oleTime.wSecond);
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQ Component"), _T("ExecuteTime"), ExeTime);
			//자신의 이름과 경로
			//윈도우 이름을 자신의 실행파일 이름으로 한다
			memset(&ExternModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
			GetModuleFileName(hModule, &ExternModuleName[0], MAX_PATH);
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQ Component"), _T("ModuleName"), ExternModuleName);
			TCHAR ExeModulePath[MAX_PATH];
			GetModuleFileName(NULL, &ExeModulePath[0], MAX_PATH);
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQ Component"), _T("ExecutePath"), ExeModulePath);
		}break;
	case DLL_THREAD_ATTACH: break;
	case DLL_THREAD_DETACH: break;
	case DLL_PROCESS_DETACH:
		{
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQ Component"), _T("ModuleName"), _T(""));
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQ Component"), _T("ExecutePath"), _T(""));
		}
		break;
	}
	return TRUE;
}


 

