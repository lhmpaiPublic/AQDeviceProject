
#include "stdAfx.h"

#define  WM_MOUSEHOOKMESSAGE WM_APP + 9
#pragma  data_seg(".shared")
//싱글턴 객체
CMouseMsg* CMouseMsg::AQNdefSingle=NULL;
#pragma data_seg()
#pragma comment(linker,"/SECTION:.shared,RWS")

CMouseMsg* CMouseMsg::getInstance()
{
	if(AQNdefSingle==NULL)
	{
		AQNdefSingle=new CMouseMsg();
	}
	return AQNdefSingle;
}
void CMouseMsg::ReleaseInstance()
{
	if(AQNdefSingle!=NULL)
	{
		delete AQNdefSingle; AQNdefSingle=NULL;
	}
}
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMouseMsg::CMouseMsg(void):
hModule(NULL)
,hMouseHook(NULL)
,hWnd(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMouseMsg::~CMouseMsg(void)
{
	Release();
}
//--------------------------------------------------------------
//|
//|함수 생성 초기값 설정
//|
//---------------------------------------------------------------
void CMouseMsg::initRPC(HWND _hWnd, char* _strModuleName, int _strModuleNamelen)
{
	hWnd = _hWnd;
	CString str(_strModuleName, _strModuleNamelen);
	strModuleName=str;
}
//--------------------------------------------------------------
//|
//|초기값 제거
//|
//---------------------------------------------------------------
void CMouseMsg::Release()
{
	UninstallMouseHook();
}
//--------------------------------------------------------------
//|
//|//Mouse Hook install
//|
//---------------------------------------------------------------
void CMouseMsg::InstallMouseHook()
{
	hModule = GetModuleHandle(strModuleName);
	hMouseHook = SetWindowsHookEx(WH_MOUSE, MouseHookProc, hModule, NULL);
	// hMouseHook가 NULL이면  GetLastError가 전하는 에러메시지를 확인해봅니다. 
	if( hMouseHook == NULL )
	{
		LPVOID lpMsgBuf;
		FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,NULL,GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),(LPTSTR) &lpMsgBuf,0,NULL);

		MessageBox( NULL, (LPCSTR)lpMsgBuf, "Message", MB_OK );
		LocalFree( lpMsgBuf );
		exit( EXIT_FAILURE );
	}

        /*
       // thread id ( DLL안에 스레드수준의 후크함수를 두는 경우 )
       hModule = GetModuleHandle(strModuleName);

       DWORD dw = GetCurrentThreadId();
       char str[128];

       // check if hmod is for dll of str
       GetModuleFileName( hModule, str, sizeof(str) );
       MessageBox( NULL, str, "Message", MB_OK );

       hMouseHook = SetWindowsHookEx( WH_MOUSE, (HOOKPROC)MouseHookProc, hModule, dw );

       if( hMouseHook == NULL )
       {
            LPVOID lpMsgBuf;
            FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,NULL,GetLastError(),
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),(LPTSTR) &lpMsgBuf,0,NULL);


            MessageBox( NULL, (LPCSTR)lpMsgBuf, "Message", MB_OK );
            LocalFree( lpMsgBuf );
            exit( EXIT_FAILURE );
       }

       */
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMouseMsg::UninstallMouseHook()
{
	if(hMouseHook)
	{
		if(UnhookWindowsHookEx(hMouseHook))
		{
			hModule=NULL;
			hMouseHook=NULL;
			hWnd=NULL;
			strModuleName=_T("");
			return ;
		}
		MessageBox( NULL, "Error UnInstalling Hook ...", "Message", MB_OK );
		exit( EXIT_FAILURE );
	}
}
//--------------------------------------------------------------
//|
//|//call back
//|
//---------------------------------------------------------------
LRESULT CALLBACK CMouseMsg::MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	if(AQNdefSingle !=NULL && AQNdefSingle->MouseHookFunction(nCode, wParam, lParam))
	{
		return S_OK;
	}
	return CallNextHookEx(AQNdefSingle->hMouseHook, nCode, wParam, lParam);
}
//--------------------------------------------------------------
//|
//|//call back
//|
//---------------------------------------------------------------
BOOL CMouseMsg::MouseHookFunction(int nCode, WPARAM wParam, LPARAM lParam)
{
	if( nCode < 0 )
		return FALSE;
	switch( wParam )
	{
	case WM_LBUTTONDOWN :
	case WM_RBUTTONDOWN :
		{
			MOUSEHOOKSTRUCT* pm = (MOUSEHOOKSTRUCT*)lParam; //마우스가 위치한곳의 핸들을 가져옮
			//클래스 네임 가져오기
			TCHAR strClass[MAX_PATH];
			memset(strClass, 0, MAX_PATH);
			GetClassName(pm->hwnd, strClass, MAX_PATH);
			if( _tcscmp(strClass, _T("Edit")) == 0) //클래스네임이 Edit 이고 높이가 150 이하 일때.
			{
				SendMessage(hWnd, WM_MOUSEHOOKMESSAGE, wParam, lParam);
			}
		}
		break;
	}
	return FALSE;
}

// Thread Parameter   
typedef struct _THREAD_PARAM    
{   
    FARPROC pFunc[2];               // LoadLibraryA(), GetProcAddress()   
    char    szBuf[2][128];          // "user32.dll", "SendMessageTimeOutA",    
                                       
} THREAD_PARAM, *PTHREAD_PARAM;   
  
// LoadLibraryA()   
typedef HMODULE (WINAPI *PFLOADLIBRARYA)   
(   
    LPCSTR lpLibFileName   
);   
  
// GetProcAddress()   
typedef FARPROC (WINAPI *PFGETPROCADDRESS)   
(   
    HMODULE hModule,   
    LPCSTR lpProcName   
);   
  
  
typedef int (WINAPI *PFSENDMESSAGETIMEOUTA)   
(   
    HWND hWnd,   
    UINT Msg,   
    WPARAM wParam,   
    LPARAM lParam,   
    UINT fuFlags,   
    UINT uTimeout,   
    PDWORD_PTR lpdwResult   
);  
// Thread Procedure   
DWORD WINAPI ThreadProc(LPVOID lParam)   
{   
    PTHREAD_PARAM   pParam      = (PTHREAD_PARAM)lParam;   
    HMODULE         hMod        = NULL;   
    FARPROC         pFunc       = NULL;   
  
    // LoadLibrary(“user32.dll”)   
    // pParam->pFunc[0] = kernel32!LoadLibraryA()   
    // pParam->szBuf[0] = “user32.dll”   
    hMod = ((PFLOADLIBRARYA)pParam->pFunc[0])(pParam->szBuf[0]);   
  
    pFunc = (FARPROC)((PFGETPROCADDRESS)pParam->pFunc[1])(hMod, pParam->szBuf[1]);   
  
    ((PFSENDMESSAGETIMEOUTA)pFunc)( HWND_BROADCAST , WM_NULL , 0,  0 , SMTO_NORMAL, 100  , NULL);   
  
    return 0;   
}   
  
  
BOOL EjectDll( DWORD dwPID )   
{   
  
    HMODULE         hMod            = NULL;   
    THREAD_PARAM    param           = {0,};   
    HANDLE          hProcess        = NULL;   
    HANDLE          hThread         = NULL;   
    LPVOID          pRemoteBuf[2]   = {0,};   
    DWORD           dwSize          = 0;   
    DWORD           dwSize2         = 0;   
  
    hMod = GetModuleHandleA("kernel32.dll");   
  
    // set THREAD_PARAM   
    param.pFunc[0] = GetProcAddress(hMod, "LoadLibraryA");   
    param.pFunc[1] = GetProcAddress(hMod, "GetProcAddress");   
    strcpy(param.szBuf[0], "user32.dll");   
    strcpy(param.szBuf[1], "SendMessageTimeoutA");   
  
    // Open Process   
    hProcess = OpenProcess(PROCESS_ALL_ACCESS,  // dwDesiredAccess   
                           FALSE,                   // bInheritHandle   
                           dwPID);                  // dwProcessId   
  
    if ( hProcess == NULL )   
        return FALSE;   
  
    // Allocation for THREAD_PARAM   
    dwSize = sizeof(THREAD_PARAM);   
    pRemoteBuf[0] = VirtualAllocEx(hProcess,        // hProcess   
                                   NULL,            // lpAddress   
                                   dwSize,          // dwSize   
                                   MEM_COMMIT,      // flAllocationType   
                                   PAGE_READWRITE); // flProtect   
  
    if ( pRemoteBuf[0] == NULL )   
        return FALSE;   
  
    DWORD dwRes = NULL;   
       
    dwRes = WriteProcessMemory(hProcess,            // hProcess   
                       pRemoteBuf[0],               // lpBaseAddress   
                       (LPVOID)¶m,              // lpBuffer   
                       dwSize,                      // nSize   
                       NULL);                       // [out] lpNumberOfBytesWritten   
  
    if ( dwRes == NULL )   
        return FALSE;   
  
  
    // Allocation for ThreadProc()   
    dwSize2 = (DWORD)EjectDll - (DWORD)ThreadProc;   
    pRemoteBuf[1] = VirtualAllocEx(hProcess,        // hProcess   
                                   NULL,            // lpAddress   
                                   dwSize2,          // dwSize   
                                   MEM_COMMIT,      // flAllocationType   
                                   PAGE_EXECUTE_READWRITE); // flProtect   
  
  
    if ( pRemoteBuf[1] == NULL )   
        return FALSE;   
  
    dwRes = WriteProcessMemory(hProcess,                    // hProcess   
                       pRemoteBuf[1],               // lpBaseAddress   
                       (LPVOID)ThreadProc,          // lpBuffer   
                       dwSize2,                      // nSize   
                       NULL);                       // [out] lpNumberOfBytesWritten   
  
    if ( dwRes == NULL )   
        return FALSE;   
  
    hThread = CreateRemoteThread(hProcess,          // hProcess   
                                 NULL,              // lpThreadAttributes   
                                 0,                 // dwStackSize   
                                 (LPTHREAD_START_ROUTINE)pRemoteBuf[1],   
                                 pRemoteBuf[0],     // lpParameter   
                                 0,                 // dwCreationFlags   
                                 NULL);             // lpThreadId   
  
    WaitForSingleObject(hThread, INFINITE);   
  
  
    VirtualFreeEx( hProcess, pRemoteBuf [0], dwSize , MEM_DECOMMIT );   
    VirtualFreeEx( hProcess, pRemoteBuf [1], dwSize2 , MEM_DECOMMIT );   
  
    CloseHandle(hThread);   
    CloseHandle(hProcess);   
  
    return TRUE;   
}  