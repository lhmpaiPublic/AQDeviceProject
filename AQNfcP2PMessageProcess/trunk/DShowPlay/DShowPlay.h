// Serial.h

#ifndef __DSHOWPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __DSHOWPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__

interface IGraphBuilder;
interface IMediaEventEx;
interface IVideoWindow;
interface IMediaControl;
class CDShowPlay
{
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
	// 
	IGraphBuilder *pGraph;
	IMediaEventEx *pEventEx;
	IVideoWindow* pVidWin;
	IMediaControl* pMediaControl;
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
	CDShowPlay();
	~CDShowPlay();
	BOOL initDShow(CString MediaDirectory, HWND _hWnd=NULL);
	void ReleaseDShow();
	void MediaPlayLoop(UINT nIDEvent);
	void DebugEditCall(CString str);
	void RePaintVideo();
};

#endif//__DSHOWPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__
