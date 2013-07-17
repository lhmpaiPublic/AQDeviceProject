#ifndef __THREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __THREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef struct _GenericThreadMember{
	HANDLE m_hThread;       // Handle to thread
	DWORD m_dwThreadID;     // Thread ID
	BOOL m_bSuspended;      // Thread currently suspended?
	BOOL m_bLoop;			//루프 탈출 코드
	HANDLE m_hCloseEvent;	//Close Event
}GenericThreadMember;


//스래드 초기화
BOOL Thread_Creat(GenericThreadMember* _Gthread, LPTHREAD_START_ROUTINE pThreadProc, LPVOID pParam = NULL, int iPriority = THREAD_PRIORITY_NORMAL);
//스래드 종료
void Thread_Release(GenericThreadMember* _Gthread);
//대기 상태를 만든다
BOOL Thread_Suspend(GenericThreadMember _Gthread);
//대기 상태를 푼다
BOOL Thread_Resume(GenericThreadMember _Gthread);
//작동 중인 스래드인가
BOOL Thread_IsRunning(const GenericThreadMember _Gthread);
//스래드를 Loop 타임
BOOL Thread_WaitForThread(const GenericThreadMember _Gthread, DWORD dwTimeout = INFINITE);
//스래드 강제 종료
BOOL Thread_Terminate(GenericThreadMember* _Gthread, DWORD dwExitCode = 0);
//스래드 종료 코드
BOOL Thread_GetExitCode(GenericThreadMember _Gthread, DWORD* pExitCode);

#endif // __THREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__

