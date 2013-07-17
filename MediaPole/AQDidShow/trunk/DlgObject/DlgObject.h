// DlgObject.h

#ifndef __DLGOBJECT_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __DLGOBJECT_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CDlgObject
{
	HWND hWnd;
	//Flash °´Ã¼
	// CAtlMap 
	typedef CAtlMap<int,CFlashconAxWindow*> FlashList;
	typedef CAtlMap<int,CFlashconAxWindow*>::CPair* FlashListPair;
	FlashList flashlist;
public:
	CDlgObject();
	~CDlgObject();
	//--------------------------------------------------------------
	//|
	//---------------------------------------------------------------
	void initDlgObject(HWND _hWnd, LPCTSTR infofile);
	//--------------------------------------------------------------
	//|
	//---------------------------------------------------------------
	void DestoryDlg();
	//--------------------------------------------------------------
	//|
	//---------------------------------------------------------------
	void ShowPlay();
};

#endif//__DLGOBJECT_B7A15A9D01DC403996FC45F7F92F52D3_H__
