
#include "stdafx.h"
#include "DShowPlay.h"
#include <DShow.h>
#include "../OutputDebug/OutputDebug.h"
#define MEDIADLGTHREAD_LOOPTIME 1000
#pragma comment(lib, "strmiids.lib")
#pragma comment(lib, "quartz.lib")

CDShowPlay::CDShowPlay():
bFirstMediaRun(FALSE),
mediafilenum(0),
pGraph(NULL),
pEventEx(NULL)
{
}
CDShowPlay::~CDShowPlay()
{
	ReleaseDShow();
}
//Dlg 생성 초기화(이미지파일 직접로딩)
BOOL CDShowPlay::initDShow(CString MediaDirectory, HWND _hWnd)
{
	hWnd = _hWnd;
	CString mediafileinfo =MediaDirectory + _T(".txt");
	vecFileStreamString MediaInfo;
	if(GAFileStream::CreateLineReadFile(mediafileinfo, MediaInfo)==FALSE) return FALSE;

	vector<CString> posToken;
	CTypeChangHelp::Tokenize(MediaInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);
	CTypeChangHelp::stringtoUINT(posToken[2], locationWidth);
	CTypeChangHelp::stringtoUINT(posToken[3], locationHeight);


	/******************************동영상 플레이**********************************************************/
	GAFileStream::DirectoryFileFind(MediaDirectory, mediafile);

	if(mediafile.size())
	{
		CString avfile = mediafile[mediafilenum];
		CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**)&pGraph);
		if(pGraph !=NULL)
		{
			CComPtr<IVideoWindow> pVidWin;
			LPWSTR szUniStr;
			// 유니코드로 변환 전 return 되는 길이얻기
			int nLen = MultiByteToWideChar(CP_ACP, 0, avfile, -1, NULL, NULL);
			nLen = nLen * sizeof(WCHAR);
			szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
			memset(szUniStr,0,nLen+2);
			// 이제 변환을 수행한다.
			MultiByteToWideChar(CP_ACP, 0, avfile, -1, szUniStr, nLen);	
			pGraph->RenderFile(szUniStr, NULL);
			delete szUniStr;

			pGraph->QueryInterface(IID_IVideoWindow, (void**)&pVidWin);
			pVidWin->put_Owner((OAHWND)hWnd);
			pVidWin->put_WindowStyle(WS_CHILDWINDOW|WS_CLIPSIBLINGS);
			//pVidWin->put_WindowStyle(WS_POPUP|WS_CLIPSIBLINGS);
			pVidWin->SetWindowPosition(locationX,locationY,locationWidth, locationHeight);
		}
		/*****************************************************************************************/
		//애니메이션 스래드
		MediaThread.Create(ThreadProcess, (LPVOID)this);
	}
	else
	{
		MessageBox(NULL, _T("Media File empty error"),_T("ok"),MB_OK);
		return FALSE;
	}
	return TRUE;
}

void CDShowPlay::ReleaseDShow()
{
	if(MediaThread.IsRunning())
	{
		MediaThread.Release();
	}
	if(pEventEx)
	{
		pEventEx->Release(); pEventEx=NULL;
	}
	if(pGraph!=FALSE)
	{
		CComPtr<IMediaControl> pMediaControl;
		pGraph->QueryInterface(IID_IMediaControl, (void**)&pMediaControl);
		pMediaControl->Stop();

		CComPtr<IEnumFilters> pEnum;
		HRESULT hr = pGraph->EnumFilters(&pEnum);
		if(SUCCEEDED(hr))
		{
			CComPtr<IBaseFilter>pFilter;
			while (S_OK == pEnum->Next(1, &pFilter, NULL))
			{
				pGraph->RemoveFilter(pFilter);
				pEnum->Reset();
				pFilter.Release();
			}
		}
		pGraph->Release();
	}
}
void CDShowPlay::MediaPlayLoop(UINT nIDEvent)
{
	// IMediaEvent의 GetEvent 함수를 호출할 때 파라메터로 사용할 변수들

	switch(nIDEvent) 
	{ 
	case 0:
		{
			CComPtr<IMediaControl> pMediaControl;
			pGraph->QueryInterface(IID_IMediaControl, (void**)&pMediaControl);
			pMediaControl->Run();
			pGraph->QueryInterface(IID_IMediaEventEx, (void**)&pEventEx);
			bFirstMediaRun=TRUE;
		}
		break;
	case EC_COMPLETE:
		{
			DebugEditCall(_T("move comp"));
			CComPtr<IGraphBuilder> pGraphbackup=pGraph;
			DebugEditCall(_T("before move delete"));
			CComPtr<IVideoWindow> pVidWin;
			CComPtr<IMediaControl> pMediaControl;
			pGraphbackup->QueryInterface(IID_IMediaControl, (void**)&pMediaControl);
			pGraph->QueryInterface(IID_IVideoWindow, (void**)&pVidWin);
			pVidWin->put_Owner(NULL);
			pMediaControl->Stop();
			DebugEditCall(_T("move stop"));
			
			pGraph=NULL;
			//다음 영상 플레이
			++mediafilenum%=mediafile.size();
			CString avfile = mediafile[mediafilenum];
			DebugEditCall(_T("new move"));
			CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**)&pGraph);
			if(pGraph !=NULL)
			{
				CComPtr<IVideoWindow> pVidWin;
				LPWSTR szUniStr;
				// 유니코드로 변환 전 return 되는 길이얻기
				int nLen = MultiByteToWideChar(CP_ACP, 0, avfile, -1, NULL, NULL);
				nLen = nLen * sizeof(WCHAR);
				szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
				memset(szUniStr,0,nLen+2);
				// 이제 변환을 수행한다.
				MultiByteToWideChar(CP_ACP, 0, avfile, -1, szUniStr, nLen);	
				pGraph->RenderFile(szUniStr, NULL);
				delete szUniStr;

				pGraph->QueryInterface(IID_IVideoWindow, (void**)&pVidWin);
				pVidWin->put_Owner((OAHWND)hWnd);
				pVidWin->put_WindowStyle(WS_CHILDWINDOW|WS_CLIPSIBLINGS);
				//pVidWin->put_WindowStyle(WS_POPUP|WS_CLIPSIBLINGS);
				pVidWin->SetWindowPosition(locationX,locationY,locationWidth, locationHeight);

				CComPtr<IMediaControl> pMediaControl;
				pGraph->QueryInterface(IID_IMediaControl, (void**)&pMediaControl);
				pMediaControl->Run();
				pGraph->QueryInterface(IID_IMediaEventEx, (void**)&pEventEx);
				DebugEditCall(_T("new play move"));

			}
			CComPtr<IEnumFilters> pEnum;
			HRESULT hr = pGraphbackup->EnumFilters(&pEnum);
			if(SUCCEEDED(hr))
			{
				CComPtr<IBaseFilter>pFilter;
				while (S_OK == pEnum->Next(1, &pFilter, NULL))
				{
					pGraphbackup->RemoveFilter(pFilter);
					pEnum->Reset();
					pFilter.Release();
				}
			}
			DebugEditCall(_T("before move delete"));
		}
		break;
	default:
		{
			//PostMessage(hWnd, WM_USERTIMER, EC_COMPLETE, 0);
		}break;
	} 
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDShowPlay::ThreadProcess(LPVOID lpArg)
{
	CDShowPlay *Media = (CDShowPlay *)lpArg;
	while (Media->MediaThread.IsRunning()  && Media->MediaThread.WaitForThread(MEDIADLGTHREAD_LOOPTIME)==FALSE)
	{
		Media->ThreadLoopFunction();
	}
	Media->MediaThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDShowPlay::ThreadLoopFunction()
{
	// IMediaEvent의 GetEvent 함수를 호출할 때 파라메터로 사용할 변수들
	long evCode;
	long param1, param2;
	if (pEventEx)
	{
		BOOL b = FALSE;
		HRESULT hr = pEventEx->GetEvent(&evCode, &param1, &param2, 0);
		switch(evCode) 
		{ 
		case EC_COMPLETE:
			{
				PostMessage(hWnd, WM_USERTIMER, EC_COMPLETE, 0);
				b = TRUE;
			}
			break;
		case EC_USERABORT:
		case EC_ERRORABORT:
			{
				//PostMessage(hWnd, WM_USERTIMER, evCode, 0);
				DebugEditCall(_T("DShow USERABORT"));
			}
			break;
		} 
		pEventEx->FreeEventParams(evCode, param1, param2);
		if(b)
		{
			pEventEx->Release(); pEventEx=NULL;
		}
	}
	if(bFirstMediaRun==FALSE)
	{
		PostMessage(hWnd, WM_USERTIMER, 0, 0);
		bFirstMediaRun=TRUE;
	}
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CDShowPlay::DebugEditCall(CString str)
{
#if DEBUGVIEWER
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(), len);
	PostMessage(hWnd, WM_COMMANDDEBUGSTRING,0,(LPARAM)data);
#endif//DEBUGVIEWER
}