// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CServeManuDlg : public CDialogImpl<CServeManuDlg>, public CMessageFilter, public IDlgInterface
{
	CString imageloadinfo;
	CString imageload;
	BOOL aniFlag;
	DWORD aniTime;
	HWND hWnd;
	BOOL bDestoryFlag;
	UINT uCreateInfo;

	//Backgrand image
	CString strBackgrand;

	// CAtlMap 버튼 애니메이션 목록
	typedef CAtlMap<int,CSuperButton*> BtnList;
	typedef CAtlMap<int,CSuperButton*>::CPair* BtnListPair;
	BtnList btnlist;
	// CAtlMap static 애니메이션 목록
	typedef CAtlMap<int,CSuperStaticAnimation*> StaAniList;
	typedef CAtlMap<int,CSuperStaticAnimation*>::CPair* StaAniListPair;
	StaAniList staanilist;

	// CAtlMap static
	typedef CAtlMap<int,CSuperStatic*> StaList;
	typedef CAtlMap<int,CSuperStatic*>::CPair* StaListPair;
	StaList stalist;

	// CAtlMap static
	typedef CAtlMap<int,CSuperStaticGif*> StaGifList;
	typedef CAtlMap<int,CSuperStaticGif*>::CPair* StaGifListPair;
	StaGifList stagiflist;

	// CAtlMap static
	typedef CAtlMap<int,CSuperStaticDivide*> StaDivList;
	typedef CAtlMap<int,CSuperStaticDivide*>::CPair* StaDivListPair;
	StaDivList stadividelist;

	// CAtlMap media
	typedef CAtlMap<int,CDShowPlay1*> MediaList;
	typedef CAtlMap<int,CDShowPlay1*>::CPair* MediaListPair;
	MediaList mediaplaylist;

	// CAtlMap media
	typedef CAtlMap<int,CSuperStaticPush*> StaPushList;
	typedef CAtlMap<int,CSuperStaticPush*>::CPair* StaPushListPair;
	StaPushList stapushlist;
public:
	enum { IDD = IDD_SERVEDLG };

	BEGIN_MSG_MAP(CServeManuDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_LBUTTONUP(OnLButtonUp)
		MESSAGE_HANDLER(WM_MEDIATIMER, OnMediaEvent)
		MESSAGE_HANDLER(WM_MEDIAMESSAGE, OnMediaMessage)
		MSG_WM_DROPFILES(OnDropFiles)
		MESSAGE_HANDLER(WM_PAINT, OnPaint)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	//======================================================//
	//			
	//======================================================//
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)
	//생성자
	CServeManuDlg();
	~CServeManuDlg();
	//초기값 설정함수
	//Dlg 종료 함수
	BOOL DlgClose();
	//Dlg 초기화 
	//======================================================//
	//			초기화
	//======================================================//
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	LRESULT OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	BOOL PreTranslateMessage(MSG* pMsg);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnMouseMove(UINT nFlags, CPoint point);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	BOOL OnEraseBkgnd(CDCHandle dc);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnDropFiles(HDROP hDropInfo);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnLButtonDown(UINT nFlags, CPoint point);
	//
	LRESULT OnPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	////////////////////////////interface 재정의///////////////////////////////
	//Dlg 생성초기화 함수 uid는 string dlg 생성정보
	virtual void initDlg(UINT infouid, HWND _hWnd=NULL);
	//Dlg 생성 초기화(이미지파일 직접로딩)
	virtual void initDlg(LPCTSTR infoui, HWND _hWnd=NULL);
	//Dlg Show
	virtual void DlgShow(int nCmdShow, int _startImage=0);
	//이미지 선택
	virtual void ImageChange(int _ImageNum);
	//배경 애니메이션
	virtual void DrawAnimation();
	//생성 타임 가져오기
	virtual DWORD GetShowTime();
	//윈도우 SW_SHOW 인가
	virtual BOOL IsWindowShow();
	//파괴
	virtual void DestoryDlg();
	//모달 close
	virtual void ModalClose();
	//활성화 상태
	virtual BOOL isActive();
	//dlg 메시지
	virtual BOOL Msg(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0);
	//
	virtual void MediaStop();
	//
	virtual void MediaRun();
	//======================================================//
	//			
	//======================================================//
	LRESULT OnMediaEvent(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	//Up 상태에서 이벤트 발생
	void OnLButtonUp(UINT nFlags, CPoint point);
	//======================================================//
	//	USER 메시지 함수		
	//======================================================//
	LRESULT OnMediaMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
};
