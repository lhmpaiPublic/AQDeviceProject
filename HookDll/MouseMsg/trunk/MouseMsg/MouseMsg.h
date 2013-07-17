
#ifndef __MOUSEMSG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MOUSEMSG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMouseMsg
{
	//싱글턴 객체
	static CMouseMsg* AQNdefSingle;
	//
	HINSTANCE hModule;
	//
	HHOOK hMouseHook;
	//
	HWND hWnd;
	//
	CString strModuleName;
public:
	//AQ device 클래스 인스턴스 생성
	static CMouseMsg* getInstance();
	//AQ device 클래스 인스턴스 객체 소멸
	static void ReleaseInstance();
	//생성자
	CMouseMsg(void);
	//소멸자
	~CMouseMsg(void);
	//함수 생성 초기값 설정
	void initRPC(HWND _hWnd, char* _strModuleName, int _strModuleNamelen);
	//초기값 제거
	void Release();
	//Mouse Hook install
	void InstallMouseHook();
	//
	void UninstallMouseHook();
	//call back
	static LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam);
	//
	BOOL MouseHookFunction(int nCode, WPARAM wParam, LPARAM lParam);
};
#endif// __MOUSEMSG_74F736E25AB94b5dA789E4730F58F2A1_H__
