#include "stdAfx.h"
//#include <wmp.h>
#include "../Explorer/\ExplorerDlg.h"
#include "../OutputDebug/OutputDebug.h"
#include "../ServeTabDlg/ServeTabDlg.h"
#include "../ServeManuDlg/ServeManuDlg.h"
#include "../ServePopDlg/ServePopDlg.h"
#include "../ServeXmlDlg/ServeXmlDlg.h"
#include "../TagCompleteDlg/TagCompleteDlg.h"
#include "../ServeAlphaDlg/ServeAlphaDlg.h"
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

CAtlmapNfcData commanddata;
QRCodeString QRValue;

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
hWnd(NULL),
//pBrowser(NULL),
MediaTagId(0),
TagCompDlg(NULL),
writetype(NFCWrite_None),
ServePopdlg(NULL),
MediaPlay(NULL)
//AlphaDlg(NULL),
//AlphaDlgActiveTime(20)
,AQDeviceInitCount(0)
,nfcFlag(_T("TRUE"))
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
			delete manuptr->m_value;
		}
		//리스트에서 모두 삭제
		ManuDlg.RemoveAll();
	}
	if(XmlDlg.IsEmpty()==FALSE)
	{
		POSITION pos = XmlDlg.GetStartPosition();
		while (pos)
		{
			XmlDlgMapPair xmlptr = NULL;
			xmlptr = XmlDlg.GetNext(pos);
			delete xmlptr->m_value;
		}
		//리스트에서 모두 삭제
		XmlDlg.RemoveAll();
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
	if(TagCompDlg)
	{
		delete TagCompDlg; TagCompDlg=NULL;
	}
// 	if(videochange.IsWindow())
// 	{
// 		videochange.DestroyWindow();
// 	}
	if(MediaPlay)
	{
		delete MediaPlay;MediaPlay=NULL;
	}
// 	if(AlphaDlg)
// 		delete AlphaDlg;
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
	if(XmlDlg.IsEmpty()==FALSE)
	{
		POSITION pos = XmlDlg.GetStartPosition();
		while (pos)
		{
			XmlDlgMapPair xmlptr = NULL;
			xmlptr = XmlDlg.GetNext(pos);
			if(xmlptr->m_value)
				xmlptr->m_value->DrawAnimation();
		}
	}
	if(TabDlg[strTabActive])
		TabDlg[strTabActive]->DrawAnimation();

// 	if(AlphaDlg!=NULL && --AlphaDlgActiveTime < 0)
// 	{
// 		AlphaDlg->ShowWindow(SW_SHOW);
// 	}
}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------
void CMainGdiDlg::initDlg(HWND _hWnd)
{
// 	COleDateTime dateTime;
// 	dateTime = COleDateTime::GetCurrentTime();
// 	CString strtime;
// 	strtime.Format(_T("MainDlg1:%02d분%02d초\r\n"), dateTime.GetMinute(), dateTime.GetSecond());
// 	GAFileStream::CreateWriteFile(_T("DTimeck.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
//	//ftp 초기화
//	ftpdw.init();
// 	CSoundPlay sound;
// 	sound.Open(_T("TaDa_back.WAV"));
// 	sound.Play();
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

	CRect parentRect;
	GetWindowRect(_hWnd, &parentRect);

// 	pBrowser = new CWTLIExplorer();//(this->m_hWnd);
// 	if(pBrowser!=NULL)
// 	{
// 		if (::IsWindow(pBrowser->Create(_hWnd, CRect(parentRect.left,826+530+10, parentRect.right,parentRect.bottom), _T("about:blank"), WS_CHILD|WS_VISIBLE|WS_BORDER|WS_HSCROLL|WS_VSCROLL)))
// 		{
// 			CComVariant vNull;
// 			CComVariant vUrl(NOTICURL);
// 			(*pBrowser)->Navigate2(&vUrl, &vNull, &vNull, &vNull, &vNull);
// 		}
// 	}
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
// 		//영상 체인지 버튼 생성
// 		//videochange.Create(_hWnd, CRect(20, 10, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_TEMP);
// 		//videochange.initRgnSuperButton(IDB_NEXTBTN1, IDB_BTNMASK_4);
// 
// // 		AlphaDlg=new CServeAlphaDlg();
// // 		AlphaDlg->initDlg(_T("AlphaDlg"));
// // 		AlphaDlg->Create(hWnd);
/**************************UI XML 파싱 구성*************************************************/
	if(UIRootInfo[4].Compare(_T("00"))!=0)
	{
		dlgtoken.clear();
		CTypeChangHelp::Tokenize(UIRootInfo[4].GetBuffer(0), dlgtoken);
		for (int i=0; i < (int)dlgtoken.size(); i++)
		{
			CServeXmlDlg* ServeXmldlg;
			ServeXmldlg = new CServeXmlDlg();
			ServeXmldlg->initDlg(dlgtoken[i].GetBuffer(0));
			ServeXmldlg->Create(hWnd);
			ServeXmldlg->ShowWindow(SW_SHOW);
			XmlDlg[dlgtoken[i]]=ServeXmldlg;
		}
	}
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
	//Tag download complete
	TagCompDlg = new CTagCompleteDlg();
	TagCompDlg->initDlg(didbase[4]);
	TagCompDlg->Create(hWnd);
	TagCompDlg->ShowWindow(SW_HIDE);

/************************ Media 파일 directory****************************************************/
	TCHAR* MediaDir = _tcsrchr(&ModuleName[0], '\\');
	_tcscpy_s(MediaDir+1, _tcslen(didbase[1])+1, didbase[1]);
	MediaDirectory=ModuleName;

	MediaPlay = new CDShowPlay1();
	if(MediaPlay->initDShow(ModuleName, hWnd)==FALSE)
	{
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		PostMessage(hWnd, WM_COMMAND, wparam, 0);
		return;
	}
/************************ wav 파일 ****************************************************/
	Tagdownwav = UIRoot+_T("\\")+ didbase[5];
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
			AQErrorCode ErrorCode = aqde.initDevice((LPVOID) this, ReaderEventFunc, P2pEventFunc, CardEventFunc);
			switch(ErrorCode)
			{
			case Any_Ok:
				{
					//초기 카드 모드 스타트
					aqde.SetFirstNFCCardModeSetting(Card_Hostcard);
					//NDEFWrite 함수 타입 세팅
					writetype=NFCWrite_NdefDataWrite;
					//
					CommandDataWriteSetting(MediaTagId);
					//초기 리더 모드 스타트
					//aqde.SetFirstNFCReaderModeSetting(CAQCmdFormat::Reader_TypeA);
					//초기 피투피 모드 스타트
					//aqde.SetFirstNFCP2PModeSetting(CAQCmdFormat::P2P_106Kpassive);
					DebugEditCall(_T("NFC Open"));
				}
				break;
			case Any_E_NotNfcOpen:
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
			case Any_E_NotSerialPort:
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
			case Any_E_NotLoadLib:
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
	BOOL b=FALSE;
	BOOL bError=FALSE;
	byte sendbuffer[MAX_COMMANDDATA];
	UINT sendlen=MAX_COMMANDDATA;
	//저장소에서 데이터 가져온다(NDEF 포맷 데이터 형식으로)
	sendlen = commanddata.GetNdefData(cmdnum, &sendbuffer[0], sendlen);
	if(sendlen>0)
	{
		if(nfcFlag.Compare(_T("TRUE"))==0)
		{
			CString dt = CTypeChangHelp::byteToHexbyteValue(sendbuffer, sendlen);
			//DebugEditCall(dt.GetBuffer(0));
			switch(writetype)
			{
			case NFCWrite_NdefDataWrite:
				{
					if(aqde.NDEFDataWrite(&sendbuffer[0], sendlen)==Any_Ok)
					{
						bError=FALSE;
					}
				}break;
			case NFCWrite_NppClient:
				{
					if(aqde.NPPClient(&sendbuffer[0], sendlen)==Any_Ok)
					{
						bError=FALSE;
					}
				}break;
			}
			if(bError)
			{
				//전체 디바이스 Rest
				if(aqde.ModeReset_init())
				{
				}
			}
		}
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
BOOL CMainGdiDlg::NfcAqDeviceMessage(WPARAM wParam)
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
			GASound::SoundPlay(Tagdownwav);
			TagCompDlg->DlgShow(SW_SHOW);
		}break;
	case AQDCMSG_NFCOPENFAILE:
		{
			BOOL bAQDeviceFalse = FALSE;
			//전체 디바이스 Rest
			if(aqde.ModeReset_init())
			{
				//초기 카드 모드 스타트
				aqde.SetFirstNFCCardModeSetting(Card_Hostcard);
				//NDEFWrite 함수 타입 세팅
				writetype=NFCWrite_NdefDataWrite;
				//
				CommandDataWriteSetting(MediaTagId);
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
					//MessageBox(NULL, SpyAtomData, _T("ok"), MB_OK);
					AtomSendMessage(SpyAtomData, _T("NFC NotNfcOpen"), 1);
				}				
				if( ServePopdlg->isActive()==FALSE)
				{
// 					ServePopdlg->initDlg(_T("Pop\\Pop_Item_nfcerror.png,0,0,0,0,944,0,Pop\\Pop_Item_nfcerrorx.png"));
// 					ServePopdlg->DoModal(hWnd);					
				}
			}
		}break;
	case AQDCMSG_CLOSE:
		{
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
			ServeMenuDlgMsg(wParam, lParam);
		}break;
	case WM_MEDIAMESSAGE:
		{
			MediaDlgMsg(wParam, lParam);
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
					ServePopdlg->initDlg(TagToken[1]);
					ServePopdlg->DoModal(hWnd);
					CommandDataWriteSetting(MediaTagId);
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
					ServePopdlg->initDlg(TagToken[1]);
					ServePopdlg->DoModal(hWnd);
					CommandDataWriteSetting(MediaTagId);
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
	CNfcUriRecord st;
	for (int i = 0; i < (int)CmdLoadData.size(); i++)
	{
		byte apdu[MAX_COMMANDDATA];
		int apdulen = MAX_COMMANDDATA;
		vector<CString> tokens;
		CTypeChangHelp::Tokenize(CmdLoadData[i].GetBuffer(0), tokens);
		int keyint = strtol(tokens[0], NULL, 10); 
		int lentemp = tokens[1].GetLength();
		if(tokens[1].Compare(_T("SMARPOSTER"))==0)
		{
			CNfcUriRecord::makePayloadDataUTF8Text(header_first,(byte*) _T("en"), sizeof(TCHAR)*2, (byte*)tokens[2].GetBuffer(0), sizeof(TCHAR)*tokens[2].GetLength(), apdu, apdulen);
			int midlelen = MAX_COMMANDDATA - apdulen;
			CNfcUriRecord::makePayloadData(header_middle, (byte*)tokens[3].GetBuffer(0), sizeof(TCHAR)*tokens[3].GetLength(), &apdu[apdulen], midlelen);
			apdulen+=midlelen;
			midlelen = MAX_COMMANDDATA - apdulen;

			byte Temp11[MAX_COMMANDDATA];
			int Temp11len=MAX_COMMANDDATA;
			CNfcUriRecord::makePayloadData(header_full, (byte*)tokens[4].GetBuffer(0), sizeof(TCHAR)*tokens[4].GetLength(), &Temp11[0], Temp11len);

			CNfcExternalRecord::makePayloadData(header_last, (byte*)tokens[5].GetBuffer(0), sizeof(TCHAR)*tokens[5].GetLength(), Temp11, Temp11len, &apdu[apdulen], midlelen);
			apdulen+=midlelen;
		}
		else if(tokens[1].Compare(_T("GEN"))==0)
		{
			CNfcTnfMediaType::makePayloadData(header_first, mime_application, (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), (byte*)tokens[3].GetBuffer(0), tokens[3].GetLength(), apdu, apdulen);
			int urilen = MAX_COMMANDDATA-apdulen;
			CNfcUriRecord::makePayloadData(header_last, (byte*)tokens[4].GetBuffer(0), tokens[4].GetLength(), &apdu[apdulen], urilen);
			apdulen+=urilen;
		}
		else if(tokens[1].Compare(_T("URLBASE"))==0)
		{
			CNfcUriRecord::makePayloadData(header_full, (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), apdu, apdulen);
			QRValue[keyint]=tokens[2];
		}
		commanddata.AddData(keyint, apdu, apdulen);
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
			DebugEditCall(_T("FieldOn"));
			//bCardFieldOn=TRUE;
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
		}break;
	case CardDeactivated:
		{
			DebugEditCall(_T("CardDeactivated"));
			//FieldOnTime=GetTickCount()+CARD_FILEDTIMEOUT;
		}break;
	case CardActivated:
		{
			DebugEditCall(_T("CardActivated"));
		}break;
	case FieldOff:
		{
			//DebugEditCall(_T("FieldOff"));
			//PostMessage(hWnd, WM_DEVICECMDCALLMESSAGE, CAQCmdFormat::FiledOffMsg, NULL);
		}break;
	case Transaction:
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