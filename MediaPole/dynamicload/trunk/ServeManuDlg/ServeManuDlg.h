// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CServeManuDlg : public CDialogImpl<CServeManuDlg>, public CMessageFilter, public ITabDlgInterface
{
	DWORD aniFlag;
	DWORD aniTime;
	HWND hWnd;
	BOOL bDestoryFlag;
	UINT uCreateInfo;

	//Backgrand image
	UINT backgrandimage;

	// CAtlMap 버튼 애니메이션 목록
	typedef CAtlMap<int,CSuperButton*> BtnList;
	typedef CAtlMap<int,CSuperButton*>::CPair* BtnListPair;
	BtnList btnlist;
	// CAtlMap 버튼 애니메이션 목록
	typedef CAtlMap<int,CSuperStaticAnimation*> StaAniList;
	typedef CAtlMap<int,CSuperStaticAnimation*>::CPair* StaAniListPair;
	StaAniList staanilist;

public:
	enum { IDD = IDD_SERVEDLG };

	BEGIN_MSG_MAP(CServeManuDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		MSG_WM_MOUSEMOVE(OnMouseMove)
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

	////////////////////////////interface 재정의///////////////////////////////
	//Dlg 생성초기화 함수 uid는 string dlg 생성정보
	virtual void initDlg(UINT infouid, HWND _hWnd=NULL, UINT Msg=0);
	//Dlg Show
	virtual void DlgShow(int nCmdShow, int _startImage=0);
	//이미지 선택
	virtual void ImageChange(int _ImageNum);
	//배경 애니메이션
	virtual void DrawAnimation();
	//생성 타임 가져오기
	virtual DWORD GetShowTime();
	//파괴
	virtual void DestoryDlg();
	//모달 close
	virtual void ModalClose();
	//활성화 상태
	virtual BOOL isActive();
};
