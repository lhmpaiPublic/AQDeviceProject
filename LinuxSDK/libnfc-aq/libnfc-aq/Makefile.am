ACLOCAL_AMFLAGS = -I m4

DEFS				= @DEFS@ -D__DEBUG__
AM_CFLAGS = -I. -I$(top_srcdir)/aqdevice -lpthread -lstdc++
AM_LDFLAGS = 

SUBDIRS	= \
		aqdevice


bin_PROGRAMS		= uart_test
uart_test_SOURCES 	= uart_test.c 
uart_test_LDADD		=$(top_srcdir)/aqdevice/libaqdevice.a


