// dllmain.cpp : DLL 응용 프로그램의 진입점을 정의합니다.
#include "stdafx.h"
HMODULE hDLLModule=NULL;
BOOL APIENTRY DllMain( HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		{
			hDLLModule=hModule;
			//
			SYSTEMTIME oleTime;
			GetLocalTime(&oleTime);
			//자신의 이름과 경로
			//윈도우 이름을 자신의 실행파일 이름으로 한다
			memset(&CDeviceCmd::ExternModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
			GetModuleFileName(hModule, &CDeviceCmd::ExternModuleName[0], MAX_PATH);
			CString ExeTime = _T("");
			ExeTime.Format(_T("%d:%02d:%02d:%02d:%02d:%02d"), oleTime.wYear, oleTime.wMonth, oleTime.wDay, oleTime.wHour, oleTime.wMinute, oleTime.wSecond);
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("ExecuteTime"), ExeTime);
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("ModuleName"), CDeviceCmd::ExternModuleName);
			TCHAR ModulePath[MAX_PATH];
			GetModuleFileName(NULL, &ModulePath[0], MAX_PATH);
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("ExecutePath"), ModulePath);
		}break;
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
		{

		}break;
	case DLL_PROCESS_DETACH:
		{
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("ModuleName"), _T(""));
			CRegistHelp::RegWriteString(HKEY_LOCAL_MACHINE, _T("Software\\AQSolution\\AQSdk"), _T("ExecutePath"), _T(""));
			hDLLModule=NULL;
		}break;
	}
	return TRUE;
}

