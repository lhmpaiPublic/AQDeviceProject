#ifndef	_SERIAL_UART_DEBUG_H_
#define _SERIAL_UART_DEBUG_H_

#include "aqNfcTypes.h"

void serial_uart_debug_trace(uint8_t data[], uint32_t size);

#ifdef	__DEBUG__
#include <stdio.h>

#define	MAX_TRACE_BUFFER	300

#define	PRINT(str)	printf(str)
#define	DEBUG(str,  arg)	\
{						\
	char	trace[MAX_TRACE_BUFFER];		\
	snprintf(trace,MAX_TRACE_BUFFER,str,arg);	\
	printf(trace);							\
}
#define	PRINT_BUFFER(msg, buf, len)		\
{									\
	uint16_t	i = 0;			\
	uint32_t	c = 0;			\
	char	trace[MAX_TRACE_BUFFER];	\
	snprintf(trace, MAX_TRACE_BUFFER, "\n\t %s:",msg);	\
	printf(trace); 	\
	serial_uart_debug_trace(buf, len);			\
	printf("\n");									\
}
#define	ASSERT_STR(x, str)	{if(!(x)) {while(1);}}
#else
#define	PRINT(str)
#define	DEBUG(str,  arg)
#define	PRINT_BUFFER(msg, buf, len)
#define	ASSERT_STR(x, str)

#endif

#endif
