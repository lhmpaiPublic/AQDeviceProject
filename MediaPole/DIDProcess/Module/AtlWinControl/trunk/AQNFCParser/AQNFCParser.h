
#ifndef __AQNFCPARSER_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQNFCPARSER_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifdef __cplusplus
extern "C"
{
#endif //__cplusplus
class CAQNFCParser
{
private:
	HMODULE  m_module;
	BOOL   bLoadModule;
	HWND	hWndp;
	FARPROC GetProcAddressFunc(LPCTSTR lpProcName);
public:
	//持失切
	CAQNFCParser(void);
	//社瑚切
	~CAQNFCParser(void);
	//
	BOOL initAQNFCParser(HWND _hWnd, LPCTSTR dlllib);
};
#ifdef __cplusplus
	}
#endif //__cplusplus
#endif// __AQNFCPARSER_74F736E25AB94b5dA789E4730F58F2A1_H__
