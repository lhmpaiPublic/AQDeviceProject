#ifndef _THREAD_EVENT_H_
#define	_THREAD_EVENT_H_
#include <pthread.h>
#include <semaphore.h>

#ifdef __cplusplus
	extern "C" {
#endif


typedef	void*(*thread_handler_t)(void* pPram);

typedef struct _GenericThreadMember{
	pthread_t m_hThread;
	int	m_iStatus;
	//char m_cSuspended;
	int m_iLoop;
	
}GenericThreadMember;

char Thread_Creat(GenericThreadMember *_Gthread,thread_handler_t func, void*data, int iPriority);
void Thread_Release(GenericThreadMember* _Gthread);
int	Thread_Kill(GenericThreadMember* _Gthread);
int Thread_IsRunning(const GenericThreadMember* _Gthread);

int  thread_create(pthread_t *pthread, thread_handler_t  func,void *data);
void  thread_release(void *value_ptr);
int thread_attach(pthread_t thread, void **value_ptr);
int thread_detach(pthread_t thread);
void thread_setpriority(void);
void thread_getpriority(void);

int GEvent_Create(sem_t	*event_sem, char * name, int iManualReset, int iInitalState, int  iAttr);
int GEvent_SetEvent(sem_t *event_sem, int type);
int GEvent_WaitForEvent(sem_t *event_sem, int iTimeout);
int GEvent_Close(sem_t *event_sem);

int event_create(int initalstate);
int event_open(void);
int event_setevent(void);
int event_waitforsingleobject(void);
int event_close(void);

#ifdef __cplusplus
}
#endif

#endif