// Serial.h
#ifndef __SERIAL_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __SERIAL_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef struct _SerialMember{
	HANDLE m_hIDComDev;
	OVERLAPPED m_OverlappedRead;
	OVERLAPPED m_OverlappedWrite;
	BOOL m_bOpened;
}SerialMember;

BOOL Serial_Open(SerialMember* _GSerial, char* nPort);
BOOL Serial_Close( SerialMember* _GSerial);

int Serial_ReadData(SerialMember _GSerial,  void *, int );
int Serial_SendData(SerialMember _GSerial,  const unsigned char *, int );
int Serial_ReadDataWaiting( SerialMember _GSerial);

BOOL Serial_IsOpened( SerialMember _GSerial);
BOOL Serial_WriteCommByte(SerialMember* _GSerial,  unsigned char);

#endif //__SERIAL_74F736E25AB94b5dA789E4730F58F2A1_H__