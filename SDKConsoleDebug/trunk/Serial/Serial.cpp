// Serial.cpp

#define FC_DTRDSR       0x01
#define FC_RTSCTS       0x02
#define FC_XONXOFF      0x04
#define ASCII_BEL       0x07
#define ASCII_BS        0x08
#define ASCII_LF        0x0A
#define ASCII_CR        0x0D
#define ASCII_XON       0x11
#define ASCII_XOFF      0x13

#include <stdio.h>
#include <windows.h>
#include "Serial.h"

BOOL Serial_Open(SerialMember* _GSerial, char* nPort)
{
	char szPort[15];
	char szComParams[50];
	DCB dcb;
	COMMTIMEOUTS CommTimeOuts;
	unsigned char ucSet;
	DWORD dwError;

	if(_GSerial==NULL || nPort==NULL) return FALSE;
	if( _GSerial->m_bOpened ) return( TRUE );
	sprintf_s( szPort, 15, "%s", nPort );
	_GSerial->m_hIDComDev = CreateFile( szPort, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL );
	if( _GSerial->m_hIDComDev == NULL ) return( FALSE );

	memset( &_GSerial->m_OverlappedRead, 0, sizeof( OVERLAPPED ) );
 	memset( &_GSerial->m_OverlappedWrite, 0, sizeof( OVERLAPPED ) );

	CommTimeOuts.ReadIntervalTimeout = 0xFFFFFFFF;
	CommTimeOuts.ReadTotalTimeoutMultiplier = 0;
	CommTimeOuts.ReadTotalTimeoutConstant = 0;
	CommTimeOuts.WriteTotalTimeoutMultiplier = 0;
	CommTimeOuts.WriteTotalTimeoutConstant = 5000;
	SetCommTimeouts( _GSerial->m_hIDComDev, &CommTimeOuts );

	sprintf_s( szComParams, 50, "%s:%d,n,8,1", nPort, 115200 );

	_GSerial->m_OverlappedRead.hEvent = CreateEvent( NULL, TRUE, FALSE, NULL );
	_GSerial->m_OverlappedWrite.hEvent = CreateEvent( NULL, TRUE, FALSE, NULL );

	dcb.DCBlength = sizeof( DCB );
	GetCommState( _GSerial->m_hIDComDev, &dcb );
	dcb.BaudRate = 115200;
	dcb.ByteSize = 8;

	ucSet = (unsigned char) ( ( FC_RTSCTS & FC_DTRDSR ) != 0 );
	ucSet = (unsigned char) ( ( FC_RTSCTS & FC_RTSCTS ) != 0 );
	ucSet = (unsigned char) ( ( FC_RTSCTS & FC_XONXOFF ) != 0 );
	if( !SetCommState( _GSerial->m_hIDComDev, &dcb ) ||
		!SetupComm( _GSerial->m_hIDComDev, 10000, 10000 ) ||
		_GSerial->m_OverlappedRead.hEvent == NULL ||
		_GSerial->m_OverlappedWrite.hEvent == NULL ){
		dwError = GetLastError();
		if( _GSerial->m_OverlappedRead.hEvent != NULL ) CloseHandle( _GSerial->m_OverlappedRead.hEvent );
		if( _GSerial->m_OverlappedWrite.hEvent != NULL ) CloseHandle( _GSerial->m_OverlappedWrite.hEvent );
		CloseHandle( _GSerial->m_hIDComDev );
		return( FALSE );
		}
	_GSerial->m_bOpened = TRUE;
	return( _GSerial->m_bOpened );
}

BOOL Serial_Close( SerialMember* _GSerial )
{

	if(_GSerial==NULL || !_GSerial->m_bOpened || _GSerial->m_hIDComDev == NULL ) return( TRUE );

	if( _GSerial->m_OverlappedRead.hEvent != NULL ) CloseHandle( _GSerial->m_OverlappedRead.hEvent );
	if( _GSerial->m_OverlappedWrite.hEvent != NULL ) CloseHandle( _GSerial->m_OverlappedWrite.hEvent );
	CloseHandle( _GSerial->m_hIDComDev );
	_GSerial->m_bOpened = FALSE;
	_GSerial->m_hIDComDev = NULL;

	return( TRUE );

}

BOOL Serial_WriteCommByte(SerialMember* _GSerial, unsigned char ucByte )
{
	BOOL bWriteStat;
	DWORD dwBytesWritten;

	bWriteStat = WriteFile( _GSerial->m_hIDComDev, (LPSTR) &ucByte, 1, &dwBytesWritten, &_GSerial->m_OverlappedWrite );
	if( !bWriteStat && ( GetLastError() == ERROR_IO_PENDING ) ){
		if( WaitForSingleObject( _GSerial->m_OverlappedWrite.hEvent, 1000 ) ) dwBytesWritten = 0;
		else{
			GetOverlappedResult( _GSerial->m_hIDComDev, &_GSerial->m_OverlappedWrite, &dwBytesWritten, FALSE );
			_GSerial->m_OverlappedWrite.Offset += dwBytesWritten;
			}
		}

	return( TRUE );

}

int Serial_SendData(SerialMember _GSerial, const unsigned char *buffer, int size )
{
	DWORD dwBytesWritten = 0;
	int i;
	if( !_GSerial.m_bOpened || _GSerial.m_hIDComDev == NULL ) return( 0 );

	for( i=0; i<size; i++ ){
		Serial_WriteCommByte(&_GSerial, buffer[i] );
		dwBytesWritten++;
		}

	return( (int) dwBytesWritten );

}

int Serial_ReadDataWaiting( SerialMember _GSerial )
{
	DWORD dwErrorFlags;
	COMSTAT ComStat;
	if( !_GSerial.m_bOpened || _GSerial.m_hIDComDev == NULL ) return( 0 );
	ClearCommError( _GSerial.m_hIDComDev, &dwErrorFlags, &ComStat );
	return( (int) ComStat.cbInQue );
}

int Serial_ReadData( SerialMember _GSerial , void *buffer, int limit )
{
	BOOL bReadStatus;
	DWORD dwBytesRead, dwErrorFlags;
	COMSTAT ComStat;
	if( !_GSerial.m_bOpened || _GSerial.m_hIDComDev == NULL ) return( 0 );
	ClearCommError( _GSerial.m_hIDComDev, &dwErrorFlags, &ComStat );
	if( !ComStat.cbInQue ) return( 0 );

	dwBytesRead = (DWORD) ComStat.cbInQue;
	if( limit < (int) dwBytesRead ) dwBytesRead = (DWORD) limit;

	bReadStatus =(BOOL) ReadFile( _GSerial.m_hIDComDev, buffer, dwBytesRead, &dwBytesRead, &_GSerial.m_OverlappedRead );
	if( !bReadStatus ){
		if( GetLastError() == ERROR_IO_PENDING ){
			WaitForSingleObject( _GSerial.m_OverlappedRead.hEvent, 2000 );
			return( (int) dwBytesRead );
			}
		return( 0 );
		}

	return( (int) dwBytesRead );

}
BOOL Serial_IsOpened( SerialMember _GSerial )
{
	return( _GSerial.m_bOpened ); 
}
