#include "stdAfx.h"
//#include <wmp.h>
#include "../Explorer/\ExplorerDlg.h"
#include "../CompleteDlg/CompleteDlg.h"
#include "../MelonMusic/MelonMusicPopDlg.h"
#include "../MelonMusic/MelonUrlPopDlg.h"
#include "../MelonMusic/MelonMusicDlg.h"
#include "../ContentsMall/ContentsMall.h"
#include "../ContentsMall/ContentsMallPopDlg.h"
#include "../Adverts/AdvertsDlg.h"
#include "../OutputDebug/OutputDebug.h"
#include "MainGdiDlg.h"
#define MAX_COMMANDDATA 1026
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//#define NOTICURL	_T("http://smartaq.com/")


CString file;
#define GET_HINSTANCE(hWnd)    ((HINSTANCE)::GetWindowLong((hWnd), GWL_HINSTANCE)) 

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
hWnd(NULL),
//pBrowser(NULL),
mediafilenum(0),
bMenuClick(FALSE),
melonurlpopdlg(NULL),
melonpopdlg(NULL),
mallPop(NULL),
comdlg(NULL),
cmdsettingnum(0xFF),
writetype(NFCWrite_None)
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
	mpw.DestroyWindow();
	videochange.DestroyWindow();
	//CouponDlg->DestroyWindow();
	delete MelonMusicDlg;
	//
	delete contensmall;
	//
	delete AQadvertsDlg;
	//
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
	// Rgn으로 원을 그린다
	//========================================
	//
	fontinfo.lfHeight   = 21;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfOutPrecision = OUT_DEFAULT_PRECIS;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName,sizeof(fontinfo.lfFaceName),_T("굴림체"));
	fontcolor=RGB(255,0,0);
	
	TCHAR ModuleName[MAX_PATH];
	vecFileStreamString filename;
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	TCHAR* point = _tcsrchr(&ModuleName[0], '.');
	TCHAR * txt = _T(".txt");
	_tcscpy_s(point, _tcslen(txt)+1, txt);
	GAFileStream::CreateLineReadFile(ModuleName, filename);
	//미디어 파일 1번부터
	for (int f=1; f<(int)filename.size(); f++)
	{
		mediafile.push_back(filename[f]);
	}
	CRect parentRect;
	GetWindowRect(_hWnd, &parentRect);

	//미디어 플레이어
	mpw.Create(hWnd, CRect(100, 0, parentRect.right-100, 826-200),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MOVEMEDIA_1);

	videochange.Create(_hWnd, CRect(100, 10, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_TEMP);
	videochange.initRgnSuperButton(IDB_NEXTBTN1, IDB_BTNMASK_4);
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
	//동영상 플레이
	TCHAR CurrentName[MAX_PATH];
	GetModuleFileName(0,CurrentName,sizeof(CurrentName));
	FilePath = CurrentName;
	//
	HRESULT hr = ::CoCreateInstance(WMPLib::CLSID_WindowsMediaPlayer, NULL, CLSCTX_ALL, WMPLib::IID_IWMPPlayer4, (LPVOID*)&pWMP);
	if (SUCCEEDED(hr)) {
		pWMP->put_uiMode(L"none");
		pWMP->get_controls(&pCtrl);
		pWMP->put_enableContextMenu(FALSE);
		pWMP->put_stretchToFit(TRUE);
		pWMP->put_fullScreen(FALSE);
		AtlAxAttachControl(pWMP, mpw.m_hWnd, NULL);
		//		BSTR url(L"mms://liveongame.gscdn.com/L1");
		file = ChangeExt(FilePath, mediafile[0]);

		pWMP->put_URL(file.AllocSysString());
		pWMP->get_settings(&pSetting);
		pSetting->put_volume(80);
	}
	//

	//
	melonpopdlg = new CMelonMusicPopDlg();
	//
	melonurlpopdlg = new CMelonUrlPopDlg();
	//
	mallPop = new CContentsMallPopDlg();
	//
	comdlg =  new CCompleteDlg();
	//쿠폰 리스트 창
	MelonMusicDlg = new CMelonMusicDlg();
	MelonMusicDlg->init(hWnd);
	MelonMusicDlg->Create(hWnd);
	MelonMusicDlg->ShowWindow(SW_SHOW);

	//Contents Mall
	contensmall = new CContentsMallDlg();
	contensmall->init(hWnd);
	contensmall->Create(hWnd);
	contensmall->ShowWindow(SW_SHOW);

	//AQ 베너 광고 창
	AQadvertsDlg = new CAdvertsDlg();
	AQadvertsDlg->init(hWnd);
	AQadvertsDlg->Create(hWnd);
	AQadvertsDlg->ShowWindow(SW_SHOW);

	//데이터 로드
	vecFileStreamString CmdLoadData;
	TCHAR * Cmdpoint =_tcsrchr(ModuleName,'\\');
	Cmdpoint++;
	_tcscpy_s(Cmdpoint, filename[0].GetLength()+1, filename[0].GetBuffer(0));
	GAFileStream::CreateLineReadFile(ModuleName, CmdLoadData);
	LoadCommandData(CmdLoadData);

	//char ph[MAX_PATH];
	//memset(ph,0,sizeof(ph));
	//GetModuleFileName(0,ph,MAX_PATH);
	TCHAR * dllname = _T("AQdeviceDll.dll");
	TCHAR * ActiveName =_tcsrchr(ModuleName,'\\');
	ActiveName++;
	_tcscpy_s(ActiveName, _tcslen(dllname)+1, dllname);
	if(aqde.initAQdeviceCmd(hWnd, ModuleName)==FALSE)
		DebugEditCall(_T("Load Lib 실패"));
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
			CommandDataWriteSetting(mediafilenum);
			//초기 리더 모드 스타트
			//aqde.SetFirstNFCReaderModeSetting(CAQCmdFormat::Reader_TypeA);
			//초기 피투피 모드 스타트
			//aqde.SetFirstNFCP2PModeSetting(CAQCmdFormat::P2P_106Kpassive);
			DebugEditCall(_T("NFC Open"));
		}
		break;
	case Any_E_NotNfcOpen:
		{
			DebugEditCall(_T("NFC NotNfcOpen"));
		}
		break;
	case Any_E_NotSerialPort:
		{
			DebugEditCall(_T("NFC Serial Port Open Faile"));
		}
		break;
	case Any_E_NotLoadLib:
		{
			DebugEditCall(_T("NFC Load Dll Faile"));
		}
		break;
	}
}
CString   CMainGdiDlg::ChangeExt(CString sPathName, CString sNewExt, char find)
{
	int            nPos;
	CString         sResult;
	nPos= sPathName.ReverseFind(find);
	if(nPos==-1)                        // .을 찾을 수 없다..
		sResult = sPathName +find+sNewExt;
	else
		sResult = sPathName.Left(nPos)+find+sNewExt;
	return sResult;
}
BOOL   CMainGdiDlg::CommandDataWriteSetting(UINT cmdnum)
{
	BOOL b=FALSE;
	if(cmdsettingnum!=cmdnum)
	{
		BOOL bError=FALSE;
		byte sendbuffer[MAX_COMMANDDATA];
		UINT sendlen=MAX_COMMANDDATA;
		//저장소에서 데이터 가져온다(NDEF 포맷 데이터 형식으로)
		sendlen = commanddata.GetNdefData(cmdnum, &sendbuffer[0], sendlen);
		cmdsettingnum=cmdnum;
		if(sendlen>0)
		{
			CString dt = CTypeChangHelp::byteToHexbyteValue(sendbuffer, sendlen);
			DebugEditCall(dt.GetBuffer(0));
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
				aqde.ModeReset_init();
			}
			b=TRUE;
		}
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
	CPaintDC dc(hWnd);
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
			mediafilenum++;
			mediafilenum%=(int)mediafile.size();
			file = ChangeExt(FilePath, mediafile[mediafilenum]);
			pWMP->put_URL(file.AllocSysString());
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::MediaPlayTimer(UINT_PTR nIDEvent)
{
	BOOL b=FALSE;
	switch(nIDEvent)
	{
	case MAINCLOSE_DELAYTIME:
		{
			b=true;
			WMPLib::WMPPlayState state;
			pWMP->get_playState(&state);
			if(state==WMPLib::wmppsStopped)
			{
				mediafilenum++;
				mediafilenum%=(int)mediafile.size();
				file = ChangeExt(FilePath, mediafile[mediafilenum]);
				pWMP->put_URL(file.AllocSysString());
			}
			else if(state==WMPLib::wmppsPlaying)
			{
				if(bMenuClick==FALSE)
				{
					CommandDataWriteSetting(mediafilenum);
				}
			}
 		}
		break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|CouponClick Msg
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::CouponClickMessage(WPARAM wParam, LPARAM lParam)
{
	if(bMenuClick==TRUE)
	{
		return TRUE;
	}
	BOOL b=FALSE;
	switch(wParam)
	{
	case IDC_MELONBTN_1:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_1);

			melonpopdlg->init(IDB_MELONBIG01, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_MELONBTN_2:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_2);

			melonpopdlg->init(IDB_MELONBIG02, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_3:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_3);

			melonpopdlg->init(IDB_MELONBIG03, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_4:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_4);

			melonpopdlg->init(IDB_MELONBIG04, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_5:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_5);

			melonpopdlg->init(IDB_MELONBIG05, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_6:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_6);

			melonpopdlg->init(IDB_MELONBIG06, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;					
		}break;
	case IDC_MELONBTN_7:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_7);

			melonpopdlg->init(IDB_MELONBIG07, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_8:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_8);

			melonpopdlg->init(IDB_MELONBIG08, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_9:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_9);

			melonpopdlg->init(IDB_MELONBIG09, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_10:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_10);

			melonpopdlg->init(IDB_MELONBIG10, IDR_GIF_02);
			melonpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_MELONBTN_11:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_MELONBTN_11);

			melonurlpopdlg->init(IDB_MELONBIG10, IDR_GIF_02);
			melonurlpopdlg->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;

		}break;
	case IDC_CONTENTSBUT_1:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_CONTENTSBUT_1);

			mallPop->init(IDB_CONTENTSBIG01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_CONTENTSBUT_2:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_CONTENTSBUT_2);

			mallPop->init(IDB_CONTENTSBIG02, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_CONTENTSBUT_3:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_CONTENTSBUT_3);

			mallPop->init(IDB_CONTENTSBIG01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_CONTENTSBUT_4:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_CONTENTSBUT_4);

			mallPop->init(IDB_CONTENTSBIG01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_SUPERSTATIC_01:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_SUPERSTATIC_01);

			mallPop->init(IDB_CONTENTSSTATICIMAGEBIG_01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_SUPERSTATIC_02:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_SUPERSTATIC_02);

			mallPop->init(IDB_CONTENTSSTATICIMAGEBIG_01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_SUPERSTATIC_03:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_SUPERSTATIC_03);

			mallPop->init(IDB_CONTENTSSTATICIMAGEBIG_01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_SUPERSTATIC_04:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_SUPERSTATIC_04);

			mallPop->init(IDB_CONTENTSSTATICIMAGEBIG_01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_SUPERSTATIC_05:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_SUPERSTATIC_05);

			mallPop->init(IDB_CONTENTSSTATICIMAGEBIG_01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_SUPERSTATIC_06:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_SUPERSTATIC_06);

			mallPop->init(IDB_CONTENTSSTATICIMAGEBIG_01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	case IDC_SUPERSTATIC_07:
		{
			bMenuClick=TRUE;
			CommandDataWriteSetting(IDC_SUPERSTATIC_07);

			mallPop->init(IDB_CONTENTSSTATICIMAGEBIG_01, IDR_GIF_02);
			mallPop->DoModal(hWnd);
			bMenuClick=FALSE;
			CommandDataWriteSetting(mediafilenum);
			b=TRUE;
		}break;
	}
	return b;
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
			if(bMenuClick=TRUE)
			{
				melonpopdlg->DlgClose(); 
				melonurlpopdlg->DlgClose(); 
				mallPop->DlgClose(); bMenuClick=FALSE;
			}
			//사운드
			GASound::SoundPlay(_T("TaDa.WAV"));
			//PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLETDLG, NULL);
			if(comdlg->GetClose())
			{
				comdlg->init(IDB_COMPLET);
				comdlg->DoModal(hWnd);
			}
		}break;
	case AQDCMSG_COMPLETDLG:
		{
			if(comdlg->GetClose())
			{
				comdlg->init(IDB_COMPLET);
				comdlg->DoModal(hWnd);
			}
		}break;
	}
	return b;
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
		if(tokens[1].Compare(_T("HEX"))==0)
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
		else
		{
			CNfcTnfMediaType::makePayloadData(header_first, mime_application, (byte*)tokens[1].GetBuffer(0), tokens[1].GetLength(), (byte*)tokens[2].GetBuffer(0), tokens[2].GetLength(), apdu, apdulen);
			int urilen = MAX_COMMANDDATA-apdulen;
			CNfcUriRecord::makePayloadData(header_last, (byte*)tokens[3].GetBuffer(0), tokens[3].GetLength(), &apdu[apdulen], urilen);
			apdulen+=urilen;
		}
		commanddata.AddData(keyint, apdu, apdulen);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
// void CMainGdiDlg::LoadCommandData()
// {
// 	CNfcUriRecord st;
// 	byte apdu[MAX_COMMANDDATA];
// 	int apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000032", apdu, apdulen);
// 	int urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(0, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000044", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(1, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000055", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(2, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000022", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(3, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000004", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(4, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000052", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(5, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000034", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(6, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	CouponRecord::makePayloadData("sid=1:bid=00000000000000000035", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=com.qnsolv.nfc.md", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(7, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	ContentsMallRecord::makePayloadData("music:http://www.youtube.com/watch?v=9e5UHSc6u0M", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(8, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	ContentsMallRecord::makePayloadData("music:http://www.youtube.com/watch?v=xqe9nXEyG0o", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(9, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	ContentsMallRecord::makePayloadData("mp3:http://121.254.234.134/p/mp3/the_sea_kor.mp3", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(10, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	ContentsMallRecord::makePayloadData("mp3:http://121.254.234.134/p/mp3/the_sea_eng.mp3", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(11, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	ContentsMallRecord::makePayloadData("video:lotteria;http://121.254.234.134/p/yeosu/1.html", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(12, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	ContentsMallRecord::makePayloadData("video:caffebene;http://121.254.234.134/p/yeosu/2.html", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(13, apdu, apdulen);
// 
// 	apdulen = MAX_COMMANDDATA;
// 	ContentsMallRecord::makePayloadData("video:BaskinRobbins31;http://121.254.234.134/p/yeosu/3.html", apdu, apdulen);
// 	urilen = MAX_COMMANDDATA-apdulen;
// 	CNfcUriRecord::makePayloadData("http://", "http://market.android.com/details?id=kr.co.aqnfcapp", &apdu[apdulen], urilen);
// 	apdulen+=urilen;
// 	commanddata.AddData(14, apdu, apdulen);
// }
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
					// 					byte sendbuffer[MAX_COMMANDDATA];
					// 					int intlen = CTypeChangHelp::ChangeHexCord(mau, &sendbuffer[0], MAX_COMMANDDATA);
					// 					if(NfcApduCommand(sendbuffer, intlen)!=CAQCmdFormat::Any_Ok)
					// 					{
					// 						//전체 디바이스 Rest
					// 						ModeReset_init();
					// 						return;
					// 					}
					// 					UINT sendlen;
					// 					memcpy(&sendlen, &sendtagdatabuffer[0], 4);
					// 					if(NfcApduCommand(&sendtagdatabuffer[4], sendlen)==CAQCmdFormat::Any_Ok)
					// 					{
					// 						PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
					// 					}
					// 					else
					// 					{
					// 						//전체 디바이스 Rest
					// 						ModeReset_init();
					// 						return;
					// 					}
					// 					if(SESSIONClose()!=CAQCmdFormat::Any_Ok)
					// 					{
					// 						//전체 디바이스 Rest
					// 						ModeReset_init();
					// 					}
				}break;
			case MifareEtcTag:
				{
					DebugEditCall(_T("MifareEtcTag"));
				}break;
			case Mifare1k4k:
				{
					DebugEditCall(_T("Mifare1k4k"));
				}break;
			case TypeB:
				{
					DebugEditCall(_T("TypeB"));
				}break;
			case Felica:
				{
					DebugEditCall(_T("Felica"));
				}break;
			case JewelTopaz:
				{
					DebugEditCall(_T("JewelTopaz"));
				}break;
			case Iso15693:
				{
					DebugEditCall(_T("Iso15693"));
				}break;
			}
		}break;
	case TargetEventLost:
		{
			DebugEditCall(_T("TargetEventLost"));
			if(aqde.PollingReStart()!=Any_Ok)
			{
				//전체 디바이스 Rest
				aqde.ModeReset_init();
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
			DebugEditCall(_T("NfcActivated"));
		}break;
	case NfcDeactivated:
		{
			DebugEditCall(_T("NfcDeactivated"));

		}break;
	case NfcReciveData:
		{
			DebugEditCall(_T("NfcReciveData"));

		}break;
	case NfcNppData:
		{
			DebugEditCall(_T("NfcNppData"));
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
			DebugEditCall(dt.GetBuffer(0));

		}break;
	case Llcp_Activated:
		{
			DebugEditCall(_T("Llcp_Activated"));
		}break;
	case Llcp_DeActivated:
		{
			DebugEditCall(_T("Llcp_DeActivated"));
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
			DebugEditCall(_T("FieldOff"));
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