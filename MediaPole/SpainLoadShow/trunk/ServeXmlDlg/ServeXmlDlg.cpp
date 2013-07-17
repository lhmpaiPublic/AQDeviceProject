//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeXmlDlg.h"
CServeXmlDlg::CServeXmlDlg():
bDestoryFlag(FALSE),
uCreateInfo(0),
aniFlag(FALSE),
aniTime(0),
imageloadinfo(""),
imageload("")
{

}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeXmlDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServeXmlDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	imageload=UIRoot+_T("\\")+infoui+_T("\\");
	imageloadinfo=UIRoot+_T("\\")+infoui+_T(".txt");
}
//Dlg Show
void CServeXmlDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServeXmlDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServeXmlDlg::DrawAnimation()
{
}
//생성 타임 가져오기
DWORD CServeXmlDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServeXmlDlg::DestoryDlg()
{

}
//모달 close
void CServeXmlDlg::ModalClose()
{

}
//활성화 상태
BOOL CServeXmlDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServeXmlDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServeXmlDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	ModifyStyle(0, WS_CLIPCHILDREN);

	vecFileStreamString ServeXmlInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, ServeXmlInfo)==FALSE) return 0;
/************************Utube UI 구성 데이터 다운로드 및 파싱*************************************************************/
// 	CString xmldownload = imageload+ServeXmlInfo[0];
// 	URLDownloadToFile(NULL, ServeXmlInfo[1], xmldownload, 0, NULL);
// 	CMarkup xmlparser;
// 	xmlparser.Load(xmldownload.GetBuffer(0));
// 	CString mediaplayer[4];
// 	CString mediathumbnail;
// 	CString jpgdownload;
// 	int loop = 0;
// 	vector<CString> jpgToken;
// 	CTypeChangHelp::Tokenize(ServeXmlInfo[2].GetBuffer(0), jpgToken);
// 	while (loop<(int)jpgToken.size() && xmlparser.FindChildElem(_T("entry")) )
// 	{
// 		xmlparser.IntoElem();
// 		bool b = xmlparser.FindChildElem( _T("media:group"));
// 		if(b)
// 		{
// 			xmlparser.IntoElem();
// 			b = xmlparser.FindChildElem( _T("media:player"));
// 			mediaplayer[loop] = xmlparser.GetChildAttrib(_T("url"));
// 			b = xmlparser.FindChildElem( _T("media:thumbnail"));
// 			jpgdownload.Format(_T("%s%s"),imageload, jpgToken[loop]);
// 			mediathumbnail = xmlparser.GetChildAttrib(_T("url"));
// 			URLDownloadToFile(NULL, mediathumbnail.GetBuffer(0), jpgdownload.GetBuffer(0), 0, NULL);
// 			xmlparser.OutOfElem();
// 		}
// 		xmlparser.OutOfElem();
// 		loop++;
// 	}

	UINT locationX;
	UINT locationY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(ServeXmlInfo[3].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);

	strBackgrand=ServeXmlInfo[4];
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
	for (int i = 5; i < (int)ServeXmlInfo.size(); i++)
	{
		ControlStrToken.clear();
		funckind=0;
		xpos=0;
		ypos=0;
		CTypeChangHelp::Tokenize(ServeXmlInfo[i].GetBuffer(0), ControlStrToken);
		CTypeChangHelp::stringtoUINT(ControlStrToken[0], funckind);
		CTypeChangHelp::stringtoUINT(ControlStrToken[1], xpos);
		CTypeChangHelp::stringtoUINT(ControlStrToken[2], ypos);
		switch (funckind)
		{
		case 0:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pBtn->initSuperButton(imageload+ControlStrToken[3]);
				btnlist[CtrlId]=pBtn;
			}break;
		case 1:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pBtn->initRgnSuperButton(imageload+ControlStrToken[3], imageload+ControlStrToken[4]);
				btnlist[CtrlId]=pBtn;
			}break;
		case 2:
			{
				CSuperStatic* pSta=NULL;
				pSta=new CSuperStatic();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], TRUE);
				stalist[CtrlId]=pSta;
			}break;
		case 3:
			{
				CSuperStaticAnimation* pSta=NULL;
				pSta=new CSuperStaticAnimation();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], imageload+ControlStrToken[4], FALSE);
				staanilist[CtrlId]=pSta;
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
LRESULT CServeXmlDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
	return 0;
}
LRESULT CServeXmlDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeXmlDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeXmlDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeXmlDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	if(staanilist.IsEmpty()==FALSE && staanilist.Lookup(nID)!=NULL)
	{
		GetParent().PostMessage(WM_SERVEDLGMANUMESSAGE, staanilist[nID]->GetImageID());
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
BOOL CServeXmlDlg::OnEraseBkgnd(CDCHandle dc)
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
void CServeXmlDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
}