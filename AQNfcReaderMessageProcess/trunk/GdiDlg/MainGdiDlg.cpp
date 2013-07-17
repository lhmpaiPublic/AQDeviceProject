#include "stdAfx.h"
#include "../DebugDlg/DebugDlg.h"

#include "../HttpClient/HttpApi.h"
#include "../HttpClient/WinHttpApi.h"

#include <MsXml2.h>
#include "../xml/MSXmlParser.h"

#include <TlHelp32.h>

#include "MainGdiDlg.h"

//--------------------------------------------------------------
//|
//|enum
//|
//---------------------------------------------------------------
namespace UpdateType
{
	enum Enum{
		none,
		del,
		add,
		change
	};
}
UpdateType::Enum GetUpdateType(CString str)
{
	if(str.Compare(_T("del"))==0)
		return UpdateType::del;
	else if(str.Compare(_T("add"))==0)
		return UpdateType::add;
	else if(str.Compare(_T("change"))==0)
		return UpdateType::change;
	return UpdateType::none;
}

namespace LocalUpdateInfo
{
	enum Enum{
		none,
		version,
		exe,
		exepath,
		webrootpath,
		webinfofile,
		downloadfolder,
		hostname,
		logjsp,
		logjspparam,
		updatetime
	};
}
LocalUpdateInfo::Enum GetLocalUpdateInfo(CString str)
{
	if(str.Compare(_T("version"))==0)
		return LocalUpdateInfo::version;
	else if(str.Compare(_T("exe"))==0)
		return LocalUpdateInfo::exe;
	else if(str.Compare(_T("exepath"))==0)
		return LocalUpdateInfo::exepath;
	else if(str.Compare(_T("webrootpath"))==0)
		return LocalUpdateInfo::webrootpath;
	else if(str.Compare(_T("webinfofile"))==0)
		return LocalUpdateInfo::webinfofile;
	else if(str.Compare(_T("downloadfolder"))==0)
		return LocalUpdateInfo::downloadfolder;
	else if(str.Compare(_T("hostname"))==0)
		return LocalUpdateInfo::hostname;
	else if(str.Compare(_T("logjsp"))==0)
		return LocalUpdateInfo::logjsp;
	else if(str.Compare(_T("logjspparam"))==0)
		return LocalUpdateInfo::logjspparam;
	else if(str.Compare(_T("updatetime"))==0)
		return LocalUpdateInfo::updatetime;
	return LocalUpdateInfo::none;
}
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
,dwUpdateCheckTime(0)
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
	if(ProcCheckThread && ProcCheckThread.IsRunning())
	{
		ProcCheckThread.Release();
	}
	if(UpdateThread && UpdateThread.IsRunning())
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
	DWORD dwTime=GetTickCount();
	if(dwDidCheckTime < 5000  || dwDidCheckTime < dwTime)
	{
		dwDidCheckTime=dwTime+600000;
		CString updatestr;
		updatestr.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
			ExeInfobase.param,
			PCName,
			dateTime.GetYear(), dateTime.GetMonth(),
			dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
			,_T("DidStatus"));
		CHttpApi::Get_Query(ExeInfobase.logurl, updatestr);
	}
	switch(updateflage)
	{
	case updateflage_normal:
		{
			if(ExeInfobase.updatetime.GetLength())
			{
				if(5000 < dwTime && dwTime < dwUpdateCheckTime)
				{
					break;
				}
				LONG64 long64;
				CTypeChangHelp::stringtolong64(ExeInfobase.updatetime, long64);
				dwUpdateCheckTime = dwTime + (DWORD)long64*60000;
			}
			msxp.initMSXmlParser(ExeInfobase.hostname, ExeInfobase.webrooturl + _T("/")+ExeInfobase.webinfofile);
			if(msxp.GetXMLElementTagList(_T("version")))
			{
				CString version;
				msxp.GetSelectNodeText(version);
				if(version.Compare(ExeInfobase.version)!=0)
				{
					if(UpdateFileDownload())
					{
						updateflage = updateflage_waitting;
						updateint=0;
						//다운로드 완료 상태에서 파일 업데이트 루틴 작동 설정
						bUpdateExcute=TRUE;
						//버전 업데이트
						ExeInfobase.version = version;

						if(bProcExecute == TRUE)
						{
							//DID 실행파일을 종료 메시지 전달
							HWND hDidWnd=::FindWindow(NULL, ExeInfobase.exe);
							if(hDidWnd)
							{
								WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
								SendMessage(hDidWnd, WM_COMMAND, wparam, 0);
							}
							else
							{
								CProcApiHelp::ProcessKill(ExeInfobase.exe);
							}
						}
						break;
					}
				}
			}
			msxp.ReleaseXmlParser();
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
			//Update 다운로드한 파일로 파일을 교체한다
			UpdateFile();
			//XML 객체 객체를 초기상태로 만든다
			xmlclone.ReleaseXmlParser();
			msxp.ReleaseXmlParser();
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
				ExeInfobase.param,
				PCName,
				dateTime.GetYear(), dateTime.GetMonth(),
				dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
				,_T("UpdateComplet"));
			CHttpApi::Get_Query(ExeInfobase.logurl, updatestr);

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
	//컴퓨터 네임 저장
	GetLocalIPAddr();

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

	SetWindowPos(hWnd, NULL, XCenter, YCenter, bmSize.cx, bmSize.cy,SWP_HIDEWINDOW);
	//SetWindowPos(hWnd, NULL, 0, 0, 0, 0,SWP_HIDEWINDOW);

	WPARAM wparam = MAKEWPARAM(ID_MENU_HIDE,ID_MENU_HIDE);
	PostMessage(_hWnd, WM_COMMAND, wparam, 0);
	//업데이트 관련 초기화
	//initUpdate();

/*****************************************************************************************/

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
	BOOL b = FALSE;

	//did 체크 변수
	dwDidCheckTime=GetTickCount();

	//업데이트 체크 변수
	dwUpdateCheckTime=dwDidCheckTime;

	//XML 파싱 객체
	updatexmlinfo.CreateDOMDocument();

	//XML 파싱 객체
	msxp.CreateDOMDocument();
	//XML 파싱 복사 객체
	xmlclone.CreateDOMDocument();

	TCHAR ModuleName[MAX_PATH];
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	ExeLocalPath = ModuleName;
	//끝의 파일 이름을 지운다
	PathRemoveFileSpec(ExeLocalPath.GetBuffer(0));

	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	CString UpdateInfoFile = ModuleName;
	//확장자를 바꾼다 .xml
	PathRenameExtension(UpdateInfoFile.GetBuffer(0), _T(".xml"));

	CMSXmlParser updatexmlinfo;
	//XML 파싱 객체
	updatexmlinfo.CreateDOMDocument();
	//정보파일을 읽는다
	updatexmlinfo.initLoadMSXmlParser(UpdateInfoFile);
	//Root에서 부터 읽는다
	updatexmlinfo.RootParser();
	CString nodeName;
	CString nodeText;
	do 
	{
		nodeName=_T("");
		nodeText=_T("");
		updatexmlinfo.GetSelectNodeName(nodeName);
		updatexmlinfo.GetSelectNodeText(nodeText);
		switch (GetLocalUpdateInfo(nodeName))
		{
		case LocalUpdateInfo::version:
			{
				ExeInfobase.version=nodeText;
			}
			break;
		case LocalUpdateInfo::exe:
			{
				ExeInfobase.exe=nodeText;
			}
			break;
		case LocalUpdateInfo::exepath:
			{
				TCHAR Updatepath[MAX_PATH];
				memset(&Updatepath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathCombine(Updatepath, ExeLocalPath, nodeText);
				ExeInfobase.exepath=Updatepath;
			}
			break;
		case LocalUpdateInfo::webrootpath:
			{
				ExeInfobase.webrooturl=nodeText;
			}
			break;
		case LocalUpdateInfo::webinfofile:
			{
				ExeInfobase.webinfofile=nodeText;
			}
			break;
		case LocalUpdateInfo::downloadfolder:
			{
				if(updatexmlinfo.SetNodeChildeList())
				{
					long chilelen=0;
					if(updatexmlinfo.GetChildNodeListlen(chilelen))
					{
						TCHAR DownloadPath[MAX_PATH];
						for (int i = 0; i < chilelen; i++)
						{
							IXMLDOMNode* pNode;
							CString item;
							updatexmlinfo.GetChildNode(i, &pNode);
							CMSXmlParser::GetNodeText(pNode, item);

							memset(&DownloadPath[0], 0, MAX_PATH*sizeof(TCHAR));
							PathCombine(DownloadPath, ExeLocalPath, item);
							if(i==0)
							{
								ExeInfobase.downloadfolder =  DownloadPath;
							}
							//다운로드 임시폴더 생성되어 있는지를 검사하고 생성한다
							GAFileStream::FolderMake(DownloadPath);
						}
					}
				}
			}
			break;
		case LocalUpdateInfo::hostname:
			{
				ExeInfobase.hostname=nodeText;
			}
			break;
		case LocalUpdateInfo::logjsp:
			{
				ExeInfobase.logurl=nodeText;
			}
			break;
		case LocalUpdateInfo::logjspparam:
			{
				ExeInfobase.param=nodeText;
			}
			break;
		case LocalUpdateInfo::updatetime:
			{
				ExeInfobase.updatetime=nodeText;
			}
			break;
		}

	} while (updatexmlinfo.NextSelectNode());
	updatexmlinfo.ReleaseXmlParser();


	//인터넷 클래스 초기화(정보파일을 로드 후 초기화한다)
	httptest.initinternet(ExeInfobase.hostname);

	//Process check 스래드
	ProcCheckThread.Create(ProcCheckProcess, (LPVOID)this);

	//Update 스래드
	UpdateThread.Create(UpdateProcess, (LPVOID)this);

	return b;
}

//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ReLoadUpdateFile()
{
	BOOL b = FALSE;
	TCHAR ModuleName[MAX_PATH];
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
	CString UpdateInfoFile = ModuleName;
	//확장자를 바꾼다 .xml
	PathRenameExtension(UpdateInfoFile.GetBuffer(0), _T(".xml"));

	//정보파일을 읽는다
	updatexmlinfo.initLoadMSXmlParser(UpdateInfoFile);
	//Root에서 부터 읽는다
	updatexmlinfo.RootParser();
	CString nodeName;
	CString nodeText;
	do 
	{
		nodeName=_T("");
		nodeText=_T("");
		updatexmlinfo.GetSelectNodeName(nodeName);
		updatexmlinfo.GetSelectNodeText(nodeText);
		switch (GetLocalUpdateInfo(nodeName))
		{
		case LocalUpdateInfo::version:
			{
				updatexmlinfo.SetSelectNodeText(ExeInfobase.version);
			}
			break;
		case LocalUpdateInfo::exe:
			{
				ExeInfobase.exe=nodeText;
			}
			break;
		case LocalUpdateInfo::exepath:
			{
				TCHAR Updatepath[MAX_PATH];
				memset(&Updatepath[0], 0, MAX_PATH*sizeof(TCHAR));
				PathCombine(Updatepath, ExeLocalPath, nodeText);
				ExeInfobase.exepath=Updatepath;
			}
			break;
		case LocalUpdateInfo::webrootpath:
			{
				ExeInfobase.webrooturl=nodeText;
			}
			break;
		case LocalUpdateInfo::webinfofile:
			{
				ExeInfobase.webinfofile=nodeText;
			}
			break;
		case LocalUpdateInfo::downloadfolder:
			{
				if(updatexmlinfo.SetNodeChildeList())
				{
					long chilelen=0;
					if(updatexmlinfo.GetChildNodeListlen(chilelen))
					{
						TCHAR DownloadPath[MAX_PATH];
						for (int i = 0; i < chilelen; i++)
						{
							IXMLDOMNode* pNode;
							CString item;
							updatexmlinfo.GetChildNode(i, &pNode);
							CMSXmlParser::GetNodeText(pNode, item);

							memset(&DownloadPath[0], 0, MAX_PATH*sizeof(TCHAR));
							PathCombine(DownloadPath, ExeLocalPath, item);
							if(i==0)
							{
								ExeInfobase.downloadfolder =  DownloadPath;
							}
							//다운로드 임시폴더 생성되어 있는지를 검사하고 생성한다
							GAFileStream::FolderMake(DownloadPath);
						}
					}
				}
			}
			break;
		case LocalUpdateInfo::hostname:
			{
				ExeInfobase.hostname=nodeText;
			}
			break;
		case LocalUpdateInfo::logjsp:
			{
				ExeInfobase.logurl=nodeText;
			}
			break;
		case LocalUpdateInfo::logjspparam:
			{
				ExeInfobase.param=nodeText;
			}
			break;
		case LocalUpdateInfo::updatetime:
			{
				ExeInfobase.updatetime=nodeText;
			}
			break;
		}

	} while (updatexmlinfo.NextSelectNode());
	updatexmlinfo.SaveFile(UpdateInfoFile);
	updatexmlinfo.ReleaseXmlParser();
	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UpdateFileDownload()
{
	BOOL b = FALSE;
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString downstart;
	downstart.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
		ExeInfobase.param,
		PCName,
		dateTime.GetYear(), dateTime.GetMonth(),
		dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
		,_T("DownloadStart"));
	CHttpApi::Get_Query(ExeInfobase.logurl, downstart);
	//xml 파일 복사 객체
	msxp.initMSXml(xmlclone);
	if(msxp.GetXMLElementTagList(_T("downloadlist")))
	{
		if(msxp.SetNodeChildeList())
		{
			long chilelen=0;
			if(msxp.GetChildNodeListlen(chilelen))
			{
				for (int i = 0; i < chilelen; i++)
				{
					IXMLDOMNode* pNode;
					CString downloadlist;
					msxp.GetChildNode(i, &pNode);
					CMSXmlParser::GetNodeText(pNode, downloadlist);
					b = FileDownload(downloadlist);
					if(b==FALSE) 
					{
						//xml 파일 복사 객체 삭제
						xmlclone.ReleaseXmlParser();
						break;
					}
				}
			}
		}
	}
	dateTime = COleDateTime::GetCurrentTime();
	CString downend;
	downend.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
		ExeInfobase.param,
		PCName,
		dateTime.GetYear(), dateTime.GetMonth(),
		dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
		, b==FALSE ? _T("DownloadError") : _T("DownloadComplet"));
	CHttpApi::Get_Query(ExeInfobase.logurl, downend);
	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::FileDownload(CString downloadlist)
{
	BOOL b = FALSE;
	if(xmlclone.GetXMLElementTagList(downloadlist))
	{
		b = TRUE;
		do 
		{
			XMLATTBUTE vecAttbute;
			xmlclone.GetAttbuteItem(vecAttbute);
			CString ph=_T("");
			CString webph=_T("");
			for (int deltype = 0; deltype < (int)vecAttbute.size(); deltype++)
			{
				if(vecAttbute[deltype].strAttrib.Compare(_T("ph"))==0)
					ph=vecAttbute[deltype].strValue;
				else if(vecAttbute[deltype].strAttrib.Compare(_T("webph"))==0)
					webph=vecAttbute[deltype].strValue;
			}
			if(xmlclone.SetNodeChildeList())
			{
				long chilelen=0;
				if(xmlclone.GetChildNodeListlen(chilelen))
				{
					CString DownloadUrl = ExeInfobase.webrooturl + _T("/");
					if(webph.GetLength())
					{
						DownloadUrl += webph + _T("/");
					}
					for (int i = 0; i < chilelen; i++)
					{
						IXMLDOMNode* pNode;
						CString downfilename;
						xmlclone.GetChildNode(i, &pNode);
						CMSXmlParser::GetNodeText(pNode, downfilename);

						TCHAR UpdateTemppath[MAX_PATH];
						memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
						PathAppend(UpdateTemppath, ExeInfobase.downloadfolder);
						PathAppend(UpdateTemppath, ph);
						PathAppend(UpdateTemppath, downfilename);

						b = httptest.HttpDownload(DownloadUrl+downfilename, UpdateTemppath);
						if(b==FALSE) break;
					}
				}
			}
			if(b==FALSE) break;
		} while (xmlclone.NextSelectNode());
	}
	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UpdateFile()
{
	BOOL b = FALSE;
	if(msxp.GetXMLElementTagList(_T("updatelist")))
	{
		if(msxp.SetNodeChildeList())
		{
			long chilelen=0;
			if(msxp.GetChildNodeListlen(chilelen))
			{
				for (int i = 0; i < chilelen; i++)
				{
					IXMLDOMNode* pNode;
					CString updatelist;
					msxp.GetChildNode(i, &pNode);
					CMSXmlParser::GetNodeText(pNode, updatelist);
					XMLATTBUTE vecAttbute;
					CMSXmlParser::GetAttbuteItem(pNode, vecAttbute);
					switch (GetUpdateType(vecAttbute[0].strValue))
					{
					case UpdateType::del:
						{
							UpdateDeleteFile(updatelist);
						}
						break;
					case UpdateType::add:
						{
							UpdateAddFile(updatelist);
						}
						break;
					case UpdateType::change:
						{
							UpdateChangeFile(updatelist);
						}
						break;
					}
				}
			}
		}
	}

	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UpdateDeleteFile(CString updatelist)
{
	BOOL b=FALSE;
	if(xmlclone.GetXMLElementTagList(updatelist))
	{
		do 
		{
			XMLATTBUTE vecAttbute;
			if(xmlclone.GetAttbuteItem(vecAttbute))
			{
				BOOL bDelAll = FALSE;
				CString ph=_T("");
				for (int deltype = 0; deltype < (int)vecAttbute.size(); deltype++)
				{
					if(vecAttbute[deltype].strAttrib.Compare(_T("type"))==0 &&
						vecAttbute[deltype].strValue.Compare(_T("all"))==0)
						bDelAll=TRUE;
					else if(vecAttbute[deltype].strAttrib.Compare(_T("ph"))==0)
						ph=vecAttbute[deltype].strValue;
				}
				if(bDelAll)
				{
					TCHAR FileDirctory[MAX_PATH];
					memset(FileDirctory, 0, MAX_PATH*sizeof(TCHAR));
					PathAppend(FileDirctory, ExeInfobase.exepath);
					PathAppend(FileDirctory, ph);
					vecFileStreamString mediafile;
					GAFileStream::DirectoryFileFind(FileDirctory, mediafile);
					for (int demd = 0; demd < (int) mediafile.size(); demd++)
					{
						GAFileStream::FileDelete(mediafile[demd]);
					}
				}
				else
				{
					if(xmlclone.SetNodeChildeList())
					{
						long chilelen=0;
						if(xmlclone.GetChildNodeListlen(chilelen))
						{
							for (int demd = 0; demd < chilelen; demd++)
							{
								IXMLDOMNode* pNode;
								CString deletefilename;
								xmlclone.GetChildNode(demd, &pNode);
								CMSXmlParser::GetNodeText(pNode, deletefilename);

								TCHAR Movepath[MAX_PATH];
								memset(Movepath, 0, MAX_PATH*sizeof(TCHAR));
								PathAppend(Movepath, ExeInfobase.exepath);
								PathAppend(Movepath, ph);
								PathAppend(Movepath, deletefilename);
								GAFileStream::FileDelete(Movepath);
							}
						}
					}
				}
				b=TRUE;
			}
		} while (xmlclone.NextSelectNode());
	}
	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UpdateAddFile(CString updatelist)
{
	BOOL b=FALSE;
	if(xmlclone.GetXMLElementTagList(updatelist))
	{
		do 
		{
			XMLATTBUTE vecAttbute;
			if(xmlclone.GetAttbuteItem(vecAttbute))
			{
				CString ph=_T("");
				for (int deltype = 0; deltype < (int)vecAttbute.size(); deltype++)
				{
					if(vecAttbute[deltype].strAttrib.Compare(_T("ph"))==0)
						ph=vecAttbute[deltype].strValue;
				}

				if(xmlclone.SetNodeChildeList())
				{
					long chilelen=0;
					if(xmlclone.GetChildNodeListlen(chilelen))
					{
						for (int ad = 0; ad < chilelen; ad++)
						{
							IXMLDOMNode* pNode;
							CString addfilename;
							xmlclone.GetChildNode(ad, &pNode);
							CMSXmlParser::GetNodeText(pNode, addfilename);

							TCHAR Movepath[MAX_PATH];
							memset(Movepath, 0, MAX_PATH*sizeof(TCHAR));
							PathAppend(Movepath, ExeInfobase.exepath);
							PathAppend(Movepath, ph);
							PathAppend(Movepath, addfilename);

							TCHAR UpdateTemppath[MAX_PATH];
							memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
							PathAppend(UpdateTemppath, ExeInfobase.downloadfolder);
							PathAppend(UpdateTemppath, ph);
							PathAppend(UpdateTemppath, addfilename);
							GAFileStream::FileMove(UpdateTemppath, Movepath);
						}
					}
				}
				b=TRUE;
			}
		} while (xmlclone.NextSelectNode());
	}
	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UpdateChangeFile(CString updatelist)
{
	BOOL b=FALSE;
	if(xmlclone.GetXMLElementTagList(updatelist))
	{
		do 
		{
			XMLATTBUTE vecAttbute;
			if(xmlclone.GetAttbuteItem(vecAttbute))
			{
				CString ph=_T("");
				for (int deltype = 0; deltype < (int)vecAttbute.size(); deltype++)
				{
					if(vecAttbute[deltype].strAttrib.Compare(_T("ph"))==0)
						ph=vecAttbute[deltype].strValue;
				}
				if(xmlclone.SetNodeChildeList())
				{
					long chilelen=0;
					if(xmlclone.GetChildNodeListlen(chilelen))
					{
						for (int demd = 0; demd < chilelen; demd++)
						{
							IXMLDOMNode* pNode;
							CString changefilename;
							xmlclone.GetChildNode(demd, &pNode);
							CMSXmlParser::GetNodeText(pNode, changefilename);

							TCHAR Movepath[MAX_PATH];
							memset(Movepath, 0, MAX_PATH*sizeof(TCHAR));
							PathAppend(Movepath, ExeInfobase.exepath);
							PathAppend(Movepath, ph);
							PathAppend(Movepath, changefilename);

							TCHAR UpdateTemppath[MAX_PATH];
							memset(&UpdateTemppath[0], 0, MAX_PATH*sizeof(TCHAR));
							PathAppend(UpdateTemppath, ExeInfobase.downloadfolder);
							PathAppend(UpdateTemppath, ph);
							PathAppend(UpdateTemppath, changefilename);
							GAFileStream::FileMove(UpdateTemppath, Movepath);

						}
					}
				}
				b=TRUE;
			}
		} while (xmlclone.NextSelectNode());
	}
	return b;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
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
		//실행시간 전송
		COleDateTime dateTime;
		dateTime = COleDateTime::GetCurrentTime();
		CString downstart;
		downstart.Format(_T("%s=%s:%d-%02d-%02d-%02d-%02d-%02d>>%s"),
			ExeInfobase.param,
			PCName,
			dateTime.GetYear(), dateTime.GetMonth(),
			dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond()
			,_T("DID_Execute_Complet"));
		CHttpApi::Get_Query(ExeInfobase.logurl, downstart);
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
	return ExeInfobase.logurl;
}

//--------------------------------------------------------------
//|
//|//Log Param
//|
//---------------------------------------------------------------
CString CMainGdiDlg::GetLogParam()
{
	return ExeInfobase.param;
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