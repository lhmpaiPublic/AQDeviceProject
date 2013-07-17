
#include "stdafx.h"
#include "DlgObject.h"
CDlgObject::CDlgObject()
{
}
CDlgObject::~CDlgObject()
{
	
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDlgObject::initDlgObject(HWND _hWnd, LPCTSTR infofile)
{
	hWnd = _hWnd;
	CString loadpatch=UIRoot+_T("\\")+infofile;
	CString loadubfoinfo=loadpatch+_T(".txt");
	//정보파일 Read
	vecFileStreamString DlgInfo;
	if(GAFileStream::CreateLineReadFile(loadubfoinfo, DlgInfo)==FALSE) return;
	//정보파일 파싱 객체 생성
	vector<CString> ObjectStrToken;
	UINT funckind;
	for (int i = 0; i < (int)DlgInfo.size(); i++)
	{
		ObjectStrToken.clear();
		funckind=0;
		CTypeChangHelp::Tokenize(DlgInfo[i].GetBuffer(0), ObjectStrToken);
		CTypeChangHelp::stringtoUINT(ObjectStrToken[0], funckind);
		switch (funckind)
		{
		case 0:
			{
				UINT xpos=0;
				UINT ypos=0;
				UINT cxpos=0;
				UINT cypos=0;
				UINT flashId=0;
				CTypeChangHelp::stringtoUINT(ObjectStrToken[1], flashId);
				CTypeChangHelp::stringtoUINT(ObjectStrToken[2], xpos);
				CTypeChangHelp::stringtoUINT(ObjectStrToken[3], ypos);
				CTypeChangHelp::stringtoUINT(ObjectStrToken[4], cxpos);
				CTypeChangHelp::stringtoUINT(ObjectStrToken[5], cypos);

				CFlashconAxWindow* wndFlash;
				wndFlash = new CFlashconAxWindow();
				CComPtr<IShockwaveFlash> spFlash;
				HRESULT hr = wndFlash->CreateAxControl(_hWnd, CRect(xpos, ypos, cxpos, cypos), _Module.get_m_hInst(), &spFlash);
				ATLASSERT(SUCCEEDED(hr));
				CString loadflashfile=loadpatch+_T("\\")+ObjectStrToken[6];
				spFlash->LoadMovie(0, _bstr_t(loadflashfile));
				spFlash->Rewind();
				spFlash->Play();
				wndFlash->
					SetAlpahTransparency(50)
					.SetTransparentKey(TRUE);
				flashlist[flashId]=wndFlash;
			}break;
		}
	}
}
//--------------------------------------------------------------
//|
//|//파괴
//|
//---------------------------------------------------------------
void CDlgObject::DestoryDlg()
{
	if(flashlist.IsEmpty()==FALSE)
	{
		POSITION pos = flashlist.GetStartPosition();
		while (pos)
		{
			FlashListPair flashpair = NULL;
			flashpair = flashlist.GetNext(pos);
			if(::IsWindow(flashpair->m_value->GetHwndHooked()))
				flashpair->m_value->DestroyWindow();
			delete flashpair->m_value;
		}
		//리스트에서 모두 삭제
		flashlist.RemoveAll();
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDlgObject::ShowPlay()
{

}