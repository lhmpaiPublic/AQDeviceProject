// AQNfcWinDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"
#include "resource.h"
#include "HtmlViewDlg/HtmlViewDlg.h"
#include "MainDlg.h"
//CDeviceCmd *AQDeviceClass = NULL; 
// 
extern "C" __declspec(dllexport) BOOL __stdcall  initAQModule(LPVOID lphWnd, LPCTSTR _infofile) 
{ 
	return CMainDlg::initMainInstance(lphWnd, _infofile);
} 
extern "C" __declspec(dllexport) void __stdcall  AQModuleDestroy(void) 
{ 
	CMainDlg::DestroyMainInstance();
}
extern "C" __declspec(dllexport) void __stdcall  CallWebPage(LPCTSTR urlpage) 
{ 
	if(CMainDlg::pMainDlg)
	{
		CMainDlg::pMainDlg->CallWebPage(urlpage);
	}
}
extern "C" __declspec(dllexport) BOOL __stdcall  GetDllMainhWnd(LPVOID* lphWnd) 
{ 
	if(CMainDlg::pMainDlg)
	{
		*lphWnd = CMainDlg::pMainDlg->m_hWnd;
		return TRUE;
	}
	return FALSE;
}
extern "C" __declspec(dllexport) BOOL __stdcall  WindowCondition() 
{ 
	return FALSE;
}
extern "C" __declspec(dllexport) void __stdcall  DllWindowPos(int _left, int _top, int cx, int cy, int flage)
{ 
	if(CMainDlg::pMainDlg)
	{
		CMainDlg::pMainDlg->DllWindowPos(_left, _top, cx, cy, flage);
	}
}
extern "C" __declspec(dllexport) BOOL __stdcall  NFCTagWrite(byte mode, LPCTSTR TagData) 
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->NFCTagWrite(mode, TagData);
	}
	return FALSE;
}
extern "C" __declspec(dllexport) BOOL __stdcall  NFCTagRead(byte mode)
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->NFCTagRead(mode);
	}
	return FALSE;
}