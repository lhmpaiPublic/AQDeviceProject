//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "../QRCode/qrencoder.h"
#include "../QRCode/QRCode.h"
#include "ServePopDlg.h"

#define POPID_STATICIMAGE 1000
#define POPID_GIGIMAGE    1001
#define POPID_QRCODE		1002
#define POPID_CLOSE		1005
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServePopDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid; bDestoryFlag=FALSE;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServePopDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	popimage=infoui;
}
//Dlg Show
void CServePopDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServePopDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServePopDlg::DrawAnimation()
{

}
//생성 타임 가져오기
DWORD CServePopDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServePopDlg::DestoryDlg()
{

}
//모달 close
void CServePopDlg::ModalClose()
{
	if(bDestoryFlag==FALSE)
		PostMessage(WM_CLOSE);
	bDestoryFlag=TRUE;
}
//활성화 상태
BOOL CServePopDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServePopDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServePopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	int iX  = GetSystemMetrics(SM_CXSCREEN);
	int iY  = GetSystemMetrics(SM_CYSCREEN);

	vector<CString> ImgToken;
	CTypeChangHelp::Tokenize(popimage.GetBuffer(0), ImgToken);

	if(ImgToken.size()>=3 && ImgToken[3]!=_T("0"))
	{
		UINT QRStringNum;
		if(CTypeChangHelp::stringtoUINT(ImgToken[3], QRStringNum))
		{
			if(QRValue[QRStringNum].Compare(_T(""))!=0)
			{
				CBitmapHandle bit;
				CQRCode qrcd;
				qrcd.encode(QRValue[QRStringNum], bit);
				UINT QRXpos;
				UINT QRYpos;
				CTypeChangHelp::stringtoUINT(ImgToken[1], QRXpos);
				CTypeChangHelp::stringtoUINT(ImgToken[2], QRYpos);

				SIZE qrbmSize;
				bit.GetSize(qrbmSize);
				int qrX = QRXpos - (qrbmSize.cx/2);
				int qrY = QRYpos - (qrbmSize.cy/2);
				QRCode.Create(m_hWnd, CRect(qrX, qrY, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_QRCODE);
				QRCode.initSuperStatic(bit, TRUE);
				bit.DeleteObject();
			}
		}
	}
	pPopItem.Create(m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_STATICIMAGE);
	pPopItem.initSuperStatic(UIRoot+_T("\\")+ImgToken[0], TRUE);
	pPopItem.EnableWindow(FALSE);

	if(ImgToken.size()>5 && ImgToken[5]!=_T("0"))
	{
		UINT xpos=0;
		UINT ypos=0;
		CTypeChangHelp::stringtoUINT(ImgToken[5], xpos);
		CTypeChangHelp::stringtoUINT(ImgToken[6], ypos);
		PopClose.Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_CLOSE);
		PopClose.initSuperButton(UIRoot+_T("\\")+ImgToken[7]);
	}

	CSize bmSize = pPopItem.GetImageSize();
// 	pGifSub.Create(m_hWnd, CRect(0, bmSize.cy, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_GIGIMAGE);
// 	if (pGifSub.m_hWnd)
// 	{
// 		m_wndBanner.SubclassWindow(pGifSub.m_hWnd);
// 		if (m_wndBanner.Load(UIRoot+_T("\\")+ImgToken[1]))
// 			m_wndBanner.Draw();
// 	};
// 	CSize gifsize = m_wndBanner.GetSize();
	SetWindowPos(NULL,0,iY-(bmSize.cy),bmSize.cx , bmSize.cy ,SWP_SHOWWINDOW);

	bDestoryFlag=FALSE;
	dwTimeOutContent=0;
	if(ImgToken.size()>=4 && ImgToken[4]!=_T("0"))
	{
		CTypeChangHelp::stringtoUINT(ImgToken[4], dwTimeOutContent);
		// 	//종료 타이머
		if(dwTimeOutContent)
		{
			m_Timer.SetTimerOwner(this); 
			if(!m_Timer.SetInterval(dwTimeOutContent)) 
			{ 
				return TRUE; 
			} 
			m_Timer.SetCount(1); 
			m_Timer.StartTimer(); 
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnMMTimer(UINT uID)
{
	m_Timer.StopTimer();
	ModalClose();
}
LRESULT CServePopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	m_Timer.StopTimer();
	EndDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServePopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
// 	RECT rc;
// 	GetClientRect(&rc);
// 	if(rc.top+100>point.y)
// 		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
// 	if(point.x<50 && point.y < 50)
// 	{
// 		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
// 		GetParent().PostMessage(WM_COMMAND, wparam);
// 	}
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServePopDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	// unregister message filtering and idle updates
	//m_wndBanner.UnLoad();
	//m_wndBanner.UnsubclassWindow();
	if(QRCode.IsWindow())
		QRCode.DestroyWindow();
	if(pPopItem.IsWindow())
		pPopItem.DestroyWindow();
	if(PopClose.IsWindow())
		PopClose.DestroyWindow();
	//pGifSub.DestroyWindow();
	bDestoryFlag=TRUE;
	if(dwTimeOutContent)
		m_Timer.StopTimer();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnLButtonDown(UINT nFlags, CPoint point)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch (nID)
	{
	case POPID_CLOSE:
		{
			ModalClose();
		}
		break;
	}
	
}