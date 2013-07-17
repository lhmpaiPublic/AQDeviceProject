#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <time.h>
#include <stdio.h>
#include <errno.h>

#include <serial_uart_debug.h>
#include <serial_uart.h>

typedef struct
{
	int nHandle;
	char	nOpened;
	struct termios nIoConfigBackup;
	struct termios nIoConfig;
}serialuart_ComPortContext_t;

/*-----------------------------------------------------------------------------------
                                COM PORT CONFIGURATION
------------------------------------------------------------------------------------*/
#define DAL_BAUD_RATE  B115200

/*-----------------------------------------------------------------------------------
                                      VARIABLES
------------------------------------------------------------------------------------*/
static serialuart_ComPortContext_t gComPortContext;


char Serial_Open(SerialMember* _GSerial, char* nPort)
{
	char	opened = 0 ;
	serial_uart_initialize();
	opened = serial_uart_open(nPort);

	_GSerial->m_hIDComDev = gComPortContext.nHandle;
	_GSerial->m_cOpened = gComPortContext.nOpened;
	
	return opened;
}
char Serial_Close(SerialMember* _GSerial)
{
	serial_uart_close();
	_GSerial->m_hIDComDev = gComPortContext.nHandle;
	_GSerial->m_cOpened = gComPortContext.nOpened;

	return 1;
}
int	Serial_ReadData(SerialMember _GSerial, uint8_t* pBuffer, int nNbBytesToRead)
{
	int len = serial_uart_read(pBuffer, nNbBytesToRead);
	PRINT_BUFFER("Read Buffer",pBuffer,len);
	return  len;
}
int	Serial_SendData(SerialMember _GSerial, uint8_t* pBuffer, int nNbBytesToWrite)
{
	PRINT_BUFFER("Send Buffer",pBuffer,nNbBytesToWrite);
	return serial_uart_write(pBuffer, nNbBytesToWrite);
}
char Serial_IsOpened(SerialMember _GSerial)
{
	return serial_uart_is_opened();
}

void serial_uart_initialize(void)
{
	memset(&gComPortContext, 0, sizeof(serialuart_ComPortContext_t));
	return;
}
int serial_uart_open(char* nPort)
{
	char * pComPort;
	//int          nComStatus;
	int		ret;

	//pComPort = "/dev/ttyUSB1";
	pComPort = nPort;

	gComPortContext.nHandle = open(pComPort, O_RDWR | O_NOCTTY);
	if(gComPortContext.nHandle < 0)
	{
		DEBUG("serial port open fail %d \n",	gComPortContext.nHandle);
		return gComPortContext.nHandle;
	}
	gComPortContext.nOpened = 1;

	
	/*
	*  Now configure the com port
	*/
	ret = tcgetattr(gComPortContext.nHandle, &gComPortContext.nIoConfigBackup); /* save the old io config */
	if (ret == -1)
	{
	  /* tcgetattr failed -- it is likely that the provided port is invalid */
	  // *pLinkHandle = NULL;
	  //return PHNFCSTVAL(CID_NFC_DAL, NFCSTATUS_INVALID_DEVICE);
	  	close(gComPortContext.nHandle);
	  	DEBUG("tcgetattr error %d \n", ret);
		return ret;
	}
	ret = fcntl(gComPortContext.nHandle, F_SETFL, 0); /* Makes the read blocking (default).  */
	ASSERT_STR(ret != -1, "fcntl failed");
	/* Configures the io */
	memset((void *)&gComPortContext.nIoConfig, (int)0, (size_t)sizeof(struct termios));
	/*
	BAUDRATE: Set bps rate. You could also use cfsetispeed and cfsetospeed.
	CRTSCTS : output hardware flow control (only used if the cable has
	          all necessary lines. See sect. 7 of Serial-HOWTO)
	CS8     : 8n1 (8bit,no parity,1 stopbit)
	CLOCAL  : local connection, no modem contol
	CREAD   : enable receiving characters
	*/
	gComPortContext.nIoConfig.c_cflag = DAL_BAUD_RATE | CS8 | CLOCAL | CREAD;  /* Control mode flags */
	gComPortContext.nIoConfig.c_iflag = IGNPAR;                                          /* Input   mode flags : IGNPAR  Ignore parity errors */
	gComPortContext.nIoConfig.c_oflag = 0;                                               /* Output  mode flags */
	gComPortContext.nIoConfig.c_lflag = 0;                                               /* Local   mode flags. Read mode : non canonical, no echo */
	gComPortContext.nIoConfig.c_cc[VTIME] = 0;                                           /* Control characters. No inter-character timer */
	gComPortContext.nIoConfig.c_cc[VMIN]  = 1;                                           /* Control characters. Read is blocking until X characters are read */

	 /*
	TCSANOW  Make changes now without waiting for data to complete
	TCSADRAIN   Wait until everything has been transmitted
	TCSAFLUSH   Flush input and output buffers and make the change
	*/
	ret = tcsetattr(gComPortContext.nHandle, TCSANOW, &gComPortContext.nIoConfig);
	ASSERT_STR(ret != -1, "tcsetattr failed");

	/*
	On linux the DTR signal is set by default. That causes a problem for pn544 chip
	because this signal is connected to "reset". So we clear it. (on windows it is cleared by default).
	*/
	/*
	ret = ioctl(gComPortContext.nHandle, TIOCMGET, &nComStatus);
	ASSERT_STR(ret != -1, "ioctl TIOCMGET failed");
	nComStatus &= ~TIOCM_DTR;
	ret = ioctl(gComPortContext.nHandle, TIOCMSET, &nComStatus);
	ASSERT_STR(ret != -1, "ioctl TIOCMSET failed");
	DEBUG("Com port status = %d\n", nComStatus);
	*/
	//usleep(10000); /* Mandatory sleep so that the DTR line is ready before continuing */	
	return gComPortContext.nHandle;	
}


static struct timeval timeval_remaining(struct timespec timeout) {
    struct timespec now;
    struct timeval delta;
    clock_gettime(CLOCK_MONOTONIC, &now);

    delta.tv_sec = timeout.tv_sec - now.tv_sec;
    delta.tv_usec = (timeout.tv_nsec - now.tv_nsec) / (long)1000;

    if (delta.tv_usec < 0) {
        delta.tv_usec += 1000000;
        delta.tv_sec--;
    }
    if (delta.tv_sec < 0) {
        delta.tv_sec = 0;
        delta.tv_usec = 0;
    }
    return delta;
}

void serial_uart_close(void)
{
	if(gComPortContext.nOpened == 1)
	{
		close(gComPortContext.nHandle);
		gComPortContext.nHandle = 0;
		gComPortContext.nOpened = 0;
	}
	return;
}
int	serial_uart_read(uint8_t* pBuffer, int nNbBytesToRead)
{
	 int ret;
	int numRead = 0;
	int toRead = 0;
	struct timeval tv;
	struct timeval *ptv;
	struct timespec timeout;
	fd_set rfds;

	ASSERT_STR(gComPortContext.nOpened == 1, "read called but not opened!");
	DEBUG("_uart_read() called to read %d bytes\n", nNbBytesToRead);

	//read_property();

	// Read timeout:
	// FW mode: 10s timeout
	// 1 byte read: steady-state LLC length read, allowed to block forever
	// >1 byte read: LLC payload, 100ms timeout (before pn544 re-transmit)
	//if (nNbBytesToRead > 1 && !libnfc_firmware_mode) {
#if 0	
	if (nNbBytesToRead > 1) {
	    clock_gettime(CLOCK_MONOTONIC, &timeout);
	    timeout.tv_nsec += 100000000;
	    if (timeout.tv_nsec > 1000000000) {
	        timeout.tv_sec++;
	        timeout.tv_nsec -= 1000000000;
	    }
	    ptv = &tv;
	/*
	} else if (libnfc_firmware_mode) {
	    clock_gettime(CLOCK_MONOTONIC, &timeout);
	    timeout.tv_sec += 10;
	    ptv = &tv;
	 */
	} else {
	    ptv = NULL;
	}
#endif

	ret = read(gComPortContext.nHandle, pBuffer, 3);
	if(ret > 0 )
	{
		DEBUG("read %d bytes \n", ret);
		numRead+=ret;
		toRead = *(pBuffer+2);
		//DEBUG("to read %d \n", toRead);
		toRead+=ret;
		toRead+=2; // CRC Len
		while (numRead < toRead) {
#if 0
		   FD_ZERO(&rfds);
		   FD_SET(gComPortContext.nHandle, &rfds);

		   if (ptv) {
		      tv = timeval_remaining(timeout);
		      ptv = &tv;
		   }

		   ret = select(gComPortContext.nHandle + 1, &rfds, NULL, NULL, ptv);
		   if (ret < 0) {
		       DEBUG("select() errno=%d", errno);
		       if (errno == EINTR || errno == EAGAIN) {
		           continue;
		       }
		       return -1;
		   } else if (ret == 0) {
		       PRINT("timeout!\n");
		      // break;  // return partial response
		   }
#endif
		   
		   ret = read(gComPortContext.nHandle, pBuffer + numRead, toRead - numRead);
		   if (ret > 0) {
		       //ret = apply_errors(pBuffer + numRead, ret);
		       DEBUG("read %d bytes\n", ret);
		       numRead += ret;
		   } else if (ret == 0) {
		       PRINT("_uart_read() EOF\n");
		       return 0;
		   } else {
		       DEBUG("_uart_read() errno=%d\n", errno);
		       if (errno == EINTR || errno == EAGAIN) {
		           continue;
		       }
		       return -1;
		   }
		}
	}
	return numRead+3;
}
int	serial_uart_write(uint8_t* pBuffer, int nNbBytesToWrite)
{
	int ret;
	int numWrote = 0;

	ASSERT_STR(gComPortContext.nOpened == 1, "write called but not opened!");
	DEBUG("_uart_write() called to write %d bytes\n", nNbBytesToWrite);

	while (numWrote < nNbBytesToWrite) {
	ret = write(gComPortContext.nHandle, pBuffer + numWrote, nNbBytesToWrite - numWrote);
	if (ret > 0) {
	    DEBUG("wrote %d bytes\n", ret);
	    numWrote += ret;
	} else if (ret == 0) {
	    PRINT("_uart_write() EOF\n");
	    return -1;
	} else {
	    DEBUG("_uart_write() errno=%d\n", errno);
	    if (errno == EINTR || errno == EAGAIN) {
	        continue;
	    }
	    return -1;
	}
	}

	return numWrote;
}
int	serial_uart_is_opened(void)
{
	return gComPortContext.nOpened;
}


