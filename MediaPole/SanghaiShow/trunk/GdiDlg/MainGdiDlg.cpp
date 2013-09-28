#include "stdAfx.h"
//#include <wmp.h>
#include "../Explorer/\ExplorerDlg.h"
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
hWnd(NULL)
,writetype(AQNFCWriteType::NFCWrite_None)
,ServePopdlg(NULL)
,nfcFlag(_T("TRUE"))
,bAQStart(AQErrorCode::Any_E_Resp)
,bTrensfer(FALSE)
,P2PTagString(_T(""))
#ifdef EXCUTESPY
,spyProc(NULL)
#endif //EXCUTESPY
,ManuTabDlgShow(_T(""))
#ifdef CONTENTLOCALSERVER
,Sserver(NULL)
#endif //CONTENTLOCALSERVER
#ifdef DEBBUGWRITE
,debug(NULL)
#endif //DEBBUGWRITE
,CompletSet(0)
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

	if(HtmlDlg.IsEmpty()==FALSE)
	{
		POSITION pos = HtmlDlg.GetStartPosition();
		while (pos)
		{
			HtmlDlgMapPair htmlptr = NULL;
			htmlptr = HtmlDlg.GetNext(pos);
			htmlptr->m_value->DestroyWindow();
			delete htmlptr->m_value;
		}
		//리스트에서 모두 삭제
		HtmlDlg.RemoveAll();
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
	if(ClsidTag.IsEmpty()==FALSE)
	{
		POSITION pos = ClsidTag.GetStartPosition();
		//리스트에서 모두 삭제
		ClsidTag.RemoveAll();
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

#ifdef DEBBUGWRITE
	if(debug)
	{
		delete debug; debug=NULL;
		CDebugDlg::Obj = NULL;
	}
#endif //DEBBUGWRITE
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
/******************************* 디버그  ************************************/
#ifdef DEBBUGWRITE
	debug = new CDebugDlg();
	if(debug)
	{
		debug->Create(hWnd);
	}
	CDebugDlg::Obj=debug;
#endif //DEBBUGWRITE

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
/*********************UI 구성 객체(버튼 롤링 애니메이션)*******************************************************/
	vecFileStreamString dlgtoken;
	if(UIRootInfo[2].Compare(_T("00"))!=0)
	{
		dlgtoken.clear();
		CTypeChangHelp::Tokenize(UIRootInfo[2].GetBuffer(0), dlgtoken);
		strTabActive=dlgtoken[0];
		for (int i=0; i < (int)dlgtoken.size(); i++)
		{
			CHtmlViewDlg* htmldlg=NULL;
			htmldlg = new CHtmlViewDlg();
			htmldlg->initDlg(dlgtoken[i].GetBuffer(0));
			htmldlg->Create(hWnd);
			htmldlg->ShowWindow(SW_SHOW);
			HtmlDlg[dlgtoken[i]]=htmldlg;
		}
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
/************************ 사용하지 않음****************************************************/
	vecFileStreamString WinInfo;
	TCHAR * Wininfopoint =_tcsrchr(ModuleName,'\\');
	Wininfopoint++;
	_tcscpy_s(Wininfopoint, didbase[1].GetLength()+1, didbase[1].GetBuffer(0));
	GAFileStream::CreateLineReadFile(ModuleName, WinInfo);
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
/*************************Tag Data*****************************************************/
	//데이터 로드
	vecFileStreamString CLSIDTagLoadData;
	TCHAR * clsidpoint =_tcsrchr(ModuleName,'\\');
	clsidpoint++;
	_tcscpy_s(clsidpoint, didbase[5].GetLength()+1, didbase[5].GetBuffer(0));
	GAFileStream::CreateLineReadFile(ModuleName, CLSIDTagLoadData);
	LoadCLSIDTagData(CLSIDTagLoadData);
/************************Pop 객체****************************************************/
	//클릭 이벤트 팝업 창 객체
	ServePopdlg = new CServePopDlg();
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

	if(nfcFlag.Compare(_T("TRUE"))==0)
	{
		TCHAR * ActiveName =_tcsrchr(ModuleName,'\\');
		_tcscpy_s(ActiveName+1, _tcslen(didbase[6])+1, didbase[6]);

		//NFC 초기화 함수
		if(initAQNafcModeul(ModuleName))
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NfcStart SUCCEEDED"));
		}
		else
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NfcStart FILED"));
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
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::initAQNafcModeul( LPCTSTR dlllib, BOOL bResetDll)
{
	if(bResetDll==TRUE )
	{
		AQDevice.Release(); bAQStart=AQErrorCode::Any_E_Resp;
	}
	else if(bAQStart==AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NFC Open State"));
		return TRUE;
	}
	bAQStart = AQDevice.initAQdeviceCmd(hWnd, dlllib, this, _T(""));

	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
// 			char versionbuff[20];
// 			int versionlen = 20;
// 			memset(&versionbuff[0], 0, 20);
// 			aqde.AQDeviceVersion((byte*)&versionbuff[0], versionlen);
// 			CString str;
// 			str.Format("버전:%s",versionbuff);
// 			SetWindowText(str);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NFC Open"));
		}
		break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
		}
		break;
	}
	return bAQStart==AQErrorCode::Any_Ok;
}
BOOL   CMainGdiDlg::CommandDataWriteSetting(UINT cmdnum)
{
	BOOL b=TRUE;
	b = CardModeTagWrite(Tagdata[cmdnum]);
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
#ifdef CONTENTLOCALSERVER
	if(Sserver)
	{
		b = CardModeTagWrite(Tagdata[cmdnum]);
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
	
	b = CardModeTagWrite(MakeTagData);
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL   CMainGdiDlg::CommandDataWriteSetting(UINT cmdnum, CString _TagString)
{
	BOOL b=FALSE;
	BOOL bExist=FALSE;

	char MakeTagData[MAX_COMMANDDATA];
	memset(MakeTagData, 0, MAX_COMMANDDATA);
	int MakeTagDatalen = 0;
	CLSIDTagMapPair clisdtag = ClsidTag.Lookup(_TagString);
	if(clisdtag)
	{
		memcpy(&MakeTagData[MakeTagDatalen], clisdtag->m_value, clisdtag->m_value.GetLength());
		MakeTagDatalen = clisdtag->m_value.GetLength();
	}
	else if(cmdnum)
	{
		memcpy(&MakeTagData[MakeTagDatalen], Tagdata[cmdnum], Tagdata[cmdnum].GetLength());
		MakeTagDatalen = Tagdata[cmdnum].GetLength();
	}
	if(_TagString.GetLength() > 0)
	{
		memcpy(&MakeTagData[MakeTagDatalen], _TagString, _TagString.GetLength());
		MakeTagDatalen += _TagString.GetLength();
	}
	//Call back Function Setting
	b = CardModeTagWrite(MakeTagData);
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
					//사운드
					GASound::SoundPlay(UIRoot+_T("\\")+TaggingToken[1]);
					//sound.SetSoundPlay(UIRoot+_T("\\")+TaggingToken[1]);
				}
				else if(HtmlDlg.Lookup(strTabActive))
				{
					CTypeChangHelp::stringtoUINT(TaggingToken[1], CompletSet);
					if(TaggingToken[0].Compare(_T("00")))	
					{
						HtmlDlg[strTabActive]->CallJSripte(TaggingToken[0], P2PTagString);
						P2PTagString=_T("");
					}
					//완료 메시지 수신 시 진행 상태 호출
// 					if(CompletSet)
// 					{
// 						PostMessage(hWnd, WM_HTMLTAGRESETMESSAGE, CompletSet, NULL);
// 					}
				}
			}
		}break;
	case AQDCMSG_NFCOPENFAILE:
		{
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
	case WM_HTMLTAGWRITEMESSAGE:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("html send WM_HTMLTAGWRITEMESSAGE"));
			HtmlTagWriteEventMsg(wParam, lParam);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("WM_HTMLTAGWRITEMESSAGE out"));
		}break;
	case WM_P2PCOMPLETMESSAGE:
		{
			P2PCompletEventMsg(wParam, lParam);
		}break;
	case WM_HTMLTAGRESETMESSAGE:
		{
			HtmlTagResetMsg(wParam, lParam);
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
	case WM_COPYDATAMSG:
		{
			CopyDataMessage(wParam, lParam);
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainGdiDlg::CopyDataMessage(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case AgentMessage::Revice_0:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			UINT len=0;

			byte* data = (byte*)lParam;
			if(data)
			{
				memcpy(&len, &data[0], 4);
				memcpy(&vc_b[0], &data[4], len);
				delete[] data;
				CString str = CTypeChangHelp::byteToHexbyteValueSpace(vc_b, len);
			}

		}break;
	case AgentMessage::Revice_1:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			UINT len=0;

			byte* data = (byte*)lParam;
			if(data)
			{
				memcpy(&len, &data[0], 4);
				memcpy(&vc_b[0], &data[4], len);
				delete[] data;
				CString str = CTypeChangHelp::byteToHexbyteValueSpace(vc_b, len);
			}
		}break;
	case AgentMessage::Revice_2:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			UINT len=0;

			byte* data = (byte*)lParam;
			if(data)
			{
				memcpy(&len, &data[0], 4);
				memcpy(&vc_b[0], &data[4], len);
				delete[] data;
				//CString str = CTypeChangHelp::byteToHexbyteValueSpace(vc_b, len);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("=== agent html page call =================> "));
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write((char*)vc_b);
			}
			if(HtmlDlg.Lookup(strTabActive))
			{		
				HtmlDlg[strTabActive]->CallWebPage((char*)vc_b);
			}
		}break;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::HtmlTagWriteEventMsg(WPARAM wParam, LPARAM lParam)
{
	if(HtmlDlg.Lookup(strTabActive))
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(HtmlDlg[strTabActive]->HtmlActivePageName());
	}
	CString str = (LPTSTR)lParam;
	if(CDebugDlg::Obj) CDebugDlg::Obj->Write(str);
	if(UIevent.IsEmpty()) return;
	CString Eventdt;
	if(UIevent.Lookup(wParam, Eventdt))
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
				CTypeChangHelp::Tokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				if(CommandDataWriteSetting(Tagid, str))
				{
					TaggingId = Tagid;
					if(HtmlDlg.Lookup(strTabActive))
					{	 
						if(TagToken[1].Compare(_T("00")))	
						{
							HtmlDlg[strTabActive]->CallJSripte(TagToken[1]);
						}
					}
				}
			}break;
		case 2:
			{
				UINT Tagid=0;
				UINT delaytime=0;
				vector<CString> TagToken;
				CTypeChangHelp::Tokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				CTypeChangHelp::stringtoUINT(TagToken[1], delaytime);
				if(P2PServerMode())
				{
					TaggingId = wParam;
					if(TagToken[1].Compare(_T("00")))	
					{
						HtmlDlg[strTabActive]->CallJSripte(TagToken[2]);
					}
				}
			}break;
		case 3:
			{
				UINT Tagid=0;
				UINT delaytime=0;
				vector<CString> TagToken;
				CTypeChangHelp::Tokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				CTypeChangHelp::stringtoUINT(TagToken[1], delaytime);
				if(ReaderModeAtypeMode())
				{
					TaggingId = wParam;
					if(TagToken[1].Compare(_T("00")))	
					{
						HtmlDlg[strTabActive]->CallJSripte(TagToken[2]);
					}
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
void CMainGdiDlg::P2PCompletEventMsg(WPARAM wParam, LPARAM lParam)
{
	if(HtmlDlg.Lookup(strTabActive))
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(HtmlDlg[strTabActive]->HtmlActivePageName());
	}
	if(UIevent.IsEmpty()) return;
	CString Eventdt;
	if(UIevent.Lookup(wParam, Eventdt))
	{
		UINT EventType=0;
		vector<CString> eventToken;
		CTypeChangHelp::FirstTokenize(Eventdt.GetBuffer(0), eventToken);
		CTypeChangHelp::stringtoUINT(eventToken[0], EventType);
		switch (EventType)
		{
		case 2:
			{
				UINT Tagid=0;
				UINT delaytime=0;
				vector<CString> TagToken;
				CTypeChangHelp::Tokenize(eventToken[1].GetBuffer(0), TagToken);
				CTypeChangHelp::stringtoUINT(TagToken[0], Tagid);
				CTypeChangHelp::stringtoUINT(TagToken[1], delaytime);
				if(P2PServerDelayMode(delaytime))
				{
					TaggingId = HtmlDlg[strTabActive]->HtmlActivePageid();
					if(TagToken[1].Compare(_T("00")))	
					{
						HtmlDlg[strTabActive]->CallJSripte(TagToken[2]);
					}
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
void CMainGdiDlg::HtmlTagResetMsg(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case 4:
		{
			//Card Mode로 가기
			//테그를 읽어가지 못하게 하기 위해서
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("html message PollingStop"));
			AQErrorCode::Enum error = AQDevice.AQNfcDelayPollingStop(GeneralEventFunc, 0);

		}break;
	case 5:
		{
			//Card Mode로 가기
			//테그를 읽어가지 못하게 하기 위해서
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("device event message PollingStop"));
			AQErrorCode::Enum error = AQDevice.AQNfcDelayPollingStop(GeneralEventFunc, 0);
		}break;
	case 6:
		{
			//Server Mode 재 세팅
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("delay p2pserver call"));
			UINT htmlid = HtmlDlg[strTabActive]->HtmlActivePageid();
			PostMessage(hWnd, WM_P2PCOMPLETMESSAGE, htmlid,(LPARAM) NULL);
			
		}break;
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
	CommandDataWriteSetting(wParam);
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
			AQDevice.PollingStop();
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeA)==AQErrorCode::Any_Ok)
			{
			}
		}break;
	case 1:
		{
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
			AQDevice.PollingStop();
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
//|
//|
//---------------------------------------------------------------
void CMainGdiDlg::LoadCLSIDTagData(vecFileStreamString clsidLoadData)
{
	for (int i = 0; i < (int)clsidLoadData.size(); i++)
	{
		vector<CString> tokens;
		CTypeChangHelp::FirstTokenize(clsidLoadData[i].GetBuffer(0), tokens);
		ClsidTag[tokens[0]]=tokens[1];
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
DWORD WINAPI CMainGdiDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CMainGdiDlg::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case AQEventCardKind::FieldOn:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FieldOn(RF detect)"));
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("CardDeactivated"));
		}break;
	case AQEventCardKind::CardActivated:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("CardActivated"));
		}break;
	case AQEventCardKind::FieldOff:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FieldOff(RF Lost)"));
			if(CompletSet)
			{
				PostMessage(hWnd, WM_HTMLTAGRESETMESSAGE, CompletSet, NULL);
				CompletSet=0;
			}
		}break;
	case AQEventCardKind::Transaction:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Transaction(data transfer)"));
			PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
		}break;
	case AQEventCardKind::LicenseError:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("LicenseError"));
		}break;
	case AQEventCardKind::DelayConnectSuccess:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DelayConnectSuccess"));
		}break;
	case AQEventCardKind::DelayConnectFailed:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DelayConnectFailed"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::GeneralEventFunc(LPVOID lpThreadParameter, GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->GeneralEventMessage(kind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CMainGdiDlg::GeneralEventMessage(GeneralEventKind::Enum kind, byte* eventdata, int eventdatalen)
{
	switch(kind)
	{
	case GeneralEventKind::PollingStopMsg:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("PollingStopMsg"));
			if(eventdatalen > 0)
			{
				AQErrorCode::Enum error = (AQErrorCode::Enum)eventdata[0];
				switch(error)
				{
				case AQErrorCode::Any_Ok:
					{
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("PollingStop Success"));
					}break;
				default:
					{
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("PollingStop Failed"));
					}break;
				}
			}

		}break;
	}
	return 0;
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
byte starcard1[] = {0x00, 0xA4, 0x04, 0x00, 0x07, 0xD2, 0x76, 0x00, 0x00, 0x85, 0x01, 0x01};
byte starcard2[] = {0x00, 0xA4, 0x00, 0x0C, 0x02, 0xE1, 0x04};
byte starcard3[] = {0x00, 0xB0, 0x00, 0x00, 0x02};
byte starcard4[] = {0x00, 0xB0, 0x00, 0x00};
DWORD  CMainGdiDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	AQErrorCode::Enum error;
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("TargetDiscovered(Taget detect)"));

			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("TypeA"));
					byte RespData[MAX_COMMANDDATA];
					int  RespDatalen=MAX_COMMANDDATA;

					AQDevice.NfcApduCommand(starcard1, 12, RespData, RespDatalen);
					CString str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(str9000);
					if(str9000.Right(4).Compare(_T("9000"))==0)
					{
						AQDevice.NfcApduCommand(starcard2, 7, RespData, RespDatalen);
						str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(str9000);
						if(str9000.Right(4).Compare(_T("9000"))==0)
						{
							AQDevice.NfcApduCommand(starcard3, 5, RespData, RespDatalen);
							str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
							if(CDebugDlg::Obj) CDebugDlg::Obj->Write(str9000);
							if(str9000.Right(4).Compare(_T("9000"))==0)
							{
								byte CommandData[MAX_COMMANDDATA]={0,};
								int  CommandDatalen=4;
								memcpy(&CommandData[0], &starcard4[0], 4);
								int lenless = RespData[1];
								CommandData[CommandDatalen++]= RespData[1]+2;
								AQDevice.NfcApduCommand(CommandData, CommandDatalen, RespData, RespDatalen);
								str9000 = CTypeChangHelp::byteToHexbyteValue(RespData, RespDatalen);
								if(CDebugDlg::Obj) CDebugDlg::Obj->Write(str9000);
								if(str9000.Right(4).Compare(_T("9000"))==0)
								{
									int pos = 2;
									while (TRUE)
									{
										int temppos = 0;
										byte ParserTemp11[MAX_COMMANDDATA];
										int ParserTemp11len=MAX_COMMANDDATA;
										AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
										if(er == AQErrorCode::Any_Ok)
										{
											CString nfcdata((TCHAR*)ParserTemp11, ParserTemp11len);
											if(nfcdata.Left(7).Compare(_T("http://"))==0)
											{
												if(CDebugDlg::Obj) CDebugDlg::Obj->Write(nfcdata);
												P2PTagString=nfcdata;
											}
											if(CDebugDlg::Obj) CDebugDlg::Obj->Write(nfcdata);
											lenless -= temppos;
											pos += temppos;
											if(lenless<=0)
											{
												break;
											}
										}
										else
										{
											if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not Ndef Format Data!!"));
											break;
										}
									}
									//완료 메시지 호출
									PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
								}
							}
						}
					}
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("MifareEtcTag"));

					// 받은 데이터 길이
					byte RespData[MAX_COMMANDDATA];
					//받은 데이터 길이
					int Resplen=MAX_COMMANDDATA;
					memset(&RespData[0], NULL, MAX_COMMANDDATA);
					int datapos = 0;
					error = AQDevice.MIFARERead(0, 4, &RespData[datapos], Resplen);
					if(error!=AQErrorCode::Any_Ok)
					{
						break;
					}
					if(RespData[0] == 0x03)
					{
						datapos+=Resplen;
						int readlen = RespData[1]+3;
						for (int i = 8; ; i+=4)
						{
							error = AQDevice.MIFARERead(0, i, &RespData[datapos], Resplen);
							if(error!=AQErrorCode::Any_Ok)
							{
								break;
							}
							datapos+=Resplen;
							if(datapos > readlen)
								break;
						}
						//타입 카드 Read 했을 경우
						int lenless = RespData[1];
						int pos = 2;
						while (TRUE)
						{
							int temppos = 0;
							byte ParserTemp11[MAX_COMMANDDATA];
							int ParserTemp11len=MAX_COMMANDDATA;
							AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
							if(er == AQErrorCode::Any_Ok)
							{
								CString nfcdata((TCHAR*)ParserTemp11, ParserTemp11len);
								if(CDebugDlg::Obj) CDebugDlg::Obj->Write(nfcdata);
								lenless -= temppos;
								pos += temppos;
								if(lenless<=0)
								{
									break;
								}
							}
							else
							{
								if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not Ndef Format Data!!"));
								break;
							}
						}
					}
					else
					{
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not Mifare Format!!"));
					}
				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Mifare1k4k"));
				}break;
			case ReaderModeDiscovered::TypeB:
				{
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("TypeB"));
				}break;
			case ReaderModeDiscovered::Felica:
				{
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Felica"));
				}break;
			case ReaderModeDiscovered::JewelTopaz:
				{
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("JewelTopaz"));
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("JewelTopaz"));
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("TargetEventLost(Taget Lost)"));
			PostMessage(hWnd, WM_HTMLTAGRESETMESSAGE, 5, NULL);
		}break;
	case AQEventReaderKind::DelayConnectSuccess:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DelayConnectSuccess"));
		}break;
	case AQEventReaderKind::DelayConnectFailed:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DelayConnectFailed"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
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
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NfcActivated"));
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NfcDeactivated"));
		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NfcReciveData"));
		}break;
	case AQEventP2PKind::NfcNppData:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("NfcNppData(Data Recive)"));

			if(eventdatalen>=4)
			{
				byte bklen[4];
				// 받은 데이터 길이
				byte RespData[MAX_COMMANDDATA];
				//받은 데이터 길이
				int Resplen=MAX_COMMANDDATA;
				memset(&RespData[0], NULL, MAX_COMMANDDATA);

				//P2P Server 수신 데이터 길이
				bklen[3] =  eventdata[0];
				bklen[2] =  eventdata[1];
				bklen[1] =  eventdata[2];
				bklen[0] =  eventdata[3];
				//Ndef data 길이
				memcpy(&Resplen, bklen, 4);
				//길이 data를 뺀 ndef data 복사
				memcpy(&RespData[0], &eventdata[4], Resplen);
				CString strvalue;
				strvalue.Format(_T("받은Hex Data : %s"), CTypeChangHelp::Changbytetohex(&RespData[0], Resplen));
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strvalue);
				//남은 길이
				int lenless = Resplen;
				int pos = 0;
				BOOL bP2pStr=TRUE;
				while (TRUE)
				{
					int temppos = 0;
					byte ParserTemp11[MAX_COMMANDDATA];
					int ParserTemp11len=MAX_COMMANDDATA;
					AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
					if(er == AQErrorCode::Any_Ok)
					{
						CString nfcdata((TCHAR*)ParserTemp11, ParserTemp11len);
						if(bP2pStr)
						{
							P2PTagString = nfcdata;
						}
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(nfcdata);
						lenless -= temppos;
						pos += temppos;
						if(lenless<=0)
						{
							break;
						}
					}
					else
					{
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not Ndef Format Data!!"));
						break;
					}
				}
				//완료 메시지 호출
				PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
			}
		}break;
	case AQEventP2PKind::Llcp_Activated:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Llcp_Activated(Taget detect)"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Llcp_DeActivated(Taget Lost)"));
			PostMessage(hWnd, WM_HTMLTAGRESETMESSAGE, 5, NULL);
		}break;
	case AQEventP2PKind::DelayConnectSuccess:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DelayConnectSuccess"));
		}break;
	case AQEventP2PKind::DelayConnectFailed:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DelayConnectFailed"));
		}break;
	}
	return 0;
}
DWORD WINAPI CMainGdiDlg::FirmwareUpdateEventFunc(LPVOID lpThreadParameter, FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->FirmwareUpdateEventMessage(updatekind, eventdata, eventdatalen);
}
DWORD  CMainGdiDlg::FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen)
{
	switch(updatekind)
	{
	case FirmUpdateEventKind::FirmUpate_Start:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FirmUpate_Start"));
		}break;
	case FirmUpdateEventKind::FirmUpate_Run:
		{
			CString str;
			str.Format(_T("FirmUpate_Run : %s"), (char*) eventdata);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(str);
		}break;
	case FirmUpdateEventKind::FirmUpate_Stop:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FirmUpate_Stop"));
		}break;
	case FirmUpdateEventKind::FirmUpate_BinFileLoad:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FirmUpate_BinFileLoad"));
		}break;
	case FirmUpdateEventKind::FirmUpate_Success:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FirmUpate_Success"));
		}break;
	case FirmUpdateEventKind::FirmUpate_FileSizeZero:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FirmUpate_FileSizeZero"));
		}break;
	case FirmUpdateEventKind::FirmUpate_UpdateComplet:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FirmUpate_UpdateComplet"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::CardModeTagWrite(CString strMsg)
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	if(strMsg.GetLength()>0)
	{
		//Call back Function Setting
		AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataCardWrite((char*)strMsg.GetBuffer(0), MAX_COMMANDDATA, CardEventFunc, AQPollingCardType::Card_Hostcard);
		switch(ErrCheck)
		{
		case AQErrorCode::Any_Ok:
			{
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("===========Card Mode===================="));
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Card Mode Ok && Data Write 성공"));
				CString writeTag;
				writeTag.Format(_T("Tag : %s"),strMsg);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(writeTag);
				b=TRUE;
			}break;
		case AQErrorCode::Any_E_FWUpdateReady:
			{
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
			}
			break;
		case AQErrorCode::Any_E_Resp:
			{
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
			}
			break;
		}
	}
	return b;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::P2PClientModeTagWrite(CString strMsg)
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	if(strMsg.GetLength()>0)
	{
		//Call back Function Setting
		AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataP2PWrite((char*)strMsg.GetBuffer(0), MAX_COMMANDDATA, P2pEventFunc,AQPollingP2PType::P2P_All);
		switch(ErrCheck)
		{
		case AQErrorCode::Any_Ok:
			{
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("P2P Client Mode Data Write 성공"));
				b = TRUE;
			}break;
		case AQErrorCode::Any_E_FWUpdateReady:
			{
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
			}
			break;
		case AQErrorCode::Any_E_Resp:
			{
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
			}
			break;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::P2PServerMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.AQDeviceNFCDataP2PServer(P2pEventFunc,AQPollingP2PType::P2P_All);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("P2p Server Ok"));
			b = TRUE;
		}break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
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
BOOL CMainGdiDlg::P2PServerDelayMode(int tm)
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.AQNfcDelayP2PServer(P2pEventFunc,AQPollingP2PType::P2P_All, tm);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Delay P2p Server Call OK"));
			b = TRUE;
		}break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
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
BOOL CMainGdiDlg::ReaderModeAtypeMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_TypeA);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Reader Mode Atype Start Ok"));
			b = TRUE;
		}break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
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
BOOL CMainGdiDlg::ReaderModeBtypeMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_TypeB);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Reader Mode Btype Start Ok"));
			b = TRUE;
		}break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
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
BOOL CMainGdiDlg::ReaderModeFelicaMode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_Felica212|
		AQPollingReaderType::Reader_Felica424);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Reader Mode Felica Start Ok"));
			b = TRUE;
		}break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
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
BOOL CMainGdiDlg::ReaderModeISO15693Mode()
{
	BOOL b = FALSE;
	if(bAQStart!=AQErrorCode::Any_Ok)
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Not NFC"));
		return b;
	}
	//Call back Function Setting
	AQErrorCode::Enum ErrCheck = AQDevice.SetNFCReaderMode(ReaderEventFunc,
		AQPollingReaderType::Reader_Iso15693);
	switch(ErrCheck)
	{
	case AQErrorCode::Any_Ok:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Reader Mode ISO15693 Start Ok"));
			b = TRUE;
		}break;
	case AQErrorCode::Any_E_FWUpdateReady:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("FWUpdate Ready"));
		}
		break;
	case AQErrorCode::Any_E_Resp:
		{
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("Resp Error"));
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
void CMainGdiDlg::AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag)
{

	HWND tohwnd=FindWindow(NULL, win);
	if(tohwnd)
	{
		ATOM Atom = GlobalAddAtom(senddata);
		::SendMessage(tohwnd, WM_IPCATOM, MAKEWPARAM(Atom, flag), 0);
	}
}