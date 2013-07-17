
#include <Windows.h>
#include "Synchronization.h"

BOOL GEvent_Create(HANDLE& hevent, LPCTSTR pstrName, BOOL bManualReset, BOOL bInitialState, LPSECURITY_ATTRIBUTES pEventAttributes)
{
	if(hevent!=INVALID_HANDLE_VALUE) return true;
	hevent = ::CreateEvent(pEventAttributes, bManualReset, bInitialState, pstrName);
	return hevent != INVALID_HANDLE_VALUE;
}

BOOL GEvent_Open(HANDLE& hevent, LPCTSTR pstrName, DWORD dwDesiredAccess, BOOL bInheritHandle)
{
	if(hevent!=INVALID_HANDLE_VALUE) return true;
	hevent = ::OpenEvent(dwDesiredAccess, bInheritHandle, pstrName);
	return hevent != INVALID_HANDLE_VALUE;
}

BOOL GEvent_IsOpen(HANDLE hevent)
{
	return hevent != INVALID_HANDLE_VALUE;
}

void GEvent_Close(HANDLE& hevent)
{
	if( hevent == INVALID_HANDLE_VALUE ) return;
	::CloseHandle(hevent);
	hevent = INVALID_HANDLE_VALUE;
}

BOOL GEvent_ResetEvent(HANDLE hevent)
{
	if(hevent==INVALID_HANDLE_VALUE) return false;
	return ::ResetEvent(hevent);
}

BOOL GEvent_SetEvent(HANDLE hevent)
{
	if(hevent==INVALID_HANDLE_VALUE) return false;
	return ::SetEvent(hevent);
}

BOOL GEvent_PulseEvent(HANDLE hevent)
{
	if(hevent==INVALID_HANDLE_VALUE) return false;
	return ::PulseEvent(hevent);
}

BOOL GEvent_IsSignalled(HANDLE hevent)
{
	if(hevent==INVALID_HANDLE_VALUE) return false;
	return ::WaitForSingleObject(hevent, 0) == WAIT_OBJECT_0;
}

BOOL GEvent_WaitForEvent(HANDLE hevent, DWORD dwTimeout)
{
	if(hevent==INVALID_HANDLE_VALUE) return false;
	return ::WaitForSingleObject(hevent, dwTimeout) == WAIT_OBJECT_0;
}
