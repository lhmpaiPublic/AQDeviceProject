#include "stdAfx.h"
//#include <wmp.h>
#include "../Explorer/\ExplorerDlg.h"
#include "../OutputDebug/OutputDebug.h"
#include "../ServeTabDlg/ServeTabDlg.h"
#include "../ServeManuDlg/ServeManuDlg.h"
#include "../ServeManuTabDlg/ServeManuTabDlg.h"
#include "../ServePopDlg/ServePopDlg.h"
#include "../ServeAlphaDlg/ServeAlphaDlg.h"
#include "../AQNFCParser/AQNFCParser.h"
#include "../SpyProcess/SpyProcess.h"
#include "MainGdiDlg.h"
#define MAX_COMMANDDATA 1026

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#define NOTICURL	_T("http://smartaq.com/")

#define GET_HINSTANCE(hWnd)    ((HINSTANCE)::GetWindowLong((hWnd), GWL_HINSTANCE)) 

#define MAINGDIDLGTHREAD_LOOPTIME 35

//CAtlmapNfcData commanddata;
QRCodeString QRValue;

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
hWnd(NULL),
MediaTagId(0),
ServePopdlg(NULL),
MediaPlay(NULL)
,AQDeviceInitCount(0)
,nfcFlag(_T("TRUE"))
,Sserver(NULL)
,CompletString(_T(""))
,spyProc(NULL)
,bCloseEvent(FALSE)
,ServerMsgString(_T("complete"))
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMainGdiDlg::~CMainGdiDlg()
{
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::ControlDestroy()
{
	bCloseEvent=TRUE;
	if(NfcThread.IsRunning())
	{
		NfcThread.Release();
	}
	Sleep(10);
	if(TabDlg.IsEmpty()==FALSE)
	{
		POSITION pos = TabDlg.GetStartPosition();
		while (pos)
		{
			TabDlgMapPair tabptr = NULL;
			tabptr = TabDlg.GetNext(pos);
			tabptr->m_value->DestoryDlg();
			delete tabptr->m_value;
		}
		//리스트에서 모두 삭제
		TabDlg.RemoveAll();
	}
	if(ManuDlg.IsEmpty()==FALSE)
	{
		POSITION pos = ManuDlg.GetStartPosition();
		while (pos)
		{
			ManuDlgMapPair manuptr = NULL;
			manuptr = ManuDlg.GetNext(pos);
			manuptr->m_value->DestoryDlg();
			delete manuptr->m_value;
		}
		//리스트에서 모두 삭제
		ManuDlg.RemoveAll();
	}
	if(ManuTabDlg.IsEmpty()==FALSE)
	{
		POSITION pos = ManuTabDlg.GetStartPosition();
		while (pos)
		{
			ManuTabDlgMapPair manuptr = NULL;
			manuptr = ManuTabDlg.GetNext(pos);
			manuptr->m_value->DestoryDlg();
			delete manuptr->m_value;
		}
		//리스트에서 모두 삭제
		ManuTabDlg.RemoveAll();
	}
	//
	if(ServePopdlg)
	{
		delete ServePopdlg; ServePopdlg=NULL;
	}
	if(UIevent.IsEmpty()==FALSE)
	{
		//리스트에서 모두 삭제
		UIevent.RemoveAll();
	}
	if(MediaPlay)
	{
		delete MediaPlay;MediaPlay=NULL;
	}
	if(Sserver)
	{
		delete Sserver; Sserver=NULL;
	}
	if(spyProc)
	{
		delete spyProc; spyProc=NULL;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::ThreadProcess(LPVOID lpArg)
{
	CMainGdiDlg *MallDlg = (CMainGdiDlg *)lpArg;
	while (MallDlg->NfcThread.IsRunning()  && MallDlg->NfcThread.WaitForThread(MAINGDIDLGTHREAD_LOOPTIME)==FALSE)
	{
		if(MallDlg->bCloseEvent)
			break;
		MallDlg->ThreadLoopFunction();
	}
	MallDlg->NfcThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::ThreadLoopFunction()
{
	if(ManuDlg.IsEmpty()==FALSE)
	{
		POSITION pos = ManuDlg.GetStartPosition();
		while (pos)
		{
			ManuDlgMapPair manuptr = NULL;
			manuptr = ManuDlg.GetNext(pos);
			if(manuptr->m_value)
				manuptr->m_value->DrawAnimation();
		}
	}
	if(ManuTabDlg.IsEmpty()==FALSE)
	{
		POSITION pos = ManuTabDlg.GetStartPosition();
		while (pos)
		{
			ManuTabDlgMapPair manuptr = NULL;
			manuptr = ManuTabDlg.GetNext(pos);
			if(manuptr->m_value)
				manuptr->m_value->DrawAnimation();
		}
	}
	if(TabDlg.IsEmpty()==FALSE && TabDlg[strTabActive])
		TabDlg[strTabActive]->DrawAnimation();
	if(MediaPlay)
	{
		MediaPlay->ThreadLoopFunction(MediaPlay);
	}
	if(spyProc)
	{
		spyProc->ThreadLoopFunction(spyProc);
	}

}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------
void CMainGdiDlg::initDlg(HWND _hWnd)
{
	//========================================
	// HWND 저장
	//========================================
	hWnd = _hWnd;
	//========================================
	TCHAR ModuleName[MAX_PATH];
	vecFileStreamString didbase;
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);

	TCHAR* point = _tcsrchr(&ModuleName[0], '.');
	TCHAR * txt = _T(".txt");
	_tcscpy_s(point, _tcslen(txt)+1, txt);
	if(GAFileStream::CreateLineReadFile(ModuleName, didbase)==FALSE) return;
/************************ UI 파일 Root directory ****************************************************/
	TCHAR* UIpoint = _tcsrchr(&ModuleName[0], '\\');
	_tcscpy_s(UIpoint+1, _tcslen(didbase[0])+1, didbase[0]);
	UIRoot=ModuleName;

/******************************* AQ device **************************************************/
	//
	vecFileStreamString UIRootInfo;
	if(GAFileStream::CreateLineReadFile(UIRoot+_T(".txt"), UIRootInfo)==FALSE) return;

	UINT locationX;
	UINT locationY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(UIRootInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);

	UIRootBackgrand=UIRoot+_T("\\")+UIRootInfo[1];

	//메인 배경 이미지에 맞게  생성
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad(UIRootBackgrand.GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
 	SIZE bmSize;
 	backimage.GetSize(bmSize);
 	SetWindowPos(hWnd, NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_HIDEWINDOW);

	CRect parentRect;
	GetWindowRect(_hWnd, &parentRect);

/*********************UI 구성 객체(버튼 롤링 애니메이션)*******************************************************/
	vecFileStreamString dlgtoken;
	if(UIRootInfo[2].Compare(_T("00"))!=0)
	{
		dlgtoken.clear();
		CTypeChangHelp::Tokenize(UIRootInfo[2].GetBuffer(0), dlgtoken);
		strTabActive=dlgtoken[0];
		for (int i=0; i < (int)dlgtoken.size(); i++)
		{
			CServeTabDlg* ServeTabdlg=NULL;
			ServeTabdlg = new CServeTabDlg();
			ServeTabdlg->initDlg(dlgtoken[i].GetBuffer(0));
			ServeTabdlg->Create(hWnd);
			ServeTabdlg->ShowWindow(SW_HIDE);
			TabDlg[dlgtoken[i]]=ServeTabdlg;
		}
		TabDlg[strTabActive]->ShowWindow(SW_SHOW);
	}
/**************************UI 구성 객체(버튼 애니메이션 제외한 구성)*************************************************/
	if(UIRootInfo[3].Compare(_T("00"))!=0)
	{
		dlgtoken.clear();
		CTypeChangHelp::Tokenize(UIRootInfo[3].GetBuffer(0), dlgtoken);
		for (int i=0; i < (int)dlgtoken.size(); i++)
		{
			CServeManuDlg* ServeManudlg;
			ServeManudlg = new CServeManuDlg();
			ServeManudlg->initDlg(dlgtoken[i].GetBuffer(0));
			ServeManudlg->Create(hWnd);
			ServeManudlg->ShowWindow(SW_SHOW);
			ManuDlg[dlgtoken[i]]=ServeManudlg;
		}
	}
/**************************UI 구성 객체(버튼 애니메이션 제외한 구성)*************************************************/
	if(UIRootInfo.size() > 4 && UIRootInfo[4].Compare(_T("00"))!=0)
	{
		dlgtoken.clear();
		CTypeChangHelp::Tokenize(UIRootInfo[4].GetBuffer(0), dlgtoken);
		for (int i=0; i < (int)dlgtoken.size(); i++)
		{
			CServeManuTabDlg* ServeManuTabdlg;
			ServeManuTabdlg = new CServeManuTabDlg();
			ServeManuTabdlg->initDlg(dlgtoken[i].GetBuffer(0));
			ServeManuTabdlg->Create(hWnd);
			ServeManuTabdlg->ShowWindow(SW_HIDE);
			ManuTabDlg[dlgtoken[i]]=ServeManuTabdlg;
		}
	}
/**************************UI XML 파싱 구성*************************************************/

/*************************Tag Data*****************************************************/
	//데이터 로드
	vecFileStreamString CmdLoadData;
	TCHAR * Cmdpoint =_tcsrchr(ModuleName,'\\');
	Cmdpoint++;
	_tcscpy_s(Cmdpoint, didbase[2].GetLength()+1, didbase[2].GetBuffer(0));
	GAFileStream::CreateLineReadFile(ModuleName, CmdLoadData);
	LoadCommandData(CmdLoadData);
/*************************Event Data*****************************************************/
	//이벤트 데이터 로드
	vecFileStreamString EventLoadData;
	TCHAR *eventpoint =_tcsrchr(ModuleName,'\\');
	eventpoint++;
	_tcscpy_s(eventpoint, didbase[3].GetLength()+1, didbase[3].GetBuffer(0));
	GAFileStream::CreateLineReadFile(ModuleName, EventLoadData);
	EventMsgData(EventLoadData);
/************************Pop 객체****************************************************/
	//클릭 이벤트 팝업 창 객체
	ServePopdlg = new CServePopDlg();
/************************ Media 파일 directory****************************************************/
	TCHAR* MediaDir = _tcsrchr(&ModuleName[0], '\\');
	_tcscpy_s(MediaDir+1, _tcslen(didbase[1])+1, didbase[1]);

	MediaPlay = new CDShowPlay1();
	if(MediaPlay->initDShow(ModuleName, hWnd)==FALSE)
	{
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		PostMessage(hWnd, WM_COMMAND, wparam, 0);
		return;
	}
/************************ wav 파일 ****************************************************/
	dlgtoken.clear();
	CTypeChangHelp::Tokenize(didbase[5].GetBuffer(0), dlgtoken);
	//Tagdownwav = UIRoot+_T("\\")+ dlgtoken[0];
	cardDetectEvent.Open(UIRoot+_T("\\")+ dlgtoken[0]);
	clickEvent.Open(UIRoot+_T("\\")+ dlgtoken[1]);
/*******************************  **************************************************/
/******************************* AQ device **************************************************/
	
	didbase[7].Replace(_T(" "), _T(""));
	nfcFlag = _tcsrchr(didbase[7], _T('='))+1 ;

	BOOL bAQDeviceReCall = FALSE;
	if(nfcFlag.Compare(_T("TRUE"))==0)
	{
		TCHAR * ActiveName =_tcsrchr(ModuleName,'\\');
		_tcscpy_s(ActiveName+1, _tcslen(didbase[6])+1, didbase[6]);
		if(aqde.initAQdeviceCmd(hWnd, ModuleName)==TRUE)
		{
			AQErrorCode ErrorCode = aqde.AQNFCManager(this);
			switch(ErrorCode)
			{
			case Any_Ok:
				{
					//Call back Function Setting
					if(aqde.SetNFCCardMode(CardEventFunc)==Any_Ok)
					{
						CommandDataWriteSetting(MediaTagId);
					}
				}
				break;
			case Any_E_NotNfcOpen:
				{
					bAQDeviceReCall=TRUE;
#if DEBUGVIEWER
					//DebugEditCall(_T("NFC NotNfcOpen"));
#else
					//MessageBox(NULL, _T("NFC NotNfcOpen"), _T("ok"), MB_OK);
					GAFileStream::ErrorWriteFile(_T("NotNfcOpen_Error"));
#endif
				}
				break;
			case Any_E_NotSerialPort:
				{
					bAQDeviceReCall=TRUE;

#if DEBUGVIEWER
					//DebugEditCall(_T("NFC Serial Port Open Faile"));
#else
					//MessageBox(NULL, _T("NFC Serial Port Open Faile"), _T("ok"), MB_OK);
					GAFileStream::ErrorWriteFile(_T("NFCSerialFaile_Error"));
#endif
				}
				break;
			case Any_E_NotLoadLib:
				{
#if DEBUGVIEWER
					//DebugEditCall(_T("NFC Load Dll Faile"));
#else
					//MessageBox(NULL, _T("NFC Load Dll Faile"), _T("ok"), MB_OK);
					GAFileStream::ErrorWriteFile(_T("NFCLoadDllFaile_Error"));
#endif
				}
				break;
			}
		}else
		{
#if DEBUGVIEWER
			//DebugEditCall(_T("Load Lib 실패"));
#else
			MessageBox(NULL, _T("Load Lib 실패"), _T("ok"), MB_OK);
			GAFileStream::ErrorWriteFile(_T("LoadLib_Error"));
#endif
		}
	}
	// 	if(bAQDeviceFalse==FALSE)
	// 	{
	// 		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
	// 		PostMessage(hWnd, WM_COMMAND, wparam, 0);
	// 		return;
	// 	}
/*****************************************************************************************/
	//애니메이션 스래드
	NfcThread.Create(ThreadProcess, (LPVOID)this);
/********************************************************************************************/
	if(bAQDeviceReCall)
	{
		AQDeviceInitCount=5;
		PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_NFCOPENFAILE, NULL);
	}
	//
	Sserver = new CSocketServer();
	if(Sserver)
	{
		Sserver->initServer(hWnd);
	}
	spyProc = new CSpyProcess();
	if(spyProc)
	{
		spyProc->initSpyProcess(hWnd);
	}
	ShowWindow(hWnd, SW_SHOW);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL   CMainGdiDlg::CommandDataWriteSetting(UINT cmdnum)
{
	BOOL b=FALSE;
	BOOL bError=FALSE;
	CString str = Tagdata[cmdnum];
	AQErrorCode error = aqde.AQDeviceNFCData(str.GetBuffer(0), MAX_COMMANDDATA);
	if(error==Any_Ok)
	{
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL   CMainGdiDlg::ReplaceIpCommandDataWriteSetting(UINT cmdnum)
{
	BOOL b=FALSE;
	BOOL bError=FALSE;
	CString str = Tagdata[cmdnum];
	str.Replace(_T("192.168.0.2"), Sserver->GetLocalIp());
	AQErrorCode error = aqde.AQDeviceNFCData(str.GetBuffer(0), MAX_COMMANDDATA);
	if(error==Any_Ok)
	{
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|Dlg 그리기 함수
//|
//---------------------------------------------------------------
void CMainGdiDlg::DrawPaint()
{
	if(MediaPlay)
		MediaPlay->RePaintVideo();
}
//--------------------------------------------------------------
//|
//| 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ButtonClickedMessage(UINT uNotifyCode, int nID)
{
	switch(nID)
	{
	case IDC_TEMP:
		{
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//| UI 조정 이벤트 받기 위한 함수
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::NfcAqDeviceMessage(WPARAM wParam, LPARAM lParam)
{
	BOOL b=FALSE;
	switch (wParam)
	{
	case AQDCMSG_COMPLET:
		{
			if(ServePopdlg->isActive())
			{
				ServePopdlg->ModalClose();
			}
			//사운드
			cardDetectEvent.SetPosition(0);

			if(ManuTabDlg.Lookup(ServerMsgString))
			{
				if(ManuTabDlg[ServerMsgString]->IsWindowShow())
				{
					ManuTabDlg[ServerMsgString]->DlgShow(SW_HIDE);
				}
			}
			ServerMsgString = _T("complete");
			if(ManuTabDlg.Lookup(_T("complete")))
			{
				ManuTabDlg[_T("complete")]->DlgShow(SW_SHOW);
			}
		}break;
	case AQDCMSG_NFCOPENFAILE:
		{
			BOOL bAQDeviceFalse = FALSE;
			//전체 디바이스 Rest
			if(aqde.ModeReset_init())
			{
				//Call back Function Setting
				if(aqde.SetNFCCardMode(CardEventFunc)==Any_Ok)
				{
					bAQDeviceFalse=TRUE;
					CommandDataWriteSetting(MediaTagId);
				}
			}
			
			if(bAQDeviceFalse == FALSE && AQDeviceInitCount > 0)
			{
				GAFileStream::ErrorWriteFile(_T("NFCOpen_Error"));
				AQDeviceInitCount--;
				PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_NFCOPENFAILE, NULL);
				Sleep(10);
				if(AQDeviceInitCount <= 0)
				{
					MessageBox(NULL, _T("NFC NotNfcOpen"), _T("ok"), MB_OK);
					//AtomSendMessage(SpyAtomData, _T("NFC NotNfcOpen"), 1);
				}				
			}
		}break;
	case AQDCMSG_CLOSE:
		{
		}
		break;
	case AQDCMSG_SERVER:
		{
			if(ServePopdlg->isActive())
			{
				ServePopdlg->ModalClose();
			}
			char vc_b[BUFFSIZE_2048]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;
			if(ManuTabDlg.Lookup(ServerMsgString))
			{
				if(ManuTabDlg[ServerMsgString]->IsWindowShow())
				{
					ManuTabDlg[ServerMsgString]->DlgShow(SW_HIDE);
				}
			}
			ServerMsgString = vc_b;
			if(ManuTabDlg.Lookup(ServerMsgString))
			{
				ManuTabDlg[ServerMsgString]->DlgShow(SW_SHOW);
			}
			else
			{
				ServerMsgString = _T("") ;
			}
		}
		break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ServeDlgMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL b=FALSE;
	if(ServerMsgString.Compare(_T(""))==0 || ServerMsgString.Compare(_T("complete"))==0)
	{

		switch (uMsg)
		{
		case WM_SERVEDLGTABMESSAGE:
			{
				clickEvent.SetPosition(0);
				ServeTabDlgMsg(wParam, lParam);
			}break;
		case WM_SERVEDLGMANUMESSAGE:
			{
				clickEvent.SetPosition(0);
				ServeMenuDlgMsg(wParam, lParam);
			}break;
		case WM_MEDIAMESSAGE:
			{
				MediaDlgMsg(wParam, lParam);
			}break;
		case WM_ACTIVEEXEMSG:
			{
				clickEvent.SetPosition(0);
				ActiveEXEMsg(wParam, lParam);
			}break;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::ServeTabDlgMsg(WPARAM wParam, LPARAM lParam)
{
	if(UIevent.IsEmpty()) return;
	CString Eventdt;
	if(UIevent.Lookup((UINT)wParam, Eventdt))
	{
		UINT EventType=0;
		vector<CString> eventToken;
		CTypeChangHelp::FirstTokenize(Eventdt.GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], EventType);
		switch (EventType)
		{
		case 1:
			{
				UINT Tagid=0;
				vector<CString> TagToken;
				CTypeChangHelp::FirstTokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				CommandDataWriteSetting(Tagid);
				ServePopdlg->initDlg(TagToken[1]);
				ServePopdlg->DoModal(hWnd);
				CommandDataWriteSetting(MediaTagId);
			}break;
		case 2:
			{

			}break;
		}
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::ServeMenuDlgMsg(WPARAM wParam, LPARAM lParam)
{
	if(UIevent.IsEmpty()) return;
	CString Eventdt;
	if(UIevent.Lookup((UINT)wParam, Eventdt))
	{
		UINT EventType=0;
		vector<CString> eventToken;
		CTypeChangHelp::TokenizeCount(Eventdt.GetBuffer(0), eventToken, 2);
		CTypeChangHelp::stringtoUINT(eventToken[0], EventType);
		CompletString = eventToken[1];
		switch (EventType)
		{
		case 0:
			{
				if(strTabActive.Compare(eventToken[2])!=0)
				{
					TabDlg[eventToken[2]]->ShowWindow(SW_SHOW);
					TabDlg[strTabActive]->ShowWindow(SW_HIDE);
					strTabActive=eventToken[2];
				}

			}break;
		case 1:
			{
				UINT Tagid=0;
				vector<CString> TagToken;
				CTypeChangHelp::FirstTokenize(eventToken[2].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				CommandDataWriteSetting(Tagid);
				ServePopdlg->initDlg(TagToken[1]);
				ServePopdlg->DoModal(hWnd);
				CommandDataWriteSetting(MediaTagId);
			}break;
		case 2:
			{
				if(eventToken[2]!=_T(""))
				{
					if(spyProc)
					{
						spyProc->SetActiveExeSpyPorcess(eventToken[2]);
					}
				}
			}break;
		case 3:
			{
				UINT Tagid=0;
				vector<CString> TagToken;
				CTypeChangHelp::FirstTokenize(eventToken[2].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				ReplaceIpCommandDataWriteSetting(Tagid);
				ServePopdlg->initDlg(TagToken[1]);
				ServePopdlg->DoModal(hWnd);
				CommandDataWriteSetting(MediaTagId);
			}break;
		}
		CompletString=_T("");
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::MediaDlgMsg(WPARAM wParam, LPARAM lParam)
{
	MediaTagId=wParam;
	if(ServePopdlg->isActive()==FALSE)
	{
		CommandDataWriteSetting(MediaTagId);
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::ActiveEXEMsg(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case 0:
		{
			MediaPlay->MediaStop();
			if(ManuDlg.IsEmpty()==FALSE)
			{
				POSITION pos = ManuDlg.GetStartPosition();
				while (pos)
				{
					ManuDlgMapPair manuptr = NULL;
					manuptr = ManuDlg.GetNext(pos);
					if(manuptr->m_value)
						manuptr->m_value->MediaStop();
				}
			}
			aqde.PollingStop();
			if(aqde.SetNFCReaderMode(ReaderEventFunc, Reader_TypeA)==Any_Ok)
			{
			}
		}break;
	case 1:
		{
			MediaPlay->MediaRun();
			if(ManuDlg.IsEmpty()==FALSE)
			{
				POSITION pos = ManuDlg.GetStartPosition();
				while (pos)
				{
					ManuDlgMapPair manuptr = NULL;
					manuptr = ManuDlg.GetNext(pos);
					if(manuptr->m_value)
						manuptr->m_value->MediaRun();
				}
			}
			aqde.PollingStop();
			//Call back Function Setting
			if(aqde.SetNFCCardMode(CardEventFunc)==Any_Ok)
			{
				CommandDataWriteSetting(MediaTagId);
			}
			ShowWindow(hWnd, SW_SHOW);
		}break;
	}
}
//--------------------------------------------------------------
//|
//|강제로 다시 그리기
//|
//---------------------------------------------------------------
void CMainGdiDlg::MainGdiinvalidateRect(CRect* Rc, BOOL bErase)
{
	InvalidateRect(hWnd, Rc, bErase);
	//InvalidateRect를 강제로 바로 실행 하기 위해존제..
	UpdateWindow(hWnd);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainGdiDlg::LoadCommandData(vecFileStreamString CmdLoadData)
{
	for (int i = 0; i < (int)CmdLoadData.size(); i++)
	{
		vector<CString> tokens;
		CTypeChangHelp::FirstTokenize(CmdLoadData[i].GetBuffer(0), tokens);
		int keyint = strtol(tokens[0], NULL, 10); 
		Tagdata[keyint]=tokens[1];
	}
}
//--------------------------------------------------------------
//|
//|컨트롤 이벤트 메시지 처리를 위한 데이터 저장
//|
//---------------------------------------------------------------
void CMainGdiDlg::EventMsgData(vecFileStreamString eventLoadData)
{
	UINT findid;
	vector<CString> eventToken;
	for (int i = 0; i < (int)eventLoadData.size(); i++)
	{
		findid=0;
		eventToken.clear();
		CTypeChangHelp::FirstTokenize(eventLoadData[i].GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], findid);
		UIevent[findid]=eventToken[1];
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind readkind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CMainGdiDlg::ReaderEventMessage(AQEventReaderKind readkind, byte* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case TargetDiscovered:
		{
			ReaderModeDiscovered targettype = (ReaderModeDiscovered)eventdata[0];
			switch(targettype)
			{
			case TypeA:
				{
				}break;
			case MifareEtcTag:
				{
					//DebugEditCall(_T("MifareEtcTag"));
				}break;
			case Mifare1k4k:
				{
					//DebugEditCall(_T("Mifare1k4k"));
				}break;
			case TypeB:
				{
					//DebugEditCall(_T("TypeB"));
				}break;
			case Felica:
				{
					//DebugEditCall(_T("Felica"));
				}break;
			case JewelTopaz:
				{
					//DebugEditCall(_T("JewelTopaz"));
				}break;
			case Iso15693:
				{
					//DebugEditCall(_T("Iso15693"));
				}break;
			}
		}break;
	case TargetEventLost:
		{
			//DebugEditCall(_T("TargetEventLost"));
			if(aqde.PollingReStart()!=Any_Ok)
			{
				//전체 디바이스 Rest
				if(aqde.ModeReset_init())
				{
				}
			}

		}break;
	}
	return 0;
}
DWORD WINAPI CMainGdiDlg::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CMainGdiDlg::P2pEventMessage(AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen)
{
	switch(p2pkind)
	{
	case NfcActivated:
		{
			//DebugEditCall(_T("NfcActivated"));
		}break;
	case NfcDeactivated:
		{
			//DebugEditCall(_T("NfcDeactivated"));

		}break;
	case NfcReciveData:
		{
			//DebugEditCall(_T("NfcReciveData"));

		}break;
	case NfcNppData:
		{
			//DebugEditCall(_T("NfcNppData"));
			if(eventdatalen<=0) break;
			//길이 카피
			UINT ndeflen=0;
			byte bklen[4];
			byte NdefData[MAX_COMMANDDATA];
			bklen[3] =  eventdata[0];
			bklen[2] =  eventdata[1];
			bklen[1] =  eventdata[2];
			bklen[0] =  eventdata[3];
			memcpy(&ndeflen, bklen, 4);
			memcpy(&NdefData[0], &eventdata[4], ndeflen);
			CString dt = CTypeChangHelp::byteToHexbyteValue(NdefData, ndeflen);
			//DebugEditCall(dt.GetBuffer(0));

		}break;
	case Llcp_Activated:
		{
			//DebugEditCall(_T("Llcp_Activated"));
		}break;
	case Llcp_DeActivated:
		{
			//DebugEditCall(_T("Llcp_DeActivated"));
			//bP2PDeActiveTime=TRUE;
			//P2PDeActiveTime=GetTickCount()+P2P_ACTIVETIMEOUT;
		}break;
	}
	return 0;
}
DWORD WINAPI CMainGdiDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind cardkind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}

DWORD  CMainGdiDlg::CardEventMessage(AQEventCardKind cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case FieldOn:
		{
			//DebugEditCall(_T("FieldOn"));
			//bCardFieldOn=TRUE;
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
		}break;
	case CardDeactivated:
		{
			//DebugEditCall(_T("CardDeactivated"));
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
		}break;
	case CardActivated:
		{
			//DebugEditCall(_T("CardActivated"));
		}break;
	case FieldOff:
		{
			//DebugEditCall(_T("FieldOff"));
			//PostMessage(hWnd, WM_DEVICECMDCALLMESSAGE, CAQCmdFormat::FiledOffMsg, NULL);
		}break;
	case Transaction:
		{
			//DebugEditCall(_T("NdefComplete"));
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
			if(CompletString.Compare(_T(""))==0 || CompletString.Compare(_T("complete"))==0)
			{
				PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
			}
			else
			{
				int len = CompletString.GetLength();
				byte* data = new byte[len+5];
				ZeroMemory(data, len+5);
				memcpy(&data[0], &len, 4);
				memcpy(&data[4], CompletString.GetBuffer(0), len);
				PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_SERVER, (LPARAM)data);
			}
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CMainGdiDlg::DebugEditCall(CString str)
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
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::MediaPlayTimer(UINT nIDEvent)
{
	BOOL b=FALSE;
	if(MediaPlay)
		MediaPlay->	MediaPlayLoop(nIDEvent);
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainGdiDlg::AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag)
{

	HWND tohwnd=FindWindow(NULL, win);
	if(tohwnd)
	{
		Atom = GlobalAddAtom(senddata);
		::SendMessage(tohwnd, WM_IPCATOM, MAKEWPARAM(Atom, flag), 0);
	}
}