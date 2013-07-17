//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeManuDlg.h"
#define POPID_CLOSE		1005
CServeManuDlg::CServeManuDlg():
bDestoryFlag(FALSE),
uCreateInfo(0),
aniFlag(FALSE),
aniTime(0),
imageloadinfo(""),
imageload(""),
m_nCmdShow(-1)
{

}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeManuDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServeManuDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	imageload=UIRoot+_T("\\")+infoui+_T("\\");
	imageloadinfo=UIRoot+_T("\\")+infoui+_T(".txt");
}
//Dlg Show
void CServeManuDlg::DlgShow(int nCmdShow, int _startImage)
{
	if(m_nCmdShow!=nCmdShow)
	{
		m_nCmdShow=nCmdShow;
		ShowWindow(nCmdShow);
	}
}
//이미지 선택
void CServeManuDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServeManuDlg::DrawAnimation()
{
	if(staanilist.IsEmpty()) return;
	if(++aniTime>90)
	{
		BOOL anistop=0;
		POSITION pos = staanilist.GetStartPosition();
		while (pos)
		{
			StaAniListPair bitpair = NULL;
			bitpair = staanilist.GetNext(pos);
			anistop = bitpair->m_value->SetAnimation()|anistop;
		}
		if(anistop)
		{
			aniTime=0;
		}
	}
}
//생성 타임 가져오기
DWORD CServeManuDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServeManuDlg::DestoryDlg()
{

}
//모달 close
void CServeManuDlg::ModalClose()
{

}
//활성화 상태
BOOL CServeManuDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServeManuDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServeManuDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	//=============================================
	// 종료버튼
	//=============================================
	CloseBut.Create(m_hWnd, CRect(30, 10, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_CLOSE);
	//이미지(비트맵) 인자로 넘긴다
	CloseBut.initRgnSuperButton(IDB_XBTN, IDB_BTNMASK_1);

	ModifyStyle(0, WS_CLIPCHILDREN);

	vecFileStreamString ServeManuInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, ServeManuInfo)==FALSE) return 0;
	UINT locationX;
	UINT locationY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(ServeManuInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);

	strBackgrand=ServeManuInfo[1];
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);
	SetWindowPos(NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	vector<CString> ControlStrToken;
	UINT funckind;
	UINT xpos;
	UINT ypos;
	UINT CtrlId;
	for (int i = 2; i < (int)ServeManuInfo.size(); i++)
	{
		ControlStrToken.clear();
		funckind=0;
		xpos=0;
		ypos=0;
		CTypeChangHelp::Tokenize(ServeManuInfo[i].GetBuffer(0), ControlStrToken);
		CTypeChangHelp::stringtoUINT(ControlStrToken[0], funckind);
		CTypeChangHelp::stringtoUINT(ControlStrToken[1], xpos);
		CTypeChangHelp::stringtoUINT(ControlStrToken[2], ypos);
		CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
		switch (funckind)
		{
		case 0:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pBtn->initSuperButton(imageload+ControlStrToken[3]);
				btnlist[CtrlId]=pBtn;
			}break;
		case 1:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pBtn->initRgnSuperButton(imageload+ControlStrToken[3], imageload+ControlStrToken[4]);
				btnlist[CtrlId]=pBtn;
			}break;
		case 2:
			{
				CSuperStatic* pSta=NULL;
				pSta=new CSuperStatic();
				UINT imagecount=0;
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], TRUE);
				stalist[CtrlId]=pSta;
			}break;
		case 3:
			{
				CSuperStaticAnimation* pSta=NULL;
				pSta=new CSuperStaticAnimation();
				UINT imagecount=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], imagecount);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], imagecount, FALSE);
				staanilist[CtrlId]=pSta;
			}break;
		case 4:
			{
				CSuperStaticDivide* pSta=NULL;
				pSta=new CSuperStaticDivide();
				UINT imagecount=0;
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], imageload+ControlStrToken[4]);
				stadividelist[CtrlId]=pSta;
			}break;
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServeManuDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	//=============================================
	//  종료 버튼 제거
	//=============================================
	CloseBut.DestroyWindow();

	bDestoryFlag=TRUE;
	if(btnlist.IsEmpty()==FALSE)
	{
		POSITION pos = btnlist.GetStartPosition();
		while (pos)
		{
			BtnListPair bitpair = NULL;
			bitpair = btnlist.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		btnlist.RemoveAll();
	}
	if(staanilist.IsEmpty()==FALSE)
	{
		POSITION pos = staanilist.GetStartPosition();
		while (pos)
		{
			StaAniListPair bitpair = NULL;
			bitpair = staanilist.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		staanilist.RemoveAll();
	}
	if(stalist.IsEmpty()==FALSE)
	{
		POSITION pos = stalist.GetStartPosition();
		while (pos)
		{
			StaListPair bitpair = NULL;
			bitpair = stalist.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stalist.RemoveAll();
	}
	if(stadividelist.IsEmpty()==FALSE)
	{
		POSITION pos = stadividelist.GetStartPosition();
		while (pos)
		{
			StaDivListPair bitpair = NULL;
			bitpair = stadividelist.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stadividelist.RemoveAll();
	}
	return 0;
}
LRESULT CServeManuDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	if(nID == POPID_CLOSE)
	{
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		GetParent().PostMessage(WM_COMMAND, wparam);
	}
	else
	{
		GetParent().PostMessage(WM_SERVEDLGMANUMESSAGE, nID);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	// create memory DC
	dc.SetBkColor(RGB(255,0,0));
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(dc.m_hDC);
	CBitmapHandle pOldBitmap;

	SIZE bmSize;
	backimage.GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(backimage);
	dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	pMemDC -> SelectBitmap(pOldBitmap);
	delete pMemDC;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
}