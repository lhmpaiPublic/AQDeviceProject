// WinDlgDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"
#include "resource.h"
#include "HtmlViewDlg/HtmlViewDlg.h"
#include "HttpClient/HttpApi.h"
#include "xml/MSXmlParser.h"
#include "MainDlg.h"
//CDeviceCmd *AQDeviceClass = NULL; 
// 초기화
extern "C" __declspec(dllexport) BOOL __stdcall  initAQModule(LPVOID lphWnd, LPCTSTR _infofile) 
{ 
	return CMainDlg::initMainInstance(lphWnd, _infofile);
} 
// 파과함수
extern "C" __declspec(dllexport) void __stdcall  AQModuleDestroy(void) 
{ 
	CMainDlg::DestroyMainInstance();
}
// Web Page Call 함수
extern "C" __declspec(dllexport) void __stdcall  CallWebPage(LPCTSTR urlpage) 
{ 
	if(CMainDlg::pMainDlg)
	{
		CMainDlg::pMainDlg->CallWebPage(urlpage);
	}
}
// 내부 Main Window 핸들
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
//내부 윈도우 크기 설정 함수
extern "C" __declspec(dllexport) void __stdcall  DllWindowPos(int _left, int _top, int cx, int cy, int flage)
{ 
	if(CMainDlg::pMainDlg)
	{
		CMainDlg::pMainDlg->DllWindowPos(_left, _top, cx, cy, flage);
	}
}
// NFC Write 함수
extern "C" __declspec(dllexport) BOOL __stdcall  NFCTagWrite(byte mode, LPCTSTR TagData, int redirect) 
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->NFCTagWrite(mode, TagData, redirect);
	}
	return FALSE;
}
// NFC Read 함수
extern "C" __declspec(dllexport) BOOL __stdcall  NFCTagRead(byte mode)
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->NFCTagRead(mode);
	}
	return FALSE;
}
// NFC Polling Stop
extern "C" __declspec(dllexport) BOOL __stdcall  PollingStop(int tm)
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->PollingStop(tm);
	}
	return FALSE;
}
//AQ-Module 시리얼 번호
extern "C" __declspec(dllexport) BOOL __stdcall  GetAQSerial(char* _serial, int& _seiallen)
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->GetAQSerial(_serial, _seiallen);
	}
	return FALSE;
}
//Firmware Update 함수(내부처리 함)
extern "C" __declspec(dllexport) BOOL __stdcall  FirmwareUpdate(char* _fileName, int _fileNamelen)
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->FirmwareUpdate(_fileName, _fileNamelen);
	}
	return FALSE;
}
//AQ-Module 펌웨어 버전
extern "C" __declspec(dllexport) BOOL __stdcall  GetFirmwareVersion(char* version, int& versionlen)
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->GetFirmwareVersion(version, versionlen);
	}
	return FALSE;
}
//교통카드 서비스 함수
extern "C" __declspec(dllexport) BOOL __stdcall  TrafficCardService(TrafficCard::Enum traffickind)
{ 
	if(CMainDlg::pMainDlg)
	{
		return CMainDlg::pMainDlg->TrafficCardService(traffickind);
	}
	return FALSE;
}