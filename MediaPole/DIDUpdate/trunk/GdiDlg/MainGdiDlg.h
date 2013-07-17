
#ifndef __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMainGdiDlg
{
	static enum UpdateFlage{
		updateflage_normal = 0x01,
		updateflage_update = 0x02,
		updateflage_waitting = 0x03,
		updateflage_excute = 0x04,
		updateflage_complete = 0x05
	};
	typedef struct _ExeBase
	{
		CString version;
		CString exe;
		CString exepath;
		CString webrooturl;
		CString webinfofile;
		CString downloadfolder;
		CString hostname;
		CString logurl;
		CString param;
		CString updatetime;
	}EXEBASE;
	EXEBASE ExeInfobase;
//////////////////////////////////////////////////////////////////////////////////////////////

	CHttpApi httptest;

	CThread ProcCheckThread;
	//
	CThread UpdateThread;
	//
	static WORD updateflage;
//////////////////////////////////////////////////////////////////////////////////////////////
	//------------ Process State Check ---------------------------//
	//COleDateTime execallTime;
	BOOL bProcExecute;
	BOOL bPostMessage;
	BOOL bUpdateExcute;

	//로컬 Update info 객체
	CMSXmlParser updatexmlinfo;
	//Web Update info 객체
	CMSXmlParser msxp;
	//Web Update clone하기 위한 객체
	CMSXmlParser xmlclone;
public:
	//생성자
	CMainGdiDlg();
	//소멸자
	~CMainGdiDlg();
	//실행파일 경로
	static CString ExeLocalPath;
private:
	HWND hWnd;
	UINT backimageid;
	CString backText;
	int updateint;

	//10분 단위로 페이지 호출(프로세서가 살아있는가를 체크)
	DWORD dwDidCheckTime;

	//Update를 일정한 시간 마다 접속한다
	DWORD dwUpdateCheckTime;

	//컴퓨터 네임
	static CString PCName;
public:
	//======================================================//
	//			일반 함수
	//======================================================//
	//그림을 다시 그리기 위해서 호출
	virtual void MainGdiinvalidateRect(CRect* Rc, BOOL bErase);

	//
	void DebugEditCall(CString str);
	//=======================================================//
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	//=================스래드 함수===========================//
	void ProcCheckLoopFunction();

	static DWORD WINAPI ProcCheckProcess(LPVOID lpArg);

	void UpdateLoopFunction();

	static DWORD WINAPI UpdateProcess(LPVOID lpArg);
	//======================================================//
	//			변수
	//======================================================//


	//======================================================//
	//			인터페이스 선언 재 정의 함수
	//======================================================//
	//클래스에 있는 객체 메모리 해제
	virtual void ControlDestroy();
	//Dlg 클래스 초기화
	virtual void initDlg(HWND _hWnd);
	//버튼 클릭 메시지(버튼 클릭 전체)
	virtual BOOL ButtonClickedMessage(UINT uNotifyCode, int nID);

	//메인 이벤트 메시지 SendMessage, PostMessage
	virtual BOOL MainDlgUserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

	//
	void MainDlgPostMessage(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0);
	//
	void MainDlgSendMessage(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0);

	//
	UINT GetBkImage();
	//
	CString GetBkText();
	//
	void SetBkText(CString str);
	//감시할 exe 파일 이름
	CString GetSpyExeText();
	//서버 log 전송 url
	CString GetServerLogUrl();
	//Log Param
	CString GetLogParam();
	//PC Name
	static CString GetPcName();
	//
	BOOL GetLocalIPAddr();
//////////////////////////////////////////////////////////////////////////////////////////////
	//------------ Web Update ---------------------------//
	//초기화
	BOOL initUpdate();
	//업데이트 파일을 재 로딩(업데이트 완료 시 정보파일이 업데이트 될 경우 생각)
	BOOL ReLoadUpdateFile();
	//정보 파일 체크 및 파일 다운로드
	//
	BOOL UpdateFileDownload();
	//
	BOOL FileDownload(CString downloadlist);

	//
	BOOL UpdateFile();
	//
	BOOL UpdateDeleteFile(CString updatelist);
	//
	BOOL UpdateAddFile(CString updatelist);
	//
	BOOL UpdateChangeFile(CString updatelist);

//////////////////////////////////////////////////////////////////////////////////////////////
	//------------ Process State Check ---------------------------//
	//실행 DID 프로세서가 정상작동 상태 감시
	void FindProcess();
	//실행 DID 프로세서를 실행 시킨다
	BOOL ActiveExe(LPCTSTR ex);
	//
	void AtomSendMessage(LPCTSTR win, LPCTSTR senddata, WORD flag);
};
#endif// __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
