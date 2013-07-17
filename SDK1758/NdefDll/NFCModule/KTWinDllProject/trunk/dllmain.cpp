// dllmain.cpp : DLL 응용 프로그램의 진입점을 정의합니다.
#include "stdafx.h"

#include "resource.h"
#include "HtmlViewDlg/HtmlViewDlg.h"
#include "MainDlg.h"
CAppModule _Module;
HMODULE _hModule;
BOOL APIENTRY DllMain( HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		{
			_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF|_CRTDBG_LEAK_CHECK_DF);
			//_CrtSetReportMode(_CRT_ERROR,_CRTDBG_MODE_DEBUG);
			//AfxEnableMemoryTracking(allocMemDF|checkAlwaysMemDF);
			//_CrtSetBreakAlloc(137);
			_hModule = hModule;
		}break;
	case DLL_THREAD_ATTACH: break;
	case DLL_THREAD_DETACH: break;
	case DLL_PROCESS_DETACH:
		{
		}
		break;
	}
	return TRUE;
}


 

