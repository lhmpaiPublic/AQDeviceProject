#include <stdio.h>
#include <pthread.h>

#include <aqdevice/serial_uart_debug.h>
#include <aqdevice/serial_uart.h>
#include <aqdevice/AQCmdformat.h>
#include <aqdevice/DeviceCmd.h>
#define ReaderModeType   0

#if 0
uint8_t	g_readbuffer[255];
pthread_t		g_readthread;
uint8_t	g_readsize;
typedef void * (*puart_read_thread_handler_t)   (void * pParam);

void	read_function(void *data)
{
	//while(1)
	{
		 int i = 0;
		uint8_t	*pt = g_readbuffer;
		serial_uart_read(pt, 3);
		PRINT_BUFFER("r", pt, 3);
		pt+=2;
		i = (int)*pt;
		i+=2;	// CRC
		//pt++;
		g_readsize = serial_uart_read(pt, i);
		PRINT_BUFFER("r", pt, g_readsize);

		sleep(1);
	}
}
#endif
unsigned int ReaderEventMessage(void* lpThreadParameter, AQEventReaderKind readkind, unsigned char* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case TargetDiscovered:
		{
			printf("Card Detect\n");
			ReaderModeDiscovered targettype = (ReaderModeDiscovered)eventdata[0];
			switch(targettype)
			{
			case TypeA:
				{
				}break;
			case MifareEtcTag:
				{
				}break;
			case Mifare1k4k:
				{

				}break;
			case TypeB:
				{

				}break;
			case Felica:
				{

				}break;
			case Iso15693:
				{

				}break;
			}
		}break;
	case TargetEventLost:
		{
			printf("Card Lost\n");
		}break;
	}
	return 0;
}
int main(int argc, char *argv[])
{
//0200011095CF 
#if 0
	int res = 0;
	int status;
	uint8_t	sendbuf[] ={0x02,0x00, 0x01, 0x10, 0x95, 0xCF};
	uint8_t	recvbuf[255];

	serial_uart_initialize();
	memset(recvbuf, 0, 255);

	res = serial_uart_open("/dev/ttyUSB1");
	if(res > 0)
	{
		printf("serial port open ok : %d\n", res);

		pthread_create(&g_readthread,NULL,(puart_read_thread_handler_t) read_function,NULL);

		PRINT_BUFFER("s", sendbuf,6);
		serial_uart_write(sendbuf, 6);
		//serial_uart_read(recvbuf, 7);
		//PRINT_BUFFER("r", recvbuf,7);

		pthread_join(g_readthread, (void**)&status);

		printf("Read Thread Status %d \n",status);
		serial_uart_close();
	}
#endif
	AQErrorCode err;
	char	buf[20];
	int buf_size = 20;
	err = initAQNFC("/dev/ttyUSB1", NULL);

	err = AQDeviceVersion(buf, &buf_size);

	printf("F/W Version %s\n", buf);

	AQPollingReaderType ReaderType;
	switch(ReaderModeType)
	{
	case 0: ReaderType = Reader_TypeA;
		break;
	case 1: ReaderType = Reader_TypeB;
		break;
	case 2: ReaderType = Reader_Felica212;
		break;
	case 3: ReaderType = Reader_Felica424;
		break;
	case 4: ReaderType = Reader_Iso15693;
		break;
	}
	if(SetNFCReaderMode((READEREVENTFUNC_ROUTINE)ReaderEventMessage, ReaderType)==Any_Ok)
	{
		printf("Reader Mode Start Ok\n");
	}
	

	getchar();
	//for(int i = 0 ; i < 10 < i++)
	{printf("\n");}
	AQCmd_Release();
	return 0;
}
