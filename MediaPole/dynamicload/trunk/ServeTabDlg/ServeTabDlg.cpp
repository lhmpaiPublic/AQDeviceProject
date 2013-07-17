//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeTabDlg.h"
#define SERVETABDLG_LOOPTIME 21
CServeTabDlg::CServeTabDlg():
aniFlag(0),
aniTime(0),
bDestoryFlag(FALSE),
moveindex(0),
uCreateInfo(0),
backgrandimage(0)
{

}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeTabDlg::initDlg(UINT infouid, HWND _hWnd, UINT Msg)
{
	uCreateInfo=infouid;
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
	buttonAnimation();
}
//생성 타임 가져오기
DWORD CServeTabDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServeTabDlg::DestoryDlg()
{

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
LRESULT CServeTabDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	//메인 배경 이미지에 맞게  생성
	CString str;
	vector<CString> StrToken;
	UINT locationY;
	UINT btninfo1;
	UINT btninfo2;
	str.LoadString(hDynamicRcDll, uCreateInfo);
	CTypeChangHelp::Tokenize(str.GetBuffer(0), StrToken);

	CTypeChangHelp::stringtoUINT(StrToken[0], locationY);
	CTypeChangHelp::stringtoUINT(StrToken[1], backgrandimage);
	CTypeChangHelp::stringtoUINT(StrToken[2], btninfo1);
	CTypeChangHelp::stringtoUINT(StrToken[3], btninfo2);

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(backgrandimage,"PNG", hDynamicRcDll);
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);
	SetWindowPos(NULL,0,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	str=_T("");
	StrToken.clear();
	str.LoadString(hDynamicRcDll, btninfo1);
	CTypeChangHelp::Tokenize(str.GetBuffer(0), StrToken);
	
	CString btnclickinfo;
	vector<CString> btnclickToken;
	UINT btnid;
	//버튼 위치를 잡기위해 버튼 크기를 알아야 함
	CGdiPlusBitmapResource pBitmap1;
	CTypeChangHelp::stringtoUINT(StrToken[0], btnid);
	pBitmap1.Load(btnid,"PNG", hDynamicRcDll);
	CBitmap bit = pBitmap1.GetWinBitmap();
	bit.GetSize(Btnsize);
	for (int i=0; i < (int)StrToken.size(); i++)
	{
		UINT btnid;
		btnclickinfo=_T("");
		btnclickToken.clear();
		btnid=0;

		CSuperButton* pBtn=NULL;
		pBtn=new CSuperButton();
		CTypeChangHelp::stringtoUINT(StrToken[i], btnid);
		pBtn->Create(m_hWnd, CRect(0, Btnsize.cy*i, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, btnid);
		pBtn->initSuperButton(hDynamicRcDll, btnid);
		AniBtn1[i]=pBtn;
	}

	str=_T("");
	StrToken.clear();
	str.LoadString(hDynamicRcDll, btninfo2);
	CTypeChangHelp::Tokenize(str.GetBuffer(0), StrToken);

	for (int i=0; i < (int)StrToken.size(); i++)
	{

		btnclickinfo=_T("");
		btnclickToken.clear();
		btnid=0;

		CSuperButton* pBtn=NULL;
		pBtn=new CSuperButton();
		CTypeChangHelp::stringtoUINT(StrToken[i], btnid);
		pBtn->Create(m_hWnd, CRect(Btnsize.cx/3, Btnsize.cy*i, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, btnid);
		pBtn->initSuperButton(hDynamicRcDll, btnid);
		AniBtn2[i]=pBtn;
	}
	//NfcThread.Create(ThreadProcess, (LPVOID)this);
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
	if(NfcThread.IsRunning())
	{
		NfcThread.Release();
	}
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

	return 0;
}
LRESULT CServeTabDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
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
	if(++aniTime>90)
	{
		static int  xMove = 0;
		static int  yMove = 0;
		yMove+=9;
		BOOL anistop=0;
		HDWP hdwp = BeginDeferWindowPos(8);
		for(int i = 0; i <(int) AniBtn1.GetCount(); i++)
		{
			anistop =  (anistop+AniBtn1[(i+moveindex)%AniBtn1.GetCount()]->MoveYAnimation(hdwp, yMove))&0x01;
			anistop =  (anistop+AniBtn2[(i+moveindex)%AniBtn2.GetCount()]->MoveYAnimation(hdwp, yMove))&0x01;
		}
		EndDeferWindowPos(hdwp);
		if(anistop)
		{
			yMove=0; aniTime=0;
			HDWP hdwp1 = BeginDeferWindowPos(8);
			for(int i = 0; i < (int)AniBtn1.GetCount(); i++)
			{
				AniBtn1[(i+moveindex)%AniBtn1.GetCount()]->SetChangeYPos(hdwp1);
				AniBtn2[(i+moveindex)%AniBtn2.GetCount()]->SetChangeYPos(hdwp1);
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
DWORD WINAPI CServeTabDlg::ThreadProcess(LPVOID lpArg)
{
	CServeTabDlg *ServeTabDlg = (CServeTabDlg *)lpArg;
	while (ServeTabDlg->NfcThread.IsRunning()  && ServeTabDlg->NfcThread.WaitForThread(SERVETABDLG_LOOPTIME)==FALSE)
	{
		ServeTabDlg->buttonAnimation();
	}
	ServeTabDlg->NfcThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeTabDlg::OnEraseBkgnd(CDCHandle dc)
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