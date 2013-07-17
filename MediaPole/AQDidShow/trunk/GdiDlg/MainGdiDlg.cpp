#include "stdAfx.h"
//#include <wmp.h>
#include "../Explorer/\ExplorerDlg.h"
#include "../ServeTabDlg/ServeTabDlg.h"
#include "../ServeManuDlg/ServeManuDlg.h"
#include "../ServeManuTabDlg/ServeManuTabDlg.h"
#include "../DlgObject/DlgObject.h"
#include "../ServePopDlg/ServePopDlg.h"
#include "../SpyProcess/SpyProcess.h"
#include "MainGdiDlg.h"
#define MAX_COMMANDDATA 2048

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#define NOTICURL	_T("http://smartaq.com/")

#define GET_HINSTANCE(hWnd)    ((HINSTANCE)::GetWindowLong((hWnd), GWL_HINSTANCE)) 

#define MAINGDIDLGTHREAD_LOOPTIME 35

QRCodeString QRValue;

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
hWnd(NULL),
MediaTagId(0),
writetype(AQNFCWriteType::NFCWrite_None),
ServePopdlg(NULL)
,AQDeviceInitCount(0)
,nfcFlag(_T("TRUE"))
#ifdef EXCUTESPY
,spyProc(NULL)
#endif //EXCUTESPY
,ManuTabDlgShow(_T(""))
#ifdef CONTENTLOCALSERVER
,Sserver(NULL)
#endif //CONTENTLOCALSERVER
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
	if(NfcThread.IsRunning())
	{
		NfcThread.Release();
	}

	if(TabDlg.IsEmpty()==FALSE)
	{
		POSITION pos = TabDlg.GetStartPosition();
		while (pos)
		{
			TabDlgMapPair tabptr = NULL;
			tabptr = TabDlg.GetNext(pos);
			tabptr->m_value->DestroyWindow();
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
			manuptr->m_value->DestroyWindow();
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
	if(DlgObject.IsEmpty()==FALSE)
	{
		POSITION pos = DlgObject.GetStartPosition();
		while (pos)
		{
			DlgObjectMapPair objptr = NULL;
			objptr = DlgObject.GetNext(pos);
			objptr->m_value->DestoryDlg();
			delete objptr->m_value;
		}
		//리스트에서 모두 삭제
		DlgObject.RemoveAll();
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
	if(Taggingevent.IsEmpty()==FALSE)
	{
		//리스트에서 모두 삭제
		Taggingevent.RemoveAll();
	}

#ifdef EXCUTESPY
	if(spyProc)
	{
		delete spyProc; spyProc=NULL;
	}
#endif //EXCUTESPY
#ifdef CONTENTLOCALSERVER
	if(Sserver)
	{
		delete Sserver; Sserver=NULL;
	}
#endif //CONTENTLOCALSERVER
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
	{
		TabDlg[strTabActive]->DrawAnimation();
	}

#ifdef EXCUTESPY
	if(spyProc)
	{
		spyProc->ThreadLoopFunction(spyProc);
	}
#endif //EXCUTESPY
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

	//
	//CRegistHelp::CreateRegRun("DIDRun", ModuleName);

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
/***************************************************************************/

/**************************UI  구성*************************************************/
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
/**************************윈도우 생성*************************************************/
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
	SetWindowPos(hWnd, NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);
/**************************Flash 윈도우 생성*************************************************/
	if(UIRootInfo.size() > 5 && UIRootInfo[5].Compare(_T("00"))!=0)
	{
		dlgtoken.clear();
		CTypeChangHelp::Tokenize(UIRootInfo[5].GetBuffer(0), dlgtoken);
		for (int i=0; i < (int)dlgtoken.size(); i++)
		{
			CDlgObject* dlgobj;
			dlgobj = new CDlgObject();
			dlgobj->initDlgObject(hWnd, dlgtoken[i].GetBuffer(0));
			DlgObject[dlgtoken[i]]=dlgobj;
		}
	}
/***********************************************************************************/
	CRect parentRect;
	GetWindowRect(_hWnd, &parentRect);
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
/*************************Tagging Event Data*****************************************************/
	//테깅 이벤트 데이터 로드
	vecFileStreamString TaggingEventLoadData;
	TCHAR *taggingeventpoint =_tcsrchr(ModuleName,'\\');
	taggingeventpoint++;
	_tcscpy_s(taggingeventpoint, didbase[4].GetLength()+1, didbase[4].GetBuffer(0));
	GAFileStream::CreateLineReadFile(ModuleName, TaggingEventLoadData);
	TaggingEventMsgData(TaggingEventLoadData);

/************************Pop 객체****************************************************/
	//클릭 이벤트 팝업 창 객체
	ServePopdlg = new CServePopDlg();
/************************ Media 파일 directory****************************************************/
	TCHAR* MediaDir = _tcsrchr(&ModuleName[0], '\\');
	_tcscpy_s(MediaDir+1, _tcslen(didbase[1])+1, didbase[1]);
	MediaDirectory=ModuleName;

/************************ wav 파일 ****************************************************/

/******************************* 실행파일 실행 객체  **************************************************/
#ifdef EXCUTESPY
	spyProc = new CSpyProcess();
	if(spyProc)
	{
		spyProc->initSpyProcess(hWnd);
	}
#endif //EXCUTESPY
/******************************* 서버  ************************************/
#ifdef CONTENTLOCALSERVER
	Sserver = new CSocketServer();
	if(Sserver)
	{
		Sserver->initServer(hWnd);
	}
#endif //CONTENTLOCALSERVER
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
			AQErrorCode::Enum ErrorCode = aqde.initDevice((LPVOID) this, ReaderEventFunc, P2pEventFunc, CardEventFunc);
			switch(ErrorCode)
			{
			case AQErrorCode::Any_Ok:
				{
					//초기 카드 모드 스타트
					aqde.SetFirstNFCCardModeSetting(AQPollingCardType::Card_Hostcard);
					//NDEFWrite 함수 타입 세팅
					writetype=AQNFCWriteType::NFCWrite_NdefDataWrite;
					//
					CommandDataWriteSetting(MediaTagId);
					TaggingId = MediaTagId;
					//초기 리더 모드 스타트
					//aqde.SetFirstNFCReaderModeSetting(CAQCmdFormat::Reader_TypeA);
					//초기 피투피 모드 스타트
					//aqde.SetFirstNFCP2PModeSetting(CAQCmdFormat::P2P_106Kpassive);
					DebugEditCall(_T("NFC Open"));
				}
				break;
			case AQErrorCode::Any_E_NotNfcOpen:
				{
					bAQDeviceReCall=TRUE;
#if DEBUGVIEWER
					DebugEditCall(_T("NFC NotNfcOpen"));
#else
					//MessageBox(NULL, _T("NFC NotNfcOpen"), _T("ok"), MB_OK);
					GAFileStream::ErrorWriteFile(_T("NotNfcOpen"));
#endif
				}
				break;
			case AQErrorCode::Any_E_NotSerialPort:
				{
					bAQDeviceReCall=TRUE;

#if DEBUGVIEWER
					DebugEditCall(_T("NFC Serial Port Open Faile"));
#else
					//MessageBox(NULL, _T("NFC Serial Port Open Faile"), _T("ok"), MB_OK);
					GAFileStream::ErrorWriteFile(_T("NFCSerialFaile"));
#endif
				}
				break;
			case AQErrorCode::Any_E_NotLoadLib:
				{
#if DEBUGVIEWER
					DebugEditCall(_T("NFC Load Dll Faile"));
#else
					//MessageBox(NULL, _T("NFC Load Dll Faile"), _T("ok"), MB_OK);
					GAFileStream::ErrorWriteFile(_T("NFCLoadDllFaile"));
#endif
				}
				break;
			}
		}else
		{
#if DEBUGVIEWER
			DebugEditCall(_T("Load Lib 실패"));
#else
			MessageBox(NULL, _T("Load Lib 실패"), _T("ok"), MB_OK);
			GAFileStream::ErrorWriteFile(_T("LoadLib"));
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
}
BOOL   CMainGdiDlg::CommandDataWriteSetting(UINT cmdnum)
{
	BOOL b=TRUE;
	BOOL bError=FALSE;
	CString str = Tagdata[cmdnum];
	AQErrorCode::Enum error = aqde.AQDeviceNFCData(str.GetBuffer(0), MAX_COMMANDDATA);
	if(error==AQErrorCode::Any_Ok)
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
#ifdef CONTENTLOCALSERVER
	if(Sserver)
	{
		CString str = Tagdata[cmdnum];
		str.Replace(_T("192.168.0.2"), Sserver->GetLocalIp());
		AQErrorCode::Enum error = aqde.AQDeviceNFCData(str.GetBuffer(0), MAX_COMMANDDATA);
		if(error==AQErrorCode::Any_Ok)
		{
			b=TRUE;
		}
	}
#endif //CONTENTLOCALSERVER
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL   CMainGdiDlg::MultiTagCommandDataWriteSetting(UINT cmdnum, CString _Selectnum)
{
	BOOL b=FALSE;
	BOOL bExist=FALSE;
	for (int i = 0; i < (int)MultiTagId.size(); i++)
	{
		if(MultiTagId[i]==cmdnum)
		{
			MultiTagId.erase(MultiTagId.begin()+i);
			bExist = TRUE;
			break;
		}
	}
	if(bExist==FALSE)
	{
		MultiTagId.push_back(cmdnum);
	}
	char MakeTagData[MAX_COMMANDDATA];
	memset(MakeTagData, 0, MAX_COMMANDDATA);
	int MakeTagDatalen = 0;
	if(MultiTagId.size()>0)
	{
		TaggingId = MultiTagId[0];
		CString str = Tagdata[MultiTagId[0]];
		memcpy(&MakeTagData[MakeTagDatalen], Tagdata[MultiTagId[0]], Tagdata[MultiTagId[0]].GetLength());
		MakeTagDatalen = Tagdata[MultiTagId[0]].GetLength();
		vector<CString> strToken;
		CTypeChangHelp::TokenizeCount(str.GetBuffer(0), strToken, 2);

		for (int i = 1; i < (int)MultiTagId.size(); i++)
		{
			CString strSub = Tagdata[MultiTagId[i]];
			vector<CString> strSubToken;
			CTypeChangHelp::TokenizeCount(strSub.GetBuffer(0), strSubToken, 2);
			if(strSubToken.size() >= 3 && strToken.size() >= 3  && strToken[0]==strSubToken[0] && strToken[1]==strSubToken[1])
			{
				MakeTagData[MakeTagDatalen++]=_T(',');
				str+=strSubToken[2];
				memcpy(&MakeTagData[MakeTagDatalen], strSubToken[2], strSubToken[2].GetLength());
				MakeTagDatalen += strSubToken[2].GetLength();
			}
		}
	}
	else
	{
		TaggingId = MediaTagId;
		memcpy(&MakeTagData[MakeTagDatalen], Tagdata[MediaTagId], Tagdata[MediaTagId].GetLength());
	}
	
	AQErrorCode::Enum error = aqde.AQDeviceNFCData(MakeTagData, MAX_COMMANDDATA);
	if(error==AQErrorCode::Any_Ok)
	{
		ManuTabDlgShow=_Selectnum;
		ManuTabDlg[ManuTabDlgShow]->ImageChange(MultiTagId.size());
		b=TRUE;
	}
	return b;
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
			if(ManuDlg.IsEmpty()==FALSE)
			{
				POSITION pos = ManuDlg.GetStartPosition();
				while (pos)
				{
					ManuDlgMapPair manuptr = NULL;
					manuptr = ManuDlg.GetNext(pos);
					manuptr->m_value->tagSelectClear();
				}
				MultiTagId.clear();
			}
			if(ServePopdlg->isActive())
			{
				ServePopdlg->ModalClose();
			}
			CString TaggingEventdt;
			if(Taggingevent.Lookup(TaggingId, TaggingEventdt))
			{
				vector<CString> TaggingToken;
				CTypeChangHelp::Tokenize(TaggingEventdt.GetBuffer(0), TaggingToken);
				if(ManuTabDlg.Lookup(TaggingToken[0]))
				{
					//사운드
					//GASound::SoundPlay(UIRoot+_T("\\")+TaggingToken[1]);
					sound.SetSoundPlay(UIRoot+_T("\\")+TaggingToken[1]);
					if(ManuTabDlgShow.Compare(_T(""))!=0)
					{
						if(ManuTabDlg[ManuTabDlgShow]->IsWindowShow())
						{
							ManuTabDlg[ManuTabDlgShow]->DlgShow(SW_HIDE);
							ManuTabDlgShow=_T("");
						}
					}
					ManuTabDlgShow = TaggingToken[0];
					ManuTabDlg[TaggingToken[0]]->DlgShow(SW_SHOW);
					if(TaggingId != MediaTagId)
						CommandDataWriteSetting(MediaTagId);
					TaggingId = MediaTagId;
				}
			}
		}break;
	case AQDCMSG_NFCOPENFAILE:
		{
			BOOL bAQDeviceFalse = FALSE;
			//전체 디바이스 Rest
			if(aqde.ModeReset_init())
			{
				//초기 카드 모드 스타트
				aqde.SetFirstNFCCardModeSetting(AQPollingCardType::Card_Hostcard);
				//NDEFWrite 함수 타입 세팅
				writetype=AQNFCWriteType::NFCWrite_NdefDataWrite;
				//
				CommandDataWriteSetting(MediaTagId);
				TaggingId = MediaTagId;
				DebugEditCall(_T("NFC Open"));
				bAQDeviceFalse=TRUE;
			}
			
			if(bAQDeviceFalse == FALSE && AQDeviceInitCount > 0)
			{
				GAFileStream::ErrorWriteFile(_T("NFCOpen"));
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
			char vc_b[BUFFSIZE_2048]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;
			if(ManuTabDlgShow.Compare(_T(""))!=0)
			{
				if(ManuTabDlg[ManuTabDlgShow]->IsWindowShow())
				{
					ManuTabDlg[ManuTabDlgShow]->DlgShow(SW_HIDE);
					ManuTabDlgShow=_T("");
				}
			}
			ManuTabDlgShow = vc_b;
			if(ManuTabDlg.Lookup(ManuTabDlgShow))
			{
				ManuTabDlg[ManuTabDlgShow]->DlgShow(SW_SHOW);
			}
			else
			{
				ManuTabDlgShow = _T("") ;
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
	switch (uMsg)
	{
	case WM_SERVEDLGTABMESSAGE:
		{
			ServeTabDlgMsg(wParam, lParam);
		}break;
	case WM_SERVEDLGMANUMESSAGE:
		{
			if(ManuDlg.IsEmpty()==FALSE)
			{
				POSITION pos = ManuDlg.GetStartPosition();
				while (pos)
				{
					ManuDlgMapPair manuptr = NULL;
					manuptr = ManuDlg.GetNext(pos);
					manuptr->m_value->tagSelectClear();
				}
				MultiTagId.clear();
				if(ManuTabDlgShow.Compare(_T(""))!=0)
				{
					if(ManuTabDlg[ManuTabDlgShow]->IsWindowShow())
					{
						ManuTabDlg[ManuTabDlgShow]->DlgShow(SW_HIDE);
						ManuTabDlgShow=_T("");
					}
				}
			}

			ServeMenuDlgMsg(wParam, lParam);
		}break;
	case WM_MEDIAMESSAGE:
		{
			MediaDlgMsg(wParam, lParam);
		}break;
	case WM_ACTIVEEXEMSG:
		{
			ActiveEXEMsg(wParam, lParam);
		}break;
	case WM_MULTITAGSELECT:
		{
			MultiTagDlgMsg(wParam, lParam);
		}break;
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
				if(CommandDataWriteSetting(Tagid))
				{
					TaggingId = Tagid;
					ServePopdlg->initDlg(TagToken[1]);
					ServePopdlg->DoModal(hWnd);
					CommandDataWriteSetting(MediaTagId);
					TaggingId = MediaTagId;
				}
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
		CTypeChangHelp::FirstTokenize(Eventdt.GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], EventType);
		switch (EventType)
		{
		case 0:
			{
				if(strTabActive.Compare(eventToken[1])!=0)
				{
					TabDlg[eventToken[1]]->ShowWindow(SW_SHOW);
					TabDlg[strTabActive]->ShowWindow(SW_HIDE);
					strTabActive=eventToken[1];
				}

			}break;
		case 1:
			{
				UINT Tagid=0;
				vector<CString> TagToken;
				CTypeChangHelp::FirstTokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				if(CommandDataWriteSetting(Tagid))
				{
					TaggingId = Tagid;
					ServePopdlg->initDlg(TagToken[1]);
					ServePopdlg->DoModal(hWnd);
					CommandDataWriteSetting(MediaTagId);
					TaggingId = MediaTagId;
				}
			}break;
		case 2:
			{
#ifdef EXCUTESPY
				if(eventToken[1]!=_T(""))
				{
					if(spyProc)
					{
						spyProc->SetActiveExeSpyPorcess(eventToken[1]);
					}
				}
#endif //EXCUTESPY
			}break;
		case 3:
			{
				UINT Tagid=0;
				vector<CString> TagToken;
				CTypeChangHelp::FirstTokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				if(ReplaceIpCommandDataWriteSetting(Tagid))
				{
					TaggingId = Tagid;
					ServePopdlg->initDlg(TagToken[1]);
					ServePopdlg->DoModal(hWnd);
					CommandDataWriteSetting(MediaTagId);
					TaggingId = MediaTagId;
				}
			}break;
		}
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::MediaDlgMsg(WPARAM wParam, LPARAM lParam)
{
	if(TaggingId == MediaTagId)
	{
		MediaTagId=wParam;
		CommandDataWriteSetting(MediaTagId);
		TaggingId = MediaTagId;
	}
	else
	{
		MediaTagId=wParam;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::MultiTagDlgMsg(WPARAM wParam, LPARAM lParam)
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
				if(CommandDataWriteSetting(Tagid))
				{
					TaggingId = Tagid;
					ServePopdlg->initDlg(TagToken[1]);
					ServePopdlg->DoModal(hWnd);
					CommandDataWriteSetting(MediaTagId);
					TaggingId = MediaTagId;
				}
			}break;
		case 11:
			{
				UINT Tagid=0;
				vector<CString> TagToken;
				CTypeChangHelp::FirstTokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				MultiTagCommandDataWriteSetting(Tagid, TagToken[1]);
			}break;
		}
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
// 			if(MediaPlay)
// 				MediaPlay->MediaStop();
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
			if(aqde.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeA)==AQErrorCode::Any_Ok)
			{
			}
		}break;
	case 1:
		{
// 			if(MediaPlay)
// 				MediaPlay->MediaRun();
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
			if(aqde.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Hostcard)==AQErrorCode::Any_Ok)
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
		int keyint = _tcstol(tokens[0], NULL, 10); 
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
//|Taggging 시 작동값
//|
//---------------------------------------------------------------
void CMainGdiDlg::TaggingEventMsgData(vecFileStreamString TaggingeventLoadData)
{
	UINT findid;
	vector<CString> eventToken;
	for (int i = 0; i < (int)TaggingeventLoadData.size(); i++)
	{
		findid=0;
		eventToken.clear();
		CTypeChangHelp::FirstTokenize(TaggingeventLoadData[i].GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], findid);
		Taggingevent[findid]=eventToken[1];
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CMainGdiDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					//DebugEditCall(_T("MifareEtcTag"));
				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
					//DebugEditCall(_T("Mifare1k4k"));
				}break;
			case ReaderModeDiscovered::TypeB:
				{
					//DebugEditCall(_T("TypeB"));
				}break;
			case ReaderModeDiscovered::Felica:
				{
					//DebugEditCall(_T("Felica"));
				}break;
			case ReaderModeDiscovered::JewelTopaz:
				{
					//DebugEditCall(_T("JewelTopaz"));
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					//DebugEditCall(_T("Iso15693"));
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			//DebugEditCall(_T("TargetEventLost"));
			if(aqde.PollingReStart()!=AQErrorCode::Any_Ok)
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
DWORD WINAPI CMainGdiDlg::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CMainGdiDlg::P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	switch(p2pkind)
	{
	case AQEventP2PKind::NfcActivated:
		{
			//DebugEditCall(_T("NfcActivated"));
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			//DebugEditCall(_T("NfcDeactivated"));

		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			//DebugEditCall(_T("NfcReciveData"));

		}break;
	case AQEventP2PKind::NfcNppData:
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
	case AQEventP2PKind::Llcp_Activated:
		{
			//DebugEditCall(_T("Llcp_Activated"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			//DebugEditCall(_T("Llcp_DeActivated"));
			//bP2PDeActiveTime=TRUE;
			//P2PDeActiveTime=GetTickCount()+P2P_ACTIVETIMEOUT;
		}break;
	}
	return 0;
}
DWORD WINAPI CMainGdiDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}

DWORD  CMainGdiDlg::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case AQEventCardKind::FieldOn:
		{
			DebugEditCall(_T("FieldOn"));
			//bCardFieldOn=TRUE;
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			DebugEditCall(_T("CardDeactivated"));
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
		}break;
	case AQEventCardKind::CardActivated:
		{
			DebugEditCall(_T("CardActivated"));
		}break;
	case AQEventCardKind::FieldOff:
		{
			//DebugEditCall(_T("FieldOff"));
			//PostMessage(hWnd, WM_DEVICECMDCALLMESSAGE, CAQCmdFormat::FiledOffMsg, NULL);
		}break;
	case AQEventCardKind::Transaction:
		{
			DebugEditCall(_T("NdefComplete"));
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
			PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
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
// 	if(MediaPlay)
// 	{
// 		MediaPlay->	MediaPlayLoop(nIDEvent);
// 	}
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