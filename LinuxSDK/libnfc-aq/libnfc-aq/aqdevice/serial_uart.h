#ifndef _SERIAL_UART_H_
#define  _SERIAL_UART_H_
#ifdef __cplusplus
	extern "C" {
#endif

#include "aqNfcTypes.h"

typedef struct _SerialMember{
	int m_hIDComDev; // Handle
	char m_cOpened;
}SerialMember;

char Serial_Open(SerialMember* _GSerial, char* nPort);
char Serial_Close(SerialMember* _GSerial);
int	Serial_ReadData(SerialMember _GSerial, uint8_t* pBuffer, int nNbBytesToRead);
int	Serial_SendData(SerialMember _GSerial, uint8_t* pBuffer, int nNbBytesToWrite);
char Serial_IsOpened(SerialMember _GSerial);


void serial_uart_initialize(void);
int serial_uart_open(char* nPort);
void serial_uart_close(void);
int	serial_uart_read(uint8_t* pBuffer, int nNbBytesToRead);
int	serial_uart_write(uint8_t* pBuffer, int nNbBytesToWrite);
int	serial_uart_is_opened(void);

#ifdef __cplusplus
}
#endif

#endif