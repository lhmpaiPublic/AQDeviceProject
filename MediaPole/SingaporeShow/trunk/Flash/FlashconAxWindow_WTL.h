#if !defined(__FLASHCONAXWINDOW_H__INCLUDED__)
#define __FLASHCONAXWINDOW_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "FlashconAxImpl.h"

using mhfx::CFlashconAxImplT;

class CFlashconAxWindow : public CWindowImpl<CFlashconAxWindow>, public CFlashconAxImplT<CFlashconAxWindow>
{
  typedef CWindowImpl<CFlashconAxWindow>      baseClass;
  typedef CFlashconAxImplT<CFlashconAxWindow> baseHookClass;

  BEGIN_MSG_MAP(CFlashconAxWindow)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CFlashconAxWindow)
    // Add message map entries here if you want to process them even before Flash ActivieX control handle them
    CHAIN_MSG_HOOK_MAP(baseHookClass)
  END_MSG_HOOK_MAP()

  ACTIVE_CHAIN_MSG_HOOK_MAP(baseHookClass)

public:
  // d'tor
  ~CFlashconAxWindow()
  {
    if(IsWindow())
      DestroyWindow();
  }

  // do not allow
protected:
  //
	inline HWND Create(HWND hWndParent, RECT& rcPos, LPCTSTR szWindowName = NULL,
			DWORD dwStyle = 0, DWORD dwExStyle = 0,
			UINT nID = 0, LPVOID lpCreateParam = NULL)
	{
    return baseClass::Create(hWndParent, rcPos, szWindowName, dwStyle, dwExStyle, nID, lpCreateParam);
	}
  //
	inline BOOL SubclassWindow(HWND hWnd)
	{
    return baseClass::SubclassWindow(hWnd);
	}
  //
	inline HWND UnsubclassWindow(BOOL bForce = FALSE)
	{
    return baseClass::UnsubclassWindow(bForce);
	}
  
  // overriding
public:
  HRESULT AttachAxControl(HWND hWnd, IShockwaveFlash ** ppFlash, IUnknown ** ppUnkContainer = NULL)
  {
    //
    // the order of message handled is dertermined by the order of subclassing here
    //
    // 1. CFlashconAxImplT<CFlashconAxWindow>'s message hook map
    // 2. Flash ActiveX control's message handler
    // 3. CWindowImpl<>-derived's message map
    //
    if(!baseClass::SubclassWindow(hWnd))
      return E_FAIL;
    
    return baseHookClass::AttachAxControl(hWnd, ppFlash, ppUnkContainer);
  }

};  // class CFlashconAxWindow : public CWindowImpl<CFlashconAxWindow, CEdit>, public CFlashconAxImplT<CFlashconAxWindow>

#endif  // #if !defined(__FLASHCONAXWINDOW_H__INCLUDED__)