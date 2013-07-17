
#include "stdafx.h"
#include "DShowPlay.h"
#include <DShow.h>
#include "../OutputDebug/OutputDebug.h"
#define MEDIADLGTHREAD_LOOPTIME 1000

CDShowPlay::CDShowPlay():
bFirstMediaRun(FALSE),
mediafilenum(0),
pGraph(NULL),
pEventEx(NULL)
,pVidWin(NULL)
,pMediaControl(NULL)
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
		/*****************************************************************************************/
		//애니메이션 스래드
		MediaThread.Create(ThreadProcess, (LPVOID)this);
	}
	else
	{
		//MessageBox(NULL, _T("Media File empty error"),_T("ok"),MB_OK);
		GAFileStream::ErrorWriteFile(_T("MediaFileEmpty"));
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
	if(pVidWin)
	{
		pVidWin->Release(); pVidWin=NULL;
	}
	if(pMediaControl)
	{
		pMediaControl->Stop();pMediaControl->Release();pMediaControl=NULL;
	}
	if(pGraph!=NULL)
	{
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
		pGraph=NULL;
	}
}
void CDShowPlay::MediaPlayLoop(UINT nIDEvent)
{
	// IMediaEvent의 GetEvent 함수를 호출할 때 파라메터로 사용할 변수들

	try{
		switch(nIDEvent) 
		{ 
		case 0:
			{
				CString avfile = mediafile[mediafilenum];
				CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**)&pGraph);
				if(pGraph !=NULL)
				{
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

					pGraph->QueryInterface(IID_IMediaControl, (void**)&pMediaControl);
					pMediaControl->Run();
					pGraph->QueryInterface(IID_IMediaEventEx, (void**)&pEventEx);
				}
				bFirstMediaRun=TRUE;
			}
			break;
		case EC_COMPLETE:
			{
				DebugEditCall(_T("move comp"));
				CComPtr<IGraphBuilder> pGraphbackup=pGraph;
				DebugEditCall(_T("before move delete"));

				if(pVidWin)
				{
					pVidWin->put_Owner(NULL); pVidWin->Release(); pVidWin=NULL;
				}
				if(pMediaControl)
				{
					pMediaControl->Stop();pMediaControl->Release();pMediaControl=NULL;
				}
				DebugEditCall(_T("move stop"));

				pGraph=NULL;
				//다음 영상 플레이
				++mediafilenum%=mediafile.size();
				CString avfile = mediafile[mediafilenum];
				DebugEditCall(_T("new move"));
				CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**)&pGraph);
				if(pGraph !=NULL)
				{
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
				//PostMessage(hWnd, WM_MEDIATIMER, EC_COMPLETE, 0);
			}break;
		} 
	}catch(...)
	{
		GAFileStream::CreateWriteFile(_T("DShowError.txt"),(BYTE*)_T("EC_COMPLETE error"), 17, FILE_END);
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
	try{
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
					PostMessage(hWnd, WM_MEDIATIMER, EC_COMPLETE, 0);
					b = TRUE;
				}
				break;
			case EC_USERABORT:
			case EC_ERRORABORT:
				{
					//PostMessage(hWnd, WM_MEDIATIMER, evCode, 0);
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
	}catch(...)
	{
		GAFileStream::CreateWriteFile(_T("DShowError.txt"),(BYTE*)_T("Event error"), 11, FILE_END);
	}
	if(bFirstMediaRun==FALSE)
	{
		PostMessage(hWnd, WM_MEDIATIMER, 0, 0);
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
void CDShowPlay::RePaintVideo() 
{
// 	if (pVidWin)
// 	{
// 		pVidWin->SetWindowForeground(OATRUE);
// 	}
}