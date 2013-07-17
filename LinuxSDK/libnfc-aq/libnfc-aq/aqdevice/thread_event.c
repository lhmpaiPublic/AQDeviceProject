#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/signal.h>



#include <serial_uart_debug.h>
#include <thread_event.h>


static sem_t			nfc_event_sem;

char Thread_Creat(GenericThreadMember *_Gthread, thread_handler_t func, void*data, int iPriority)
{
	int ret;	
	ret =  thread_create(&_Gthread->m_hThread, func,data);
	if(ret != 0)
	{	
		PRINT("thread create fail. =n");
	}
	else
	{
		_Gthread->m_iLoop = 1;		
	}
	return ret;
}
void Thread_Release(GenericThreadMember* _Gthread)
{
	_Gthread->m_iLoop = 0;
	pthread_join(_Gthread->m_hThread,  (void**)&_Gthread->m_iStatus);	
	return;
}

int	Thread_Kill(GenericThreadMember* _Gthread)
{
	int rc = pthread_kill(_Gthread->m_hThread, SIGALRM);
	return rc;
}

int Thread_IsRunning(const GenericThreadMember* _Gthread)
{
	return _Gthread->m_iLoop;
}


/**
* 스레드를 생성 한다.
* \param[in,out] pthread 생성한 스레드 아이디
* \param[in] func 스레드 핸들러 함수
* \param[in] data 스레드 핸들러 함수로 전달 하는 파라메타 
*/
int thread_create(pthread_t *pthread, thread_handler_t  func,void *data)
{
	int ret;

	ret = pthread_create(pthread, NULL, func, data);

	if(ret != 0)
	{	
		PRINT("thread create fail. =n");
	}
	return ret;
}
/**
* terminate the callilng thread and make the value value_ptr availalbe
* thread function called.
* 생성된 스레드 함수 내에서 호출한다... 현재 스레드를 종료 시키는 역할은 한다.
*/
void thread_release(void *value_ptr)
{
	pthread_exit(value_ptr);
}
/**
* suspend execution of the calling thread until the target thread terminates.
* 등록된 스레드가 종료 될때 까지 대기 한다. 종료 코드 값을 두번째 파라메타로 전달 된다.
*/
int thread_attach(pthread_t thread, void **value_ptr)
{
	return pthread_join(thread, value_ptr);
}
/**
* indicate to the implements that storage for the thread
* 등록된 스레드가 종료 되면 관련 자료를 자동으로 해제 처리 한다.
*/
int thread_detach(pthread_t thread)
{
	return pthread_detach(thread);
}
void thread_setpriority()
{
	/*
	* 리눅스에서 구현되 않음.. 같음 함수...쩝...
	*/
}
void thread_getpriority()
{	/*
	* 리눅스에서 구현되 않음.. 같음 함수...쩝...
	*/
}

int GEvent_Create(sem_t	*event_sem, char * name, int iManualReset, int iInitalState, int  iAttr)
{
	if(iInitalState != 0 && iInitalState != 1)
	{
		PRINT("invalid parameter.\n");
		return -1;
	}

	if(sem_init(event_sem, 0, iInitalState) == -1)
	{
		PRINT("create event fail.\n");
		return -1;
	}
	return 0;		
}

int GEvent_SetEvent(sem_t* event_sem, int type)
{
	DEBUG("sem_post call. %d\n", type);
	return sem_post(event_sem);	
}
int GEvent_WaitForEvent(sem_t* event_sem, int iTimeout)
{
	DEBUG("sem_wait call. %d\n", iTimeout);
	sem_wait(event_sem);
	return 0;	
}
int GEvent_Close(sem_t* event_sem)
{
	int ret  = sem_destroy(event_sem);
	return ret;
}

/**
*
*	\param[in]	iInitalState	0 or 1  '0 is wait for event fire!'
*/
int event_create(int initalstate)
{
	if(initalstate != 0 && initalstate != 1)
	{
		PRINT("invalid parameter.\n");
		return -1;
	}

	if(sem_init(&nfc_event_sem, 0, initalstate) == -1)
	{
		PRINT("create event fail.\n");
		return -1;
	}
	return 0;	

}

/**
* nothing to do
* create event check
*/
int event_open()
{
	return 0;
	/*
	if(nfc_event_sem != NULL)
		return 0;
	PRINT("not create event.\n");
	return -1;
	*/
}

/**
*/
int event_setevent()
{
	PRINT("sem_post call. \n");
	return sem_post(&nfc_event_sem);
}

/**
*/
int event_waitforsingleobject()
{
	PRINT("sem_wait call. \n");
	sem_wait(&nfc_event_sem);
	return 0;
}

/**
*
*/
int event_close()
{
	int ret  = sem_destroy(&nfc_event_sem);
	return ret;
}