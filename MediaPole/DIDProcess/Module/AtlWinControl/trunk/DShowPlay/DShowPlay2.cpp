
#include "stdafx.h"
#include "DShowPlay2.h"
#define MEDIADLGTHREAD_LOOPTIME 1000
CDShowPlay2::CDShowPlay2():
bFirstMediaRun(FALSE),
mediafilenum(0)
{
}
CDShowPlay2::~CDShowPlay2()
{
	ReleaseDShow();
}
//Dlg 생성 초기화(이미지파일 직접로딩)
BOOL CDShowPlay2::initDShow(CString MediaDirectory, HWND _hWnd)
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


	//미디어 플레이어
	mpw.Create(hWnd, CRect(locationX, locationY, locationWidth, locationHeight),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MOVEMEDIA_1);
	/******************************동영상 플레이**********************************************************/
	GAFileStream::DirectoryFileFind(MediaDirectory, mediafile);
	if(mediafile.size())
	{
		CString avfile = mediafile[mediafilenum];
		LPWSTR szUniStr;
		// 유니코드로 변환 전 return 되는 길이얻기
		int nLen = MultiByteToWideChar(CP_ACP, 0, avfile, -1, NULL, NULL);
		nLen = nLen * sizeof(WCHAR);
		szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
		memset(szUniStr,0,nLen+2);
		// 이제 변환을 수행한다.
		MultiByteToWideChar(CP_ACP, 0, avfile, -1, szUniStr, nLen);	

		//======================================================//
		//			버튼 객체
		//======================================================//
		CComPtr<WMPLib::IWMPControls> pCtrl;
		CComPtr<WMPLib::IWMPSettings> pSetting;
		HRESULT hr = ::CoCreateInstance(WMPLib::CLSID_WindowsMediaPlayer, NULL, CLSCTX_ALL, WMPLib::IID_IWMPPlayer4, (LPVOID*)&pWMP);
		if (SUCCEEDED(hr)) 
		{
			pWMP->put_uiMode(L"none");
			pWMP->get_controls(&pCtrl);
			pWMP->put_enableContextMenu(FALSE);
			pWMP->put_stretchToFit(TRUE);
			pWMP->put_fullScreen(FALSE);
			AtlAxAttachControl(pWMP, mpw.m_hWnd, NULL);

			pWMP->put_URL(szUniStr);
			pWMP->get_settings(&pSetting);
			pSetting->put_volume(80);
		}
		delete szUniStr;
	}
	/*****************************************************************************************/
	//애니메이션 스래드
	MediaThread.Create(ThreadProcess, (LPVOID)this);
	return TRUE;
}

void CDShowPlay2::ReleaseDShow()
{
	if(MediaThread.IsRunning())
	{
		MediaThread.Release();
	}
	mpw.DestroyWindow();
}
void CDShowPlay2::MediaPlayLoop()
{
	// IMediaEvent의 GetEvent 함수를 호출할 때 파라메터로 사용할 변수들
	++mediafilenum%=mediafile.size();
	CString avfile = mediafile[mediafilenum];
	LPWSTR szUniStr;
	// 유니코드로 변환 전 return 되는 길이얻기
	int nLen = MultiByteToWideChar(CP_ACP, 0, avfile, -1, NULL, NULL);
	nLen = nLen * sizeof(WCHAR);
	szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
	memset(szUniStr,0,nLen+2);
	// 이제 변환을 수행한다.
	MultiByteToWideChar(CP_ACP, 0, avfile, -1, szUniStr, nLen);	
	pWMP->put_URL(szUniStr);
	delete szUniStr;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDShowPlay2::ThreadProcess(LPVOID lpArg)
{
	CDShowPlay2 *Media = (CDShowPlay2 *)lpArg;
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
void CDShowPlay2::ThreadLoopFunction()
{
	if(pWMP && mediafile.size())
	{
		WMPLib::WMPPlayState state;
		pWMP->get_playState(&state);
		if(state==WMPLib::wmppsStopped)
		{
			SendMessage(hWnd, WM_MEDIATIMER, 0,0);
		}
	}
}