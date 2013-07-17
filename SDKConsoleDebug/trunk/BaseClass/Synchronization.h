#ifndef __SYNCHRONIZATION_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SYNCHRONIZATION_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


BOOL GEvent_Create(HANDLE& hevent, LPCTSTR pstrName = NULL, BOOL bManualReset = FALSE, BOOL bInitialState = FALSE, LPSECURITY_ATTRIBUTES pEventAttributes = NULL);
BOOL GEvent_Open(HANDLE& hevent, LPCTSTR pstrName, DWORD dwDesiredAccess = EVENT_ALL_ACCESS, BOOL bInheritHandle = TRUE);
BOOL GEvent_IsOpen(const HANDLE hevent);
void GEvent_Close(HANDLE& hevent);
BOOL GEvent_ResetEvent(const HANDLE hevent);
BOOL GEvent_SetEvent(const HANDLE hevent);
BOOL GEvent_PulseEvent(const HANDLE hevent);
BOOL GEvent_IsSignalled(const HANDLE hevent);
BOOL GEvent_WaitForEvent(const HANDLE hevent, DWORD dwTimeout = INFINITE);

#endif __SYNCHRONIZATION_B7A15A9D01DC403996FC45F7F92F52D3_H__

