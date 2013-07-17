#include "stdAfx.h"
#include "../DebugDlg/DebugDlg.h"

#include "../HttpClient/HttpApi.h"
#include "../HttpClient/WinHttpApi.h"

#include <MsXml2.h>
#include "../xml/MSXmlParser.h"

#include <TlHelp32.h>

#include "MainGdiDlg.h"

#define MAX_COMMANDDATA 1026

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

#define GET_HINSTANCE(hWnd)    ((HINSTANCE)::GetWindowLong((hWnd), GWL_HINSTANCE)) 

#define PROCCHECKTHREAD_LOOPTIME 1000

#define UPDATETHREAD_LOOPTIME 1000

#define EXEDELAYTIME 20

WORD CMainGdiDlg::updateflage=CMainGdiDlg::updateflage_normal;

//실행파일 경로
CString CMainGdiDlg::ExeLocalPath=_T("");
//
CString CMainGdiDlg::PCName=_T("");

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
bPostMessage(FALSE)
,bProcExecute(TRUE)
,bUpdateExcute(FALSE)
,backText("")
,updateint(0)
,dwDidCheckTime(0)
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
	if(ProcCheckThread.IsRunning())
	{
		ProcCheckThread.Release();
	}
	if(UpdateThread.IsRunning())
	{
		UpdateThread.Release();
	}
	Sleep(1000);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::ProcCheckProcess(LPVOID lpArg)
{
	CMainGdiDlg *MallDlg = (CMainGdiDlg *)lpArg;
	while (MallDlg->ProcCheckThread.IsRunning()  && MallDlg->ProcCheckThread.WaitForThread(PROCCHECKTHREAD_LOOPTIME)==FALSE)
	{
		MallDlg->ProcCheckLoopFunction();
	}
	MallDlg->ProcCheckThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::ProcCheckLoopFunction()
{
	switch(updateflage)
	{
	case updateflage_normal:
		{
			FindProcess();
		}break;
	case updateflage_waitting:
		{
		}break;
	case updateflage_update:
		{
			
		}break;
	case updateflage_excute:
		{
			TCHAR ExcutePath[MAX_PATH];
			memset(&ExcutePath[0], 0, MAX_PATH*sizeof(TCHAR));
			PathCombine(ExcutePath, ExeInfobase.exepath, ExeInfobase.exe);
			ActiveExe(ExcutePath);
			bPostMessage=FALSE;
			updateflage = updateflage_normal;

			//ShowWindow(hWnd, SW_HIDE);
		}break;
	case updateflage_complete:
		{			
		}break;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::UpdateProcess(LPVOID lpArg)
{
	CMainGdiDlg *MallDlg = (CMainGdiDlg *)lpArg;
	while (MallDlg->UpdateThread.IsRunning()  && MallDlg->UpdateThread.WaitForThread(UPDATETHREAD_LOOPTIME)==FALSE)
	{
		MallDlg->UpdateLoopFunction();
	}
	MallDlg->UpdateThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::UpdateLoopFunction()
{
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	if(dwDidCheckTime == dateTime.GetMinute())
	{
		dwDidCheckTime = (dwDidCheckTime +10)%60;
		CString updatestr;
		updatestr.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
			updateinfobase.param,
			PCName,
			dateTime.GetYear(), dateTime.GetMonth(),
			dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
			,_T("DidStatus"));
		CHttpApi::Post_Query(updateinfobase.serverlogurl, updatestr);
	}

	switch(updateflage)
	{
	case updateflage_normal:
		{
			TCHAR InfoFile[MAX_PATH];
			memset(&InfoFile[0], 0, MAX_PATH*sizeof(TCHAR));
			//두개의 경로를 결합한다
			PathCombine(InfoFile, ExeInfobase.updatetempfolder, updateinfobase.infofile);

			if(httptest.HttpDownload(updateinfobase.url + _T("/")+updateinfobase.infofile, InfoFile))
			{
				vecFileStreamString filename;
				if(GAFileStream::CreateLineReadFile(InfoFile, filename)==TRUE)
				{
					if(UpdateFileDownload(filename))
					{
						updateflage = updateflage_waitting;
						updateint=0;
						//다운로드 완료 상태에서 파일 업데이트 루틴 작동 설정
						bUpdateExcute=TRUE;
						if(bProcExecute == TRUE)
						{
							//DID 실행파일을 종료 메시지 전달
							HWND hDidWnd=::FindWindow(NULL, ExeInfobase.exe);
							if(hDidWnd)
							{
								WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
								SendMessage(hDidWnd, WM_COMMAND, wparam, 0);
							}
						}
					}
				}
			}
		}break;
	case updateflage_waitting:
		{
			//ShowWindow(hWnd, SW_SHOW);
			CString str;
			str.Format(_T(">> %d "), updateint++);
			SetBkText(str);
			Sleep(10);
		}break;
	case updateflage_update:
		{
			TCHAR InfoFile[MAX_PATH];
			memset(&InfoFile[0], 0, MAX_PATH*sizeof(TCHAR));
			//두개의 경로를 결합한다
			PathCombine(InfoFile, ExeInfobase.updatetempfolder, updateinfobase.infofile);
			vecFileStreamString filename;
			if(GAFileStream::CreateLineReadFile(InfoFile, filename)==TRUE)
			{
				UpdateFile(filename);
			}
			updateflage = updateflage_complete;
			CString str;
			str.Format(_T(">> %d "), updateint++);
			SetBkText(str);
			Sleep(10);
		}break;
	case updateflage_excute:
		{
			CString str;
			str.Format(_T(">> %d "), updateint++);
			SetBkText(str);
			Sleep(10);
		}break;
	case updateflage_complete:
		{
			CString str;
			str.Format(_T(">> %d "), updateint++);
			SetBkText(str);
			Sleep(10);

			ReLoadUpdateFile();
			str=_T("");
			str.Format(_T(">> %d "), updateint++);
			SetBkText(str);
			Sleep(10);
			//업데이트 완료 상태에서 DID exe 감시 실행 루틴
			bUpdateExcute=FALSE;
			updateflage = updateflage_excute;

			str=_T("");
			str.Format(_T(">> %d "), updateint++);
			SetBkText(str);
			Sleep(10);
			CString updatestr;
			updatestr.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
				updateinfobase.param,
				PCName,
				dateTime.GetYear(), dateTime.GetMonth(),
				dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
				,_T("UpdateComplet"));
			CHttpApi::Post_Query(updateinfobase.serverlogurl, updatestr);

		}break;
	}

}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------
void CMainGdiDlg::initDlg(HWND _hWnd)
{

// 	CMarkup xmlparser;
// 	xmlparser.LoadUTF8(_T("Common.xml"));
// 
// 	if(xmlparser.FindElem(_T("Common")))
// 	{
// 		xmlparser.IntoElem();
// 		xmlparser.FindElem(_T("ControlClasses"));
// 		CString tagName = xmlparser.GetChildTagName();
// 		CString str = xmlparser.GetAttrib(_T("Item0"));
// 		xmlparser.OutOfElem();
// 	}
// 
// 	char strchar[MAX_PATH];
// 	while (xmlparser.FindChildElem(_T("MemberTypes")) )
// 	{
// 		CString tagName = xmlparser.GetTagName();
// 		xmlparser.IntoElem();
// 		tagName = xmlparser.GetChildTagName();
// 		bool b = xmlparser.FindChildElem( _T("Item0"));
// 		CString str = xmlparser.GetChildAttrib(_T("DDXType"));
// 		
// 		memset(strchar, 0, MAX_PATH);
// 		memcpy(strchar, str.GetBuffer(0), str.GetLength());
// 	}

	//인터넷 클래스 초기화(정보파일을 로드 후 초기화한다)
// 	httptest.initinternet(updateinfobase.hostnum);
// 	httptest.HttpDownload("http://121.254.234.134:8080/CJUpdateRoot/updatetest.txt", "updatetest.txt");

// 	msxp.initLoadMSXmlParser(_T("Common.xml"));
// 	msxp.initMSXmlParser(_T("HostName"), _T("http://gdata.youtube.com/feeds/api/users/styleoshop/uploads?max-results=10"));
// 	msxp.initMSXmlParser(_T("HostName"), _T("http://121.254.234.134:8080/cjJSPFile/Common3.xml"));
//  msxp.Parser();
//  msxp.ReleaseXmlParser();

// 	WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
// 	PostMessage(_hWnd, WM_COMMAND, wparam, 0);
	//컴퓨터 네임 저장
	GetLocalIPAddr();
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	dwDidCheckTime = (((dateTime.GetMinute()/10)*10)+10)%60;
	//========================================
	// HWND 저장
	//========================================
	hWnd = _hWnd;
	int iX  = GetSystemMetrics(SM_CXSCREEN);
	int iY  = GetSystemMetrics(SM_CYSCREEN);

	backimageid = IDB_INSTALLANIMATION_1;
	//메인 배경 이미지에 맞게  생성
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(backimageid, _T("PNG"));
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);

	int imghalfX = bmSize.cx/2;
	int imghalfY = bmSize.cy/2;
	int XCenter=(iX/2)-imghalfX;
	int YCenter=(iY/2)-imghalfY;

	SetWindowPos(hWnd, NULL, XCenter, YCenter, bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	TCHAR ModuleName[MAX_PATH];
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	ExeLocalPath = ModuleName;
	//끝의 파일 이름을 지운다
	PathRemoveFileSpec(ExeLocalPath.GetBuffer(0));

	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	CString UpdateInfoFile = ModuleName;
	//확장자를 바꾼다 .txt
	PathRenameExtension(UpdateInfoFile.GetBuffer(0), _T(".txt"));
// 
// 	TCHAR* txt = _T("txt");
// 	TCHAR* point = _tcsrchr(&ModuleName[0], _T('.'));
// 	_tcscpy_s(point+1, _tcslen(txt)+1, txt);

	vecFileStreamString updateinfo;
	BOOL bfileload = TRUE;
	if(GAFileStream::CreateLineReadFile(UpdateInfoFile, updateinfo)==FALSE)
	{
		//update info 파일 기본 세팅 값
		//update info 파일이 없을 경우 기본 세팅으로 파일을 생성한다
		//변경에 대한 기본 설정을 보고 수정하도록 유도
		bfileload = FALSE;
		TCHAR Value[BUFFSIZE_1024];
		memset(&Value[0], 0, BUFFSIZE_1024);
		sprintf_s(Value, BUFFSIZE_1024, _T("ExePath=%s\r\n"), ExeLocalPath);
		sprintf_s(Value+_tcslen(Value), BUFFSIZE_1024-_tcslen(Value), _T("Exe=%s\r\n"), _T("cjshow.exe"));
		sprintf_s(Value+_tcslen(Value), BUFFSIZE_1024-_tcslen(Value), _T("UpdatePath=%s\r\n"), _T(""));
		sprintf_s(Value+_tcslen(Value), BUFFSIZE_1024-_tcslen(Value), _T("UpdateInfoFile=%s\r\n"), _T("SpyProcess_Update.txt"));
		sprintf_s(Value+_tcslen(Value), BUFFSIZE_1024-_tcslen(Value), _T("UpdateTempFolder=%s"), _T("UpdateTemp"));
		GAFileStream::CreateWriteFile(UpdateInfoFile, (BYTE*)&Value[0], _tcslen(Value)*sizeof(TCHAR), FILE_BEGIN);

		if(GAFileStream::CreateLineReadFile(UpdateInfoFile, updateinfo))
			bfileload = TRUE;

	}
	//upate info 파싱값을 저장한다
	if(bfileload)
	{
		ExeInfobase.exe = _tcsrchr(updateinfo[1], _T('='))+1 ;
		ExeInfobase.exe.TrimLeft();
		ExeInfobase.exepath = _tcsrchr(updateinfo[0], _T('='))+1 ;
		ExeInfobase.exepath.TrimLeft();
		ExeInfobase.updateinforfile =_tcsrchr(updateinfo[3], _T('='))+1 ;
		ExeInfobase.updateinforfile.TrimLeft();

		TCHAR Updatepath[MAX_PATH];
		CString strUpdatepath;
		memset(&Updatepath[0], 0, MAX_PATH*sizeof(TCHAR));
		strUpdatepath = _tcsrchr(updateinfo[2], _T('='))+1;
		strUpdatepath.TrimLeft();
		PathCombine(Updatepath, ExeLocalPath, strUpdatepath);
		ExeInfobase.updatepath =  Updatepath;

		TCHAR UpdateTemppath[MAX_PATH];
		CString strUpdateTemppath;
		memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
		strUpdateTemppath = _tcsrchr(updateinfo[4], _T('='))+1;
		strUpdateTemppath.TrimLeft();
		PathCombine(UpdateTemppath, ExeLocalPath, strUpdateTemppath);
		ExeInfobase.updatetempfolder =  UpdateTemppath;
	}
	//업데이트 관련 초기화
	initUpdate();
	
	//시간 체크 변수
//	execallTime = COleDateTime::GetCurrentTime();

/*****************************************************************************************/
	//애니메이션 스래드
	ProcCheckThread.Create(ProcCheckProcess, (LPVOID)this);

	//Update 스래드
	UpdateThread.Create(UpdateProcess, (LPVOID)this);

// 	WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
// 	PostMessage(_hWnd, WM_COMMAND, wparam, 0);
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
//| //
//|
//---------------------------------------------------------------
void CMainGdiDlg::DebugEditCall(CString str)
{
# if DEBUGVIEWER
	CDebugDlg::WriteDebug(str);
#endif //DEBUGVIEWER
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::initUpdate()
{
	TCHAR ModuleName[MAX_PATH];
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	PathCombine(ModuleName, ExeLocalPath, ExeInfobase.updateinforfile);

	vecFileStreamString updateinfo;
	if(GAFileStream::CreateLineReadFile(ModuleName, updateinfo)==FALSE) return FALSE;

	//버전
	updateinfobase.version = _tcsrchr(updateinfo[0], _T('='))+1 ;
	updateinfobase.version.TrimLeft();
	//타입
	updateinfobase.type = _tcsrchr(updateinfo[1], _T('='))+1 ;
	updateinfobase.type.TrimLeft();
	//업데이트 Root 폴더 URL
	updateinfobase.url = updateinfo[2];
	//다운받을 업데이트 정보 파일 이름
	updateinfobase.infofile = updateinfo[3];

	//다운로드 임시폴더 생성되어 있는지를 검사하고 생성한다
	if(GAFileStream::FolderMake(ExeInfobase.updatetempfolder))
	{
		vector<CString> Token;
		CTypeChangHelp::Tokenize(updateinfo[4].GetBuffer(0), Token);
		for (int i = 0; i < (int) Token.size(); i++)
		{
			GAFileStream::FolderMake(ExeInfobase.updatetempfolder + _T("\\") + Token[i]);
		}
	}
	//로그 파일 생성 jsp 파일 위치
	updateinfobase.serverlogurl = updateinfo[5];
	//param
	updateinfobase.param = _tcsrchr(updateinfo[6], _T('='))+1 ;
	updateinfobase.param.TrimLeft();
	//host num
	updateinfobase.hostnum = updateinfo[7];

	//인터넷 클래스 초기화(정보파일을 로드 후 초기화한다)
	httptest.initinternet(updateinfobase.hostnum);

	return TRUE;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ReLoadUpdateFile()
{
	TCHAR ModuleName[MAX_PATH];
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	CString UpdateInfoFile = ModuleName;
	//확장자를 바꾼다 .txt
	PathRenameExtension(UpdateInfoFile.GetBuffer(0), _T(".txt"));
	vecFileStreamString updateinfo;
	if(GAFileStream::CreateLineReadFile(UpdateInfoFile, updateinfo))
	{
		ExeInfobase.exe = _tcsrchr(updateinfo[1], _T('='))+1 ;
		ExeInfobase.exe.TrimLeft();
		ExeInfobase.exepath = _tcsrchr(updateinfo[0], _T('='))+1 ;
		ExeInfobase.exepath.TrimLeft();
		ExeInfobase.updateinforfile =_tcsrchr(updateinfo[3], _T('='))+1 ;
		ExeInfobase.updateinforfile.TrimLeft();

		TCHAR Updatepath[MAX_PATH];
		CString strUpdatepath;
		memset(&Updatepath[0], 0, MAX_PATH*sizeof(TCHAR));
		strUpdatepath = _tcsrchr(updateinfo[2], _T('='))+1;
		strUpdatepath.TrimLeft();
		PathCombine(Updatepath, ExeLocalPath, strUpdatepath);
		ExeInfobase.updatepath =  Updatepath;

		TCHAR UpdateTemppath[MAX_PATH];
		CString strUpdateTemppath;
		memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
		strUpdateTemppath = _tcsrchr(updateinfo[4], _T('='))+1;
		strUpdateTemppath.TrimLeft();
		PathCombine(UpdateTemppath, ExeLocalPath, strUpdateTemppath);
		ExeInfobase.updatetempfolder =  UpdateTemppath;
	}

	TCHAR InfoName[MAX_PATH];
	memset(&InfoName[0], 0, MAX_PATH*sizeof(TCHAR));
	PathCombine(InfoName, ExeLocalPath, ExeInfobase.updateinforfile);

	vecFileStreamString info;
	if(GAFileStream::CreateLineReadFile(InfoName, info))
	{
		//버전
		updateinfobase.version = _tcsrchr(info[0], _T('='))+1 ;
		updateinfobase.version.TrimLeft();
		//타입
		updateinfobase.type = _tcsrchr(info[1], _T('='))+1 ;
		updateinfobase.type.TrimLeft();
		//업데이트 Root 폴더 URL
		updateinfobase.url = info[2];
		//다운받을 업데이트 정보 파일 이름
		updateinfobase.infofile = info[3];

		//로그 파일 생성 jsp 파일 위치
		updateinfobase.serverlogurl = info[5];
		//param
		updateinfobase.param = _tcsrchr(info[6], _T('='))+1 ;
		updateinfobase.param.TrimLeft();
		//host num
		updateinfobase.hostnum = info[7];
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UpdateFileDownload(vecFileStreamString filename)
{
	BOOL b = FALSE;
	BOOL bDownload = FALSE;
	for (int i = 0; i < (int) filename.size(); i++)
	{
		CString str = filename[i];
		CString strMenu = str.Mid(1, str.GetLength()-2);
		if(strMenu.Compare(_T("version"))==0)
		{
			i++;
			CString version = filename[i];
			if(version.Compare(updateinfobase.version)==0)
			{
				TCHAR InfoFile[MAX_PATH];
				memset(&InfoFile[0], 0, MAX_PATH*sizeof(TCHAR));
				PathCombine(InfoFile, ExeInfobase.updatetempfolder, updateinfobase.infofile);

				GAFileStream::FileDelete(InfoFile);
				break;
			}
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString updatestr;
			updatestr.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
				updateinfobase.param,
				PCName,
				dateTime.GetYear(), dateTime.GetMonth(),
				dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
				,_T("DownloadStart"));
			CHttpApi::Post_Query(updateinfobase.serverlogurl, updatestr);
			b=TRUE;
			bDownload = TRUE;
		}
		else if(strMenu.Compare(_T("MediaFile"))==0)
		{
			CString DownloadUrl = updateinfobase.url + _T("/");
			if(updateinfobase.type.Compare(_T("2"))==0)
			{
				DownloadUrl.Append(strMenu + _T("/"));
			}
			for (int adddel = 0; adddel < 2; adddel++)
			{
				i++;
				CString Media = filename[i];
				vector<CString> posToken;
				UINT count;
				CTypeChangHelp::Tokenize(Media.GetBuffer(0), posToken);
				CTypeChangHelp::stringtoUINT(posToken[1], count);
				if(posToken[0].Compare(_T("Delete"))==0)
				{
					if(count!=999)
					{
						for (int demd = 0; demd < (int) count; demd++)
						{
							i++;
							CString demdfile = filename[i];
						}
					}
				}
				else if(posToken[0].Compare(_T("Add"))==0)
				{
					for (int addmd = 0; addmd < (int) count; addmd++)
					{
						i++;
						CString addmdfile = filename[i];

						TCHAR UpdateTemppath[MAX_PATH];
						memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
						PathAppend(UpdateTemppath, ExeInfobase.updatetempfolder);
						PathAppend(UpdateTemppath, strMenu);
						PathAppend(UpdateTemppath, addmdfile);

						b = httptest.HttpDownload(DownloadUrl+addmdfile, UpdateTemppath);
						if(b==FALSE) break;
					}
				}				
			}
		}
		else if(strMenu.Compare(_T("TagFile"))==0)
		{
			i++;
			CString tag = filename[i];
			CString DownloadUrl = updateinfobase.url + _T("/");
			UINT count;
			CTypeChangHelp::stringtoUINT(tag, count);
	
			for (int tg = 0; tg < (int) count; tg++)
			{
				i++;
				CString tgfile = filename[i];

				TCHAR UpdateTemppath[MAX_PATH];
				memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathAppend(UpdateTemppath, ExeInfobase.updatetempfolder);
				PathAppend(UpdateTemppath, tgfile);

				b = httptest.HttpDownload(DownloadUrl+tgfile, UpdateTemppath);
				if(b==FALSE) break;
			}
		}
		else
		{
			i++;
			CString ui = filename[i];
			CString DownloadUrl = updateinfobase.url + _T("/");
			if(updateinfobase.type.Compare(_T("2"))==0)
			{
				DownloadUrl.Append(strMenu + _T("/"));
			}
			UINT count;
			CTypeChangHelp::stringtoUINT(ui, count);
			strMenu.Replace(_T("/"), _T("\\"));
			for (int u = 0; u < (int) count; u++)
			{
				i++;
				CString uifile = filename[i];

				TCHAR UpdateTemppath[MAX_PATH];
				memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathAppend(UpdateTemppath, ExeInfobase.updatetempfolder);
				PathAppend(UpdateTemppath, strMenu);
				PathAppend(UpdateTemppath, uifile);

				b = httptest.HttpDownload(DownloadUrl+uifile, UpdateTemppath);
				if(b==FALSE) break;
			}

		}
		if(b==FALSE) break;
	}
	if(bDownload)
	{
		COleDateTime dateTime;
		dateTime = COleDateTime::GetCurrentTime();
		CString updatestr;
		updatestr.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
			updateinfobase.param,
			PCName,
			dateTime.GetYear(), dateTime.GetMonth(),
			dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
			, b==FALSE ? _T("DownloadError") : _T("DownloadComplet"));
		CHttpApi::Post_Query(updateinfobase.serverlogurl, updatestr);
	}
	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CMainGdiDlg::UpdateFile(vecFileStreamString filename)
{
	for (int i = 0; i < (int) filename.size(); i++)
	{
		CString str = filename[i];
		CString strMenu = str.Mid(1, str.GetLength()-2);
		if(strMenu.Compare(_T("version"))==0)
		{
			i++;
			CString version = filename[i];
			updateinfobase.version = version;

			TCHAR ModuleName[MAX_PATH];
			memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
			//두개의 경로를 결합한다
			PathCombine(ModuleName, ExeLocalPath, ExeInfobase.updateinforfile);

			TCHAR Value[MAX_PATH];
			memset(&Value[0], 0, MAX_PATH);
			sprintf_s(Value, MAX_PATH, _T("version=%s"), version);
			GAFileStream::CreateWriteFile(ModuleName, (BYTE*)&Value[0], _tcslen(Value)*sizeof(TCHAR), FILE_BEGIN);
		}
		else if(strMenu.Compare(_T("MediaFile"))==0)
		{
			TCHAR MediaFileDirctory[MAX_PATH];
			PathAppend(MediaFileDirctory, ExeInfobase.updatepath);
			PathAppend(MediaFileDirctory, strMenu);
			vecFileStreamString mediafile;
			GAFileStream::DirectoryFileFind(MediaFileDirctory, mediafile);
			if(mediafile.size()==0)
			{
				GAFileStream::ErrorWriteFile(_T("MediaFileEmpty"));
			}
			for (int adddel = 0; adddel < 2; adddel++)
			{
				i++;
				CString Media = filename[i];
				vector<CString> posToken;
				UINT count;
				CTypeChangHelp::Tokenize(Media.GetBuffer(0), posToken);
				CTypeChangHelp::stringtoUINT(posToken[1], count);
				if(posToken[0].Compare(_T("Delete"))==0)
				{
					if(count==999)
					{
						for (int demd = 0; demd < (int) mediafile.size(); demd++)
						{
							GAFileStream::FileDelete(mediafile[demd]);
						}
					}
					else
					{
						for (int demd = 0; demd < (int) count; demd++)
						{
							i++;
							CString demdfile = filename[i];
							TCHAR Movepath[MAX_PATH];
							PathAppend(Movepath, ExeInfobase.updatepath);
							PathAppend(Movepath, strMenu);
							PathAppend(Movepath, demdfile);
							GAFileStream::FileDelete(Movepath);
						}
					}
				}
				else if(posToken[0].Compare(_T("Add"))==0)
				{
					for (int addmd = 0; addmd < (int) count; addmd++)
					{
						i++;
						CString addmdfile = filename[i];
						TCHAR Movepath[MAX_PATH];
						memset(&Movepath[0], 0, MAX_PATH*sizeof(TCHAR));
						PathAppend(Movepath, ExeInfobase.updatepath);
						PathAppend(Movepath, strMenu);
						PathAppend(Movepath, addmdfile);

						TCHAR UpdateTemppath[MAX_PATH];
						memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
						PathAppend(UpdateTemppath, ExeInfobase.updatetempfolder);
						PathAppend(UpdateTemppath, strMenu);
						PathAppend(UpdateTemppath, addmdfile);

						GAFileStream::FileMove(UpdateTemppath, Movepath);
					}
				}				
			}
			
		}
		else if(strMenu.Compare(_T("TagFile"))==0)
		{
			i++;
			CString tag = filename[i];
			UINT count;
			CTypeChangHelp::stringtoUINT(tag, count);

			for (int tg = 0; tg < (int) count; tg++)
			{
				i++;
				CString tgfile = filename[i];
				TCHAR Movepath[MAX_PATH];
				memset(&Movepath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathAppend(Movepath, ExeInfobase.updatepath);
				PathAppend(Movepath, tgfile);

				TCHAR UpdateTemppath[MAX_PATH];
				memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathAppend(UpdateTemppath, ExeInfobase.updatetempfolder);
				PathAppend(UpdateTemppath, tgfile);

				GAFileStream::FileMove(UpdateTemppath, Movepath);
			}
		}
		else
		{
			i++;
			CString ui = filename[i];
			UINT count;
			CTypeChangHelp::stringtoUINT(ui, count);
			strMenu.Replace(_T("/"), _T("\\"));
			for (int u = 0; u < (int) count; u++)
			{
				i++;
				CString uifile = filename[i];
				TCHAR Movepath[MAX_PATH];
				memset(&Movepath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathAppend(Movepath, ExeInfobase.updatepath);
				PathAppend(Movepath, strMenu);
				PathAppend(Movepath, uifile);

				TCHAR UpdateTemppath[MAX_PATH];
				memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathAppend(UpdateTemppath, ExeInfobase.updatetempfolder);
				PathAppend(UpdateTemppath, strMenu);
				PathAppend(UpdateTemppath, uifile);

				GAFileStream::FileMove(UpdateTemppath, Movepath);
			}

		}
	}
}
void CMainGdiDlg::FindProcess()
{
	CString strTask = ExeInfobase.exe;
	BOOL bContinue = TRUE;
	int nProecExe = 0;
	DWORD dwPriorityClass;
	HANDLE hProcess=NULL; 
	PROCESSENTRY32 pe32;
	while (bContinue)
	{
		HANDLE hSnapshot = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, 0);
		if (hSnapshot == INVALID_HANDLE_VALUE) 
		{
			Sleep(1000);	continue; 
		}
		pe32.dwSize = sizeof( pe32 );
		if( Process32First( hSnapshot, &pe32))
		{
			bContinue=FALSE;
			do
			{
				hProcess = NULL;
				hProcess = OpenProcess (PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID); 
				dwPriorityClass = GetPriorityClass (hProcess); 

				CString Temp = pe32.szExeFile; 
				Temp.MakeUpper(); 
				strTask.MakeUpper();
				if (hProcess && Temp == strTask) 
				{                
					break; 
				} 
				CloseHandle (hProcess); 
				hProcess=NULL;
				// pe32.szExeFile에 프로세스 이름이 들어있습니다.
			} while ( Process32Next( hSnapshot, &pe32));
		}
		if(hSnapshot)
			CloseHandle(hSnapshot);
	}
	if(hProcess)
	{
		AtomSendMessage(ExeInfobase.exe, MyName, 0);
		DWORD dwExitCode = WaitForSingleObject(hProcess, INFINITE);
		CloseHandle(hProcess);
	}
	bProcExecute = FALSE;
	if(bPostMessage==FALSE)
	{
		bPostMessage=TRUE;
		MainDlgPostMessage(WM_MAINDLGMESSAGE);
		Sleep(10);
	}
}
//--------------------------------------------------------------
//|
//|실행파일을 실행 시키고, bExitCode 코드 FALSE 면 실행시키고 빠져나가고, TRUE이면 종료할 때까지 기다린다
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ActiveExe(LPCTSTR ex)
{
// 	COleDateTime dateTime;
// 	dateTime = COleDateTime::GetCurrentTime();
// 	DWORD nowTime = dateTime.GetMinute()*60;
// 	nowTime += dateTime.GetSecond();
// 	DWORD beforeTime = execallTime.GetMinute()*60;
// 	beforeTime += execallTime.GetSecond();
// 	if(dateTime.GetHour()==execallTime.GetHour() && nowTime < beforeTime + EXEDELAYTIME)
// 	{
// 		return FALSE;
// 	}
// 	execallTime = dateTime;
	PROCESS_INFORMATION pi;
	STARTUPINFO siStartupInfo; 
	memset(&siStartupInfo, 0, sizeof(STARTUPINFO));
	memset(&pi, 0, sizeof(PROCESS_INFORMATION));
	siStartupInfo.cb = sizeof(siStartupInfo);
	DWORD dwCreationFlags = 0;
	BOOL b=CreateProcess(ex, _T(""), NULL, NULL, FALSE, dwCreationFlags, NULL,NULL, &siStartupInfo, &pi);
	if(b) 
	{
		DWORD dwExitCode = WaitForSingleObject(pi.hProcess, 1000);
		bProcExecute=TRUE;
		if(pi.hProcess)
			CloseHandle( pi.hProcess );
		if(pi.hThread)
			CloseHandle( pi.hThread );
		AtomSendMessage(ExeInfobase.exe, MyName, 0);
		return TRUE;
	}			
	return FALSE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::MainDlgUserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL b=FALSE;
	switch (uMsg)
	{
	case WM_MAINDLGMESSAGE:
		{
			switch (bUpdateExcute)
			{
			case FALSE:
				{
					updateflage = updateflage_excute;
				}break;
			case TRUE:
				{
					updateflage = updateflage_update;
				}break;
			}
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::MainDlgSendMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	SendMessage(hWnd, uMsg, wParam, lParam);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::MainDlgPostMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	PostMessage(hWnd, uMsg, wParam, lParam);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
UINT CMainGdiDlg::GetBkImage()
{
	return backimageid;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CString CMainGdiDlg::GetBkText()
{
	return backText;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMainGdiDlg::SetBkText(CString str)
{
	backText = str;
	InvalidateRect(hWnd, NULL, TRUE);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CString CMainGdiDlg::GetSpyExeText()
{
	return ExeInfobase.exe;
}
BOOL CMainGdiDlg::GetLocalIPAddr()
{
	WSADATA wsa;
	char LocalName[MAX_PATH];
	if(WSAStartup(MAKEWORD(2,2), &wsa) != 0) return FALSE;
	if(gethostname(LocalName, MAX_PATH) == SOCKET_ERROR) return FALSE;
	WSACleanup();
	PCName=LocalName;
	return TRUE;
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
//--------------------------------------------------------------
//|
//|//서버 log 전송 url
//|
//---------------------------------------------------------------

CString CMainGdiDlg::GetServerLogUrl()
{
	return updateinfobase.serverlogurl;
}

//--------------------------------------------------------------
//|
//|//Log Param
//|
//---------------------------------------------------------------
CString CMainGdiDlg::GetLogParam()
{
	return updateinfobase.param;
}
//--------------------------------------------------------------
//|
//|//PC Name
//|
//---------------------------------------------------------------
CString CMainGdiDlg::GetPcName()
{
	return PCName;
}