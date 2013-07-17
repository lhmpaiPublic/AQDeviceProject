//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeManuDlg.h"
#define SERVEMANUDLG_LOOPTIME 21
CServeManuDlg::CServeManuDlg():
bDestoryFlag(FALSE),
uCreateInfo(0),
aniFlag(0),
aniTime(0)
{

}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeManuDlg::initDlg(UINT infouid, HWND _hWnd, UINT Msg)
{
	uCreateInfo=infouid;
}
//Dlg Show
void CServeManuDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServeManuDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServeManuDlg::DrawAnimation()
{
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

LRESULT CServeManuDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	//메인 배경 이미지에 맞게  생성
	CString str;
	vector<CString> StrToken;
	UINT locationY;
	str.LoadString(hDynamicRcDll, uCreateInfo);
	CTypeChangHelp::Tokenize(str.GetBuffer(0), StrToken);

	CTypeChangHelp::stringtoUINT(StrToken[0], locationY);
	CTypeChangHelp::stringtoUINT(StrToken[1], backgrandimage);

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(backgrandimage,"PNG", hDynamicRcDll);
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);
	SetWindowPos(NULL,0,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	
	CString Controlstr;
	UINT Controlstruint;
	vector<CString> ControlStrToken;
	UINT funckind;
	UINT xpos;
	UINT ypos;
	UINT ControlImageuid;
	UINT ControlMaskuid;
	for (int i = 2; i < (int)StrToken.size(); i++)
	{
		Controlstr=_T("");
		Controlstruint=0;
		ControlStrToken.clear();
		funckind=0;
		xpos=0;
		ypos=0;
		ControlImageuid=0;
		ControlMaskuid=0;
		CTypeChangHelp::stringtoUINT(StrToken[i], Controlstruint);
		Controlstr.LoadString(hDynamicRcDll, Controlstruint);
		CTypeChangHelp::Tokenize(Controlstr.GetBuffer(0), ControlStrToken);
		CTypeChangHelp::stringtoUINT(ControlStrToken[0], funckind);
		CTypeChangHelp::stringtoUINT(ControlStrToken[1], xpos);
		CTypeChangHelp::stringtoUINT(ControlStrToken[2], ypos);
		CTypeChangHelp::stringtoUINT(ControlStrToken[3], ControlImageuid);
		CTypeChangHelp::stringtoUINT(ControlStrToken[4], ControlMaskuid);
		switch (funckind)
		{
		case 0:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, ControlImageuid);
				pBtn->initSuperButton(hDynamicRcDll, ControlImageuid);
				btnlist[ControlImageuid]=pBtn;
			}break;
		case 1:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, ControlImageuid);
				pBtn->initRgnSuperButton(hDynamicRcDll, ControlImageuid, ControlMaskuid);
				btnlist[ControlImageuid]=pBtn;
			}break;
		case 2:
			{
				CSuperStaticAnimation* pSta=NULL;
				pSta=new CSuperStaticAnimation();
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, ControlImageuid);
				pSta->initSuperStatic(hDynamicRcDll, ControlImageuid, ControlMaskuid, FALSE);
				staanilist[ControlImageuid]=pSta;
			}break;
		case 3:
			{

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
	GetParent().PostMessage(WM_SERVEDLGMANUMESSAGE, nID);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(backgrandimage,"PNG", hDynamicRcDll);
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
