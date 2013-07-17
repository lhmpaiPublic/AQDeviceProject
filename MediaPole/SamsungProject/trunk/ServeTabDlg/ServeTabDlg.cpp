//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeTabDlg.h"
CServeTabDlg::CServeTabDlg():
aniFlag(0),
aniTime(0),
aniStop(0),
bDestoryFlag(FALSE),
moveindex(0),
uCreateInfo(0),
imageloadinfo(""),
imageload("")
{

}
CServeTabDlg::~CServeTabDlg()
{
}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeTabDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServeTabDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	imageload=UIRoot+_T("\\")+infoui+_T("\\");
	imageloadinfo=UIRoot+_T("\\")+infoui+_T(".txt");
}
//Dlg Show
void CServeTabDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServeTabDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServeTabDlg::DrawAnimation()
{
	if(aniFlag!=0)
	{
		buttonAnimation();
	}
}
//생성 타임 가져오기
DWORD CServeTabDlg::GetShowTime()
{
	return 0;
}
//윈도우 SW_SHOW 인가
BOOL CServeTabDlg::IsWindowShow()
{
	return FALSE;
}
//파괴
void CServeTabDlg::DestoryDlg()
{
	if(AniBtn1.IsEmpty()==FALSE)
	{
		POSITION pos = AniBtn1.GetStartPosition();
		while (pos)
		{
			BtnAnimationPair bitpair = NULL;
			bitpair = AniBtn1.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		AniBtn1.RemoveAll();
	}
	if(AniBtn2.IsEmpty()==FALSE)
	{
		POSITION pos = AniBtn2.GetStartPosition();
		while (pos)
		{
			BtnAnimationPair bitpair = NULL;
			bitpair = AniBtn2.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		AniBtn2.RemoveAll();
	}
	//자신의 윈도우 파괴
	DestroyWindow();
}
//모달 close
void CServeTabDlg::ModalClose()
{

}
//활성화 상태
BOOL CServeTabDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServeTabDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServeTabDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	ModifyStyle(0, WS_CLIPCHILDREN|WS_CHILDWINDOW);

	vecFileStreamString ServeTabInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, ServeTabInfo)==FALSE) return 0;
	UINT locationX;
	UINT locationY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(ServeTabInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);

	strBackgrand=ServeTabInfo[1];
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+ServeTabInfo[1]).GetBuffer(0));
 	CBitmap backimage = pBitmap.GetWinBitmap();
 	SIZE bmSize;
 	backimage.GetSize(bmSize);
 	SetWindowPos(NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

// 	//메인 배경 이미지에 맞게  생성
	vector<CString> ItemToken;
	vector<CString> ItemidToken;
	CTypeChangHelp::Tokenize(ServeTabInfo[2].GetBuffer(0), ItemToken);
	CTypeChangHelp::Tokenize(ServeTabInfo[3].GetBuffer(0), ItemidToken);

	//버튼 위치를 잡기위해 버튼 크기를 알아야 함
	pBitmap.FileLoad((imageload+ItemToken[0]).GetBuffer(0));
	CBitmap btnimage = pBitmap.GetWinBitmap();
	SIZE bmbtnSize;
	btnimage.GetSize(bmbtnSize);
	for (int i=0; i < (int)ItemToken.size(); i++)
	{
		UINT btnid;
		btnid=0;
		CTypeChangHelp::stringtoUINT(ItemidToken[i], btnid);

		CSuperButton* pBtn=NULL;
		pBtn=new CSuperButton();
		pBtn->Create(m_hWnd, CRect(0, bmbtnSize.cy*i, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, btnid);
		pBtn->initSuperButton(imageload+ItemToken[i]);
		AniBtn1[i]=pBtn;
	}
	ItemToken.clear();
	ItemidToken.clear();
	CTypeChangHelp::Tokenize(ServeTabInfo[4].GetBuffer(0), ItemToken);
	CTypeChangHelp::Tokenize(ServeTabInfo[5].GetBuffer(0), ItemidToken);
	for (int i=0; i < (int)ItemToken.size(); i++)
	{

		UINT btnid;
		btnid=0;
		CTypeChangHelp::stringtoUINT(ItemidToken[i], btnid);

		CSuperButton* pBtn=NULL;
		pBtn=new CSuperButton();
		pBtn->Create(m_hWnd, CRect(bmbtnSize.cx/3, bmbtnSize.cy*i, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, btnid);
		pBtn->initSuperButton(imageload+ItemToken[i]);
		AniBtn2[i]=pBtn;
	}
	vector<CString> AniToken;
	AniToken.clear();
	CTypeChangHelp::Tokenize(ServeTabInfo[6].GetBuffer(0), AniToken);
	CTypeChangHelp::stringtoUINT(AniToken[0], aniFlag);
	CTypeChangHelp::stringtoUINT(AniToken[1], aniStop);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServeTabDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	bDestoryFlag=TRUE;

	return 0;
}
LRESULT CServeTabDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeTabDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeTabDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeTabDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_SERVEDLGTABMESSAGE, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
void CServeTabDlg::buttonAnimation()
{
	if(++aniTime>aniStop)
	{
		static int  xMove = 0;
		static int  yMove = 0;
		yMove+=9;
		BOOL anistop=0;
		HDWP hdwp1 = BeginDeferWindowPos(AniBtn1.GetCount()+AniBtn2.GetCount());
		for(int i = 0; i <(int) AniBtn1.GetCount(); i++)
		{
			anistop =  (anistop+AniBtn1[(i+moveindex)%AniBtn1.GetCount()]->MoveYAnimation(hdwp1, yMove))&0x01;
		}
		for(int i = 0; i <(int) AniBtn2.GetCount(); i++)
		{
			anistop =  (anistop+AniBtn2[(i+moveindex)%AniBtn2.GetCount()]->MoveYAnimation(hdwp1, yMove))&0x01;
		}
		EndDeferWindowPos(hdwp1);
		if(anistop)
		{
			yMove=0; aniTime=0;
			HDWP hdwp1 = BeginDeferWindowPos(AniBtn1.GetCount()+AniBtn2.GetCount());
			for(int i = 0; i < (int)AniBtn1.GetCount(); i++)
			{
				AniBtn1[(i+moveindex)%AniBtn1.GetCount()]->SetChangeYPos(hdwp1, AniBtn1.GetCount()-1);
			}
			for(int i = 0; i < (int)AniBtn2.GetCount(); i++)
			{
				AniBtn2[(i+moveindex)%AniBtn2.GetCount()]->SetChangeYPos(hdwp1, AniBtn2.GetCount()-1);
			}
			EndDeferWindowPos(hdwp1);
			++moveindex%=AniBtn1.GetCount();
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeTabDlg::OnEraseBkgnd(CDCHandle dc)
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