/*
 *
 *  @brief    WIN32 wrapper for Macromedia's Shockwave Flash ActiveX control
 *            with alpha transparency support (WIN2K or higher)
 *
 *	@author   JaeWook Choi
 *	@version  0.93
 *
 *  @reference
 *
 *  1. Guideline how to make Flashcon (Korean)
 *    ( http://www.devpia.com/Forum/BoardView.aspx?no=7144&ref=7144&page=3&forumname=vc_lec&stype= )
 *
 *  2. How to add ATL control containment support to any window in Visual C++
 *    ( http://support.microsoft.com/kb/192560/ )
 *
 *  3. How to add ActiveX controls to an ATL composite control programmatically in Visual C++
 *    ( http://support.microsoft.com/default.aspx?scid=kb;en-us;218442 )
 *
 *  4. Per Pixel Alpha Blend
 *    ( http://codeproject.com/gdi/pxalphablend.asp )
 *
 *  5. CreateRegionFromFile
 *    ( http://www.codeproject.com/gdi/coolrgn.asp )
 *
 *  @history
 *    0.93 (09.28.2005) - Added supports for OSs which does not have the layered window (WS_EX_LAYERED) capability such as Win98
 *    0.92 (09.26.2005) - Added Drag and Move support (Pressing and holding DragMove key allows user to move Flash around)
 *                      - Changed to use ScopeGuard instead of my own AutoMateEx class
 *    0.91 (09.24.2005) - Added TransparentKey setting. When it is set, user can't close the flash nor select it with the mouse
 *    0.90 (09.23.2005) - Initial release
 *
 *
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */
#if !defined(__FLASHCONAXIMPL_H__INCLUDED__)
#define __FLASHCONAXIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

////////////////////////////////////////////////////////////////////////////////////////////////////

//#if _WIN32_WINNT < 0x0500
//#pragma message("REMINDER : Layered Windows support requires Windows 2000 or higher.")
//#endif  // #if _WIN32_WINNT < 0x0500

////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ATLDEF_H__
// AtlAxWinInit is implemented in Atl.dll
#pragma comment(lib, "atl.lib")
#pragma message("Linking to 'atl.lib'")
#include <atldef.h>
#define _ATL_DLL_IMPL
#include <atliface.h>
#endif  // #ifndef __ATLDEF_H__

// ATL projects built for MinDependency need Atl.dll if the projects use ATL control containment code in Visual C++ 6.0
// ( http://support.microsoft.com/kb/244955/ )

////////////////////////////////////////////////////////////////////////////////////////////////////

// AlphaBlend() API
#pragma comment(lib, "Msimg32.lib")

////////////////////////////////////////////////////////////////////////////////////////////////////

// WIN32 instance subclassing
#include "MessageHook.h"
using mhfx::CMessageHookImplT;

namespace mhfx
{

#include "ScopeGuard.h"

///////////////////////////////////////////////////////////////////////////////////////////////////

// clsid
static const CLSID CLSID_ShockwaveFlash = { 0xD27CDB6E, 0xAE6D, 0x11CF, { 0x96, 0xB8, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
// clsid string
static LPCWSTR szCLSID_ShockwaveFlash = L"{D27CDB6E-AE6D-11cf-96B8-444553540000}";

////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef WS_EX_LAYERED
#define WS_EX_LAYERED           0x80000 
#endif  // #ifndef WS_EX_LAYERED

#ifndef ULW_ALPHA
#define ULW_ALPHA               0x00000002
#endif  // #ifndef ULW_ALPHA

#define SHIFTED            0x8000

////////////////////////////////////////////////////////////////////////////////////////////////////

using ShockwaveFlashObjects::IShockwaveFlash;
//
// error C2653: 'ShockwaveFlashObjects' : is not a class or namespace name
//
// #import "%SystemRoot%/system32/Macromed/Flash/Flash.ocx"
//
// , where %SystemRoot% is the window install directory

////////////////////////////////////////////////////////////////////////////////////////////////////

template<class T>
class CFlashconAxImplT : public CMessageHookImplT<T, CFlashconAxImplT<T> >
{
  typedef CMessageHookImplT<T, CFlashconAxImplT<T> > baseHookClass;

  // typedef UpdateLayeredWindow()
  typedef BOOL (WINAPI * lpfnUpdateLayeredWindow)(HWND, HDC, POINT *, SIZE *, HDC, POINT *, COLORREF, BLENDFUNCTION *, DWORD);

  // data members
private:
  //
  lpfnUpdateLayeredWindow m_pfnUpdateLayeredWindow;
  //
  IShockwaveFlash * m_pSF;
  //
  IViewObject * m_pVO;
  //
  bool m_bUseWindowless;
  // 0 (transparent) ~ 100 (opaque)
  BYTE m_bySourceConstantAlpha;
  //
  bool m_bUseTransparentKey;
  //
  int m_vkDragMove;

  // message map
  BEGIN_MSG_HOOK_MAP(CFlashconAxImplT)
    MESSAGE_HANDLER(WM_PAINT,     OnPaint)
    MESSAGE_HANDLER(WM_NCHITTEST, OnNcHitTest)
  END_MSG_HOOK_MAP()

  // message handlers
protected:
  //
  LRESULT OnPaint(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & /*bHandled*/)
  {
    ATLASSERT(WM_PAINT == uMsg);
    uMsg;
    PAINTSTRUCT ps = { 0 };

    HDC hdc = ::BeginPaint(GetHwndHooked(), &ps);
    hdc;

    _UpdateLayeredFlash(hdc);

    ::EndPaint(GetHwndHooked(), &ps);

    return 0;
  }
  //
  LRESULT OnNcHitTest(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    ATLASSERT(WM_NCHITTEST == uMsg);
    uMsg;

    const SHORT nVirtKey = ::GetKeyState(m_vkDragMove);
    if( SHIFTED & nVirtKey )
    {
      // to allow for user to drag and move the flash around
      // when m_vkDragMove key (default: SHIFT key) is pressed and hold
      return HTCAPTION;
    }
    else
    {
      bHandled = FALSE;
    }

    return 0;
  }

public:
  // c'tor
  CFlashconAxImplT()
    : m_pSF(NULL), m_pVO(NULL), m_pfnUpdateLayeredWindow(NULL),
      m_bUseWindowless(true), m_bySourceConstantAlpha(100), m_bUseTransparentKey(false), m_vkDragMove(VK_SHIFT)
  {
  }
  // d'tor
  ~CFlashconAxImplT()
  {
  }

  // properties
public:
  // 0 (transparent) ~ 100 (opaque)
  inline T & SetAlpahTransparency(BYTE byAlphaTransparency)
  {
    m_bySourceConstantAlpha = (BYTE)(100 < byAlphaTransparency ? 100 : byAlphaTransparency);

    if(::IsWindow(GetHwndHooked()))
    {
      ::InvalidateRect(GetHwndHooked(), NULL, FALSE);
    }
    
    return static_cast<T &>(*this);
  }
  //
  inline BYTE GetAlphaTransparency() const
  {
    return m_bySourceConstantAlpha; 
  }
  //
  T & SetTransparentKey(BOOL bEnable)
  {
    // TransparentKey setting here is a bit diffrent from what it is in .NET.
    // It simply make the user can't close the window, select it with the mouse
    // by setting WS_EX_TRANSPARENT style
    m_bUseTransparentKey = (FALSE != bEnable);

    if(::IsWindow(GetHwndHooked()))
    {
      if(m_bUseTransparentKey)
      {
        const DWORD dwExStyle = ::GetWindowLong(GetHwndHooked(), GWL_EXSTYLE);
        ::SetWindowLong(GetHwndHooked(), GWL_EXSTYLE, dwExStyle | WS_EX_TRANSPARENT);
      }
      else
      {
        const DWORD dwExStyle = ::GetWindowLong(GetHwndHooked(), GWL_EXSTYLE);
        ::SetWindowLong(GetHwndHooked(), GWL_EXSTYLE, dwExStyle & ~WS_EX_TRANSPARENT);
      }
    }

    return static_cast<T &>(*this);
  }
  //
  inline BOOL GetTransparentKey() const
  {
    return m_bUseTransparentKey;
  }
  // @param vkDragMove -  VK_SHIFT, VK_CONTROL, VK_MENU, VK_LSHIFT, VK_RSHIFT,
  //                      VK_LCONTROL, VK_RCONTROL, VK_LMENU or VK_RMENU
  T & SetDragMoveKey(int vkDragMove = VK_SHIFT)
  {
    m_vkDragMove = vkDragMove;

    return static_cast<T &>(*this);
  }
  //
  int GetDragMoveKey() const
  {
    return m_vkDragMove;
  }
    
  // operations
public:
  //
  inline HRESULT GetControl(IShockwaveFlash ** ppFlash)
  {
    return AtlAxGetControl(GetHwndHooked(), (IUnknown **)ppFlash);
  }
  //
  inline HRESULT GetHost(IUnknown ** ppUnkContainer)
  {
    return AtlAxGetHost(GetHwndHooked(), ppUnkContainer);
  }
  VOID ReportError(LPSTR userMsg)
  {
	  DWORD dwLastError = GetLastError();   //프로그램 적으로 에러를 뽑을때!
	  LPSTR lpszMsg;
	  DWORD dwLen = FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER |   //주소를 넘기고 시스템이 메모리 할당
		  FORMAT_MESSAGE_FROM_SYSTEM,NULL, dwLastError,
		  MAKELANGID(LANG_NEUTRAL,SUBLANG_DEFAULT),(LPSTR)&lpszMsg,0,NULL);
	  MessageBox(0,lpszMsg,userMsg,MB_OK|MB_ICONERROR);
	  LocalFree(lpszMsg);   //할당된 메모리 free
  }

  //
  HRESULT CreateAxControl(HWND hwndParent, RECT & rcPos, HINSTANCE hInstance,
    IShockwaveFlash ** ppFlash, IUnknown ** ppUnkContainer = NULL)
  {
    if(NULL == ppFlash)
      return E_POINTER;

    if(!_Init())
      return E_FAIL;

    *ppFlash = NULL;

    if(NULL != ppUnkContainer)
      *ppUnkContainer = NULL;

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    const DWORD dwStyle = WS_POPUP | WS_VISIBLE;
    const DWORD dwExStyle =  WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED;

//     HWND hwndCtrl = ::CreateWindow( "AtlAxWin90", NULL,
//       dwStyle, rcPos.left, rcPos.top, rcPos.right - rcPos.left, rcPos.bottom - rcPos.top,
//       hwndParent, NULL, hInstance, NULL);
// 	CDCHandle dc;
// 	CWindow win(hwndCtrl);
// 	dc = win.GetDC();
// 	dc.SetBkMode(TRANSPARENT); 
	HWND hwndCtrl = ::CreateWindowEx(dwExStyle, "AtlAxWin90", NULL,
		dwStyle, rcPos.left, rcPos.top, rcPos.right - rcPos.left, rcPos.bottom - rcPos.top,
		hwndParent, NULL, hInstance, NULL);
    if(!::IsWindow(hwndCtrl))
	{
		if (hwndCtrl == 0)
			ReportError(_T("윈도우 생성실패"));
      return E_FAIL;
	}

    if(!m_bUseWindowless)
    {
      HRGN hrgnNull = ::CreateRectRgn(0, 0, 0, 0);
      ::SetWindowRgn(hwndCtrl, hrgnNull, TRUE);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    T * pT = static_cast<T *>(this);
    pT;

    HRESULT hr = pT->AttachAxControl(hwndCtrl, ppFlash, ppUnkContainer);

    return hr;
  }

  // overrides
public:
  //
  HRESULT AttachAxControl(HWND hWnd, IShockwaveFlash ** ppFlash, IUnknown ** ppUnkContainer = NULL)
  {
    ATLASSERT(::IsWindow(hWnd));

    if(NULL == ppFlash)
      return E_POINTER;

    if(!_Init())
      return E_FAIL;

    *ppFlash = NULL;

    if(NULL != ppUnkContainer)
      *ppUnkContainer = NULL;

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    if(!m_bUseWindowless)
    {
      HRGN hrgnNull = ::CreateRectRgn(0, 0, 0, 0);
      ::SetWindowRgn(hWnd, hrgnNull, TRUE);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    HRESULT hr = S_OK;

    // to create a Flash ActiveX control
    hr = ::CoCreateInstance(CLSID_ShockwaveFlash, NULL,
      CLSCTX_ALL, __uuidof(IShockwaveFlash), (void **)&m_pSF);
    if(FAILED(hr))
      return hr;

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    // to store IViewObject interface for later usage
    hr = m_pSF->QueryInterface(__uuidof(IViewObject), (void **)&m_pVO);
    if(FAILED(hr) || NULL == m_pVO)
      return E_NOINTERFACE;

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    // to set windowless mode (Transparent mode)
    hr = m_pSF->put_WMode(L"TRANSPARENT");
    if(FAILED(hr))
      return hr;

    if(m_bUseWindowless)
    {
      // to set WS_EX_LAYERED flag
      const DWORD dwExStyle = ::GetWindowLong(hWnd, GWL_EXSTYLE);
      ::SetWindowLong(hWnd, GWL_EXSTYLE, dwExStyle | WS_EX_LAYERED);
    }
    else
    {
      // to reset WS_EX_LAYERED flag
      const DWORD dwExStyle = ::GetWindowLong(hWnd, GWL_EXSTYLE);
      ::SetWindowLong(hWnd, GWL_EXSTYLE, dwExStyle & ~WS_EX_LAYERED);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    if(m_bUseTransparentKey)
    {
      const DWORD dwExStyle = ::GetWindowLong(hWnd, GWL_EXSTYLE);
      ::SetWindowLong(hWnd, GWL_EXSTYLE, dwExStyle | WS_EX_TRANSPARENT);
    }
    else
    {
      const DWORD dwExStyle = ::GetWindowLong(hWnd, GWL_EXSTYLE);
      ::SetWindowLong(hWnd, GWL_EXSTYLE, dwExStyle & ~WS_EX_TRANSPARENT);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    IUnknown * pUnkContainer = NULL;
  	hr = AtlAxAttachControl(m_pSF, hWnd, &pUnkContainer);
    if(FAILED(hr))
      return hr;
    
    ////////////////////////////////////////////////////////////////////////////////////////////////////

    // to receive WM_PAINT message
    if(!Hook(hWnd))
    {
      pUnkContainer->Release();
      pUnkContainer = NULL;

      return E_FAIL;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    *ppFlash = m_pSF;
    static_cast<IUnknown *>(*ppFlash)->AddRef();

    if(NULL != ppUnkContainer)
    {
      *ppUnkContainer = pUnkContainer;
      static_cast<IUnknown *>(*ppUnkContainer)->AddRef();
    }

    pUnkContainer->Release();
    pUnkContainer = NULL;

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    return hr;
  }
  //
  void OnPreFinalMessage(HWND /*hWnd*/)
  {
    _Term();
  }

   // Implementations
protected:
  //
  BOOL _Init()
  {
    // to initialize ATL control containment code.
    if(!AtlAxWinInit())
      return FALSE;

    if(NULL == m_pfnUpdateLayeredWindow)
    {
      // to import functions from USER32.DLL
      HMODULE hUser32DLL = ::GetModuleHandle(_T("USER32.DLL"));
      if(hUser32DLL)
      {
        m_pfnUpdateLayeredWindow =
          (lpfnUpdateLayeredWindow)::GetProcAddress(hUser32DLL, "UpdateLayeredWindow");
        if(m_pfnUpdateLayeredWindow)
          return TRUE;
      }

      // UpdateLayredWindow() is not avialbe
      // therefore we use the traditional SetWindowRgn() technique instead
      m_bUseWindowless = false;
    }

    return TRUE;
  }
  //
  void _Term()
  {
    if(m_pVO)
    {
      m_pVO->Release();
      m_pVO = NULL;
    }

    if(m_pSF)
    {
      m_pSF->Release();
      m_pSF = NULL;
    }
  }
  //
  BOOL _UpdateLayeredFlash(HDC hdc = NULL)
  {
    if(NULL == m_pSF || NULL == m_pVO)
      return FALSE;

    RECT rcWindow = { 0 };
    ::GetWindowRect(GetHwndHooked(), &rcWindow);
    if(!m_bUseWindowless)
      ::MapWindowPoints(NULL, GetHwndHooked(), (LPPOINT)&rcWindow, 2);

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    HDC hdcScreen = m_bUseWindowless ? ::GetDC(NULL) : hdc;
    ScopeGuard sg_ReleaseDC = MakeGuard(ReleaseDC, (HWND)NULL, hdcScreen);
    if(!m_bUseWindowless)
      sg_ReleaseDC.Dismiss();

    HDC hdcMemory = ::CreateCompatibleDC(hdcScreen);
    ON_BLOCK_EXIT(&::DeleteDC, hdcMemory);

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    // to create RGBBitmap
    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    bmi.bmiHeader.biWidth = rcWindow.right - rcWindow.left;
    bmi.bmiHeader.biHeight = rcWindow.bottom - rcWindow.top;

    LPBYTE pbmpBits = NULL;
    HBITMAP hbmp = ::CreateDIBSection(hdcScreen, (LPBITMAPINFO)&bmi, DIB_RGB_COLORS, (void **)&pbmpBits, NULL, 0);
    if(NULL == hbmp)
      return FALSE;
    ON_BLOCK_EXIT(&::DeleteObject, hbmp);

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    HBITMAP hbmpOld = (HBITMAP)::SelectObject(hdcMemory, hbmp);
    ON_BLOCK_EXIT(&::SelectObject, hdcMemory, hbmpOld);

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    HRESULT hr = S_OK;
    hr = m_pVO->Draw(DVASPECT_CONTENT, -1, NULL, NULL, NULL, hdcMemory, (RECTL *)0, (RECTL *)0, NULL, NULL);
    if(FAILED(hr))
      return FALSE;

    BITMAP bm = { 0 };
    if(::GetObject(hbmp, sizeof(BITMAP), &bm) != sizeof(BITMAP))
      return FALSE;

    SIZE szBmp = { bm.bmWidth, bm.bmHeight };

    if(m_bUseWindowless)
    {
      POINT ptDest = { rcWindow.left, rcWindow.top }, ptSrc = { 0 };
     
      BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)(255 * m_bySourceConstantAlpha / 100), AC_SRC_ALPHA };
      if(!m_pfnUpdateLayeredWindow(GetHwndHooked(), hdcScreen, &ptDest, &szBmp, hdcMemory, &ptSrc, 0, &bf, ULW_ALPHA))
        return FALSE;
    }
    else
    {
      //
      // to contour out the transparent area using the boundary detection and SetWindowRgn() API
      //
      // Threre are two flaws found in the following cases
      //
      // 1) Some ghost image can be seen in the translucent portion of the bitmap image
      //    a) when the translucent portion is getting overrlapped by some animated image, or
      //    b) when it is being dragged and moved
      //
      // 2) It does not display image when the region is very complex
      //    (Why? CreateRgnFromFile() does not return the correct region in such case)
      //

      HRGN hRgn = CreateRgnFromFile(hbmp, RGB(0,0,0));

#ifdef _DEBUG

      const DWORD dwCount = ::GetRegionData(hRgn, 0, NULL);

      LPRGNDATA lpRgnData = (LPRGNDATA)new byte[dwCount];
      ::GetRegionData(hRgn, dwCount, lpRgnData);

      lpRgnData->rdh;

      delete [] lpRgnData;

#endif
      
      if(hRgn)
        ::SetWindowRgn(GetHwndHooked(), hRgn, TRUE);

      BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)(255 * m_bySourceConstantAlpha / 100), AC_SRC_ALPHA };
      ::AlphaBlend(hdcScreen, 0, 0, szBmp.cx, szBmp.cy, hdcMemory, 0, 0, szBmp.cx, szBmp.cy, bf);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    return TRUE;

    ON_BLOCK_END
    ON_BLOCK_END
    ON_BLOCK_END
  }

  // @brief create HRGN from the specified BITMAP
  //
  // @param hBmp - [in] the input bitmap from wihch the region is created
  // @param color - [in] the transparent color key
  //
  // Excerpt from CreateRegionFromFile ( http://www.codeproject.com/gdi/coolrgn.asp )
  //
  HRGN CreateRgnFromFile( HBITMAP hBmp, COLORREF color)
  {
    // get image properties
    BITMAP bmp = { 0 };
    ::GetObject( hBmp, sizeof(BITMAP), &bmp );
    // allocate memory for extended image information
    LPBITMAPINFO bi = (LPBITMAPINFO) new BYTE[ sizeof(BITMAPINFO) + 2 * sizeof(RGBQUAD) ];
    ::memset( bi, 0, sizeof(BITMAPINFO) + 8 );
    bi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    // set window size
    //	szBmp.cx = bmp.bmWidth;    // bitmap width
    //	szBmp.cy  = bmp.bmHeight;   // bitmap height
    // create temporary dc
    HDC dc = ::CreateIC(_T("DISPLAY"),NULL,NULL,NULL );
    // get extended information about image (length, compression, length of color table if exist, ...)
    DWORD res = ::GetDIBits( dc, hBmp, 0, bmp.bmHeight, 0, bi, DIB_RGB_COLORS );
    // allocate memory for image data (colors)
    LPBYTE pBits = new BYTE[ bi->bmiHeader.biSizeImage + 2 ];
    // allocate memory for color table
    if ( bi->bmiHeader.biBitCount == 8 )
    {
      // actually color table should be appended to this header(BITMAPINFO),
      // so we have to reallocate and copy it
      LPBITMAPINFO old_bi = bi;
      // 255 - because there is one in BITMAPINFOHEADER
      bi = (LPBITMAPINFO)new char[ sizeof(BITMAPINFO) + 255 * sizeof(RGBQUAD) ];
      ::memcpy( bi, old_bi, sizeof(BITMAPINFO) );
      // release old header
      delete old_bi;
    }
    // get bitmap info header
    BITMAPINFOHEADER& bih = bi->bmiHeader;
    // get color table (for 256 color mode contains 256 entries of RGBQUAD(=DWORD))
    LPDWORD clr_tbl = (LPDWORD)&bi->bmiColors;
    // fill bits buffer
    res = ::GetDIBits( dc, hBmp, 0, bih.biHeight, pBits, bi, DIB_RGB_COLORS );
    ::DeleteDC( dc );
    
    BITMAP bm;
    ::GetObject( hBmp, sizeof(BITMAP), &bm );
    // shift bits and byte per pixel (for comparing colors)
    LPBYTE pClr = (LPBYTE)&color;
    // swap red and blue components
    BYTE tmp = pClr[0]; pClr[0] = pClr[2]; pClr[2] = tmp;
    // convert color if curent DC is 16-bit (5:6:5) or 15-bit (5:5:5)
    if ( bih.biBitCount == 16 )
    {
      // for 16 bit
      color = ((DWORD)(pClr[0] & 0xf8) >> 3) |
        ((DWORD)(pClr[1] & 0xfc) << 3) |
        ((DWORD)(pClr[2] & 0xf8) << 8);
      // for 15 bit
      //    color = ((DWORD)(pClr[0] & 0xf8) >> 3) |
      //        ((DWORD)(pClr[1] & 0xf8) << 2) |
      //        ((DWORD)(pClr[2] & 0xf8) << 7);
    }
    
    const DWORD RGNDATAHEADER_SIZE  = sizeof(RGNDATAHEADER);
    const DWORD ADD_RECTS_COUNT   = 40;     // number of rects to be appended
    // to region data buffer
    
    // BitPerPixel
    BYTE  Bpp = (BYTE)(bih.biBitCount >> 3);        // bytes per pixel
    // bytes per line in pBits is DWORD aligned and bmp.bmWidthBytes is WORD aligned
    // so, both of them not
    DWORD m_dwAlignedWidthBytes = (bmp.bmWidthBytes & ~0x3) + (!!(bmp.bmWidthBytes & 0x3) << 2);
    // DIB image is flipped that's why we scan it from the last line
    LPBYTE  pColor = pBits + (bih.biHeight - 1) * m_dwAlignedWidthBytes;
    DWORD dwLineBackLen = m_dwAlignedWidthBytes + bih.biWidth * Bpp;  // offset of previous scan line
    // (after processing of current)
    DWORD dwRectsCount = bih.biHeight;      // number of rects in allocated buffer
    INT   i, j;                 // current position in mask image
    INT   first = 0;                // left position of current scan line
    // where mask was found
    bool  wasfirst = false;           // set when mask has been found in current scan line
    bool  ismask = false;                 // set when current color is mask color
    
    // allocate memory for region data
    // region data here is set of regions that are rectangles with height 1 pixel (scan line)
    // that's why first allocation is <bm.biHeight> RECTs - number of scan lines in image
    RGNDATAHEADER* pRgnData = 
      (RGNDATAHEADER*)new BYTE[ RGNDATAHEADER_SIZE + dwRectsCount * sizeof(RECT) ];
    // get pointer to RECT table
    LPRECT pRects = (LPRECT)((LPBYTE)pRgnData + RGNDATAHEADER_SIZE);
    // zero region data header memory (header  part only)
    ::memset( pRgnData, 0, RGNDATAHEADER_SIZE + dwRectsCount * sizeof(RECT) );
    // fill it by default
    pRgnData->dwSize  = RGNDATAHEADER_SIZE;
    pRgnData->iType   = RDH_RECTANGLES;
    
    for ( i = 0; i < bih.biHeight; i++ )
    {
      for ( j = 0; j < bih.biWidth; j++ )
      {
        // get color
        switch ( bih.biBitCount )
        {
        case 8:
          ismask = (clr_tbl[ *pColor ] != color);
          break;
        case 16:
          ismask = (*(LPWORD)pColor != (WORD)color);
          break;
        case 24:
          ismask = ((*(LPDWORD)pColor & 0x00ffffff) != color);
          break;
        case 32:
          ismask = (*(LPDWORD)pColor != color);
        }
        // shift pointer to next color
        pColor += Bpp;
        // place part of scan line as RECT region if transparent color found after mask color or
        // mask color found at the end of mask image
        if ( wasfirst )
        {
          if ( !ismask )
          {
            // save current RECT
            const RECT rcTemp = { first, i, j, i + 1 };
            pRects[ pRgnData->nCount++ ] = rcTemp;
            // if buffer full reallocate it with more room
            if ( pRgnData->nCount >= dwRectsCount )
            {
              dwRectsCount += ADD_RECTS_COUNT;
              // allocate new buffer
              LPBYTE pRgnDataNew = new BYTE[ RGNDATAHEADER_SIZE + dwRectsCount * sizeof(RECT) ];
              // copy current region data to it
              ::memcpy( pRgnDataNew, pRgnData, RGNDATAHEADER_SIZE + pRgnData->nCount * sizeof(RECT) );
              // delte old region data buffer
              delete pRgnData;
              // set pointer to new regiondata buffer to current
              pRgnData = (RGNDATAHEADER*)pRgnDataNew;
              // correct pointer to RECT table
              pRects = (LPRECT)((LPBYTE)pRgnData + RGNDATAHEADER_SIZE);
            }
            wasfirst = false;
          }
        }
        else if ( ismask )    // set wasfirst when mask is found
        {
          first = j;
          wasfirst = true;
        }
      }
      
      if ( wasfirst && ismask )
      {
        // save current RECT
        const RECT rcTemp = { first, i, j, i + 1 };
        pRects[ pRgnData->nCount++ ] = rcTemp;
        // if buffer full reallocate it with more room
        if ( pRgnData->nCount >= dwRectsCount )
        {
          dwRectsCount += ADD_RECTS_COUNT;
          // allocate new buffer
          LPBYTE pRgnDataNew = new BYTE[ RGNDATAHEADER_SIZE + dwRectsCount * sizeof(RECT) ];
          // copy current region data to it
          ::memcpy( pRgnDataNew, pRgnData, RGNDATAHEADER_SIZE + pRgnData->nCount * sizeof(RECT) );
          // delte old region data buffer
          delete pRgnData;
          // set pointer to new regiondata buffer to current
          pRgnData = (RGNDATAHEADER*)pRgnDataNew;
          // correct pointer to RECT table
          pRects = (LPRECT)((LPBYTE)pRgnData + RGNDATAHEADER_SIZE);
        }
        wasfirst = false;
      }
      
      pColor -= dwLineBackLen;
    }
    // release image data
    delete pBits;
    delete bi;
    
    // create region
    HRGN hRgn = ::ExtCreateRegion( NULL, RGNDATAHEADER_SIZE + pRgnData->nCount * sizeof(RECT), (LPRGNDATA)pRgnData );
    // release region data
    delete pRgnData;
    
    return hRgn;
  }

};  // template<class T> class CFlashconAxImplT : public CMessageHookImplT<T, CFlashconAxImplT>

} // namespace mhfx

////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Property ID for TGetProperty() and TSetProperty()
//
// @example
//
// strName = TGetProperty("/", FPID_URL); // to retrieve the Flash's URL
//
// TSetProperty("/", FPID_VISIBILITY, "0"); // to hide the flash
//
// @reference
//
// Embedding Movies with Flash, Part I: Basic Methods
// ( http://www.webreference.com/js/column85/ )
//
// Embedding Movies with Flash, Part II: Basic Properties
// ( http://www.webreference.com/js/column86/ )
//
// Embedding Movies with Flash, Part III: More Properties
// ( http://www.webreference.com/js/column87/ )
//
#define FPID_X_POSITION      0
#define FPID_Y_POSITION      1
#define FPID_X_SCALE         2
#define FPID_Y_SCALE         3
#define FPID_CURRENT_FRAME   4
#define FPID_TOTAL_FRAME     5
#define FPID_ALPHA           6
#define FPID_VISIBILITY      7
#define FPID_WIDTH           8
#define FPID_HEIGHT          9
#define FPID_ROTATION        10
#define FPID_FRAMELOADED     12
#define FPID_NAME            13
#define FPID_URL             15
#define FPID_HIGHQUALITY     16

#endif  // #if !defined(__FLASHCONAXIMPL_H__INCLUDED__)