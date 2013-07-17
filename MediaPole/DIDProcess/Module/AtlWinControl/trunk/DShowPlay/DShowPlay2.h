// Serial.h

#ifndef __DSHOWPLAY2_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __DSHOWPLAY2_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CDShowPlay2
{
	CComPtr<WMPLib::IWMPPlayer4> pWMP;
	//
	CSuperStatic mpw;
	HWND hWnd;
	BOOL bFirstMediaRun;
	//======================================================//
	//			메디아 플레이 객체
	//======================================================//
	vecFileStreamString mediafile;
	//
	int mediafilenum;
	//
	CThread MediaThread;
	UINT locationX;
	UINT locationY;
	UINT locationWidth;
	UINT locationHeight;

	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void ThreadLoopFunction();
	//
	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
public:
	CDShowPlay2();
	~CDShowPlay2();
	BOOL initDShow(CString MediaDirectory, HWND _hWnd=NULL);
	void ReleaseDShow();
	void MediaPlayLoop();
};

#endif//__DSHOWPLAY2_B7A15A9D01DC403996FC45F7F92F52D3_H__
