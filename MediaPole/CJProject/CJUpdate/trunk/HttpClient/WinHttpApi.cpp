
#include "stdafx.h"
#include "WinHttpApi.h"
CWinHttpApi::CWinHttpApi():
hInternet(NULL)
,hHttp(NULL)
,hHttpData(NULL)
{
}
CWinHttpApi::~CWinHttpApi()
{
}
void CWinHttpApi::Gethttpdata()
{
	DWORD dwSize = 0;
	DWORD dwDownloaded = 0;
	DWORD dwWritten = 0;
	LPSTR pszOutBuffer;
	BOOL  bResults = FALSE;
	HINTERNET  hSession = NULL, 
		hConnect = NULL,
		hRequest = NULL;

	// Use WinHttpOpen to obtain a session handle.
	hSession = WinHttpOpen( L"WinHTTP Example/1.0",  
		WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		WINHTTP_NO_PROXY_NAME, 
		WINHTTP_NO_PROXY_BYPASS, 0 );

	// Specify an HTTP server.
	if( hSession )
		hConnect = WinHttpConnect( hSession, L"192.168.10.177",
		8080, 0 );

	// Create an HTTP request handle.
	if( hConnect )
		hRequest = WinHttpOpenRequest( hConnect, L"GET", L"asf-logo-wide.gif",
		NULL, WINHTTP_NO_REFERER, 
		NULL,NULL);
		//WINHTTP_DEFAULT_ACCEPT_TYPES, 
		//WINHTTP_FLAG_SECURE );

	// Send a request.
	if( hRequest )
		bResults = WinHttpSendRequest( hRequest,
		WINHTTP_NO_ADDITIONAL_HEADERS, 0,
		WINHTTP_NO_REQUEST_DATA, 0, 
		0, 0 );


	// End the request.
	if( bResults )
		bResults = WinHttpReceiveResponse( hRequest, NULL );
	HANDLE hFile;
	hFile = CreateFile( _T("asf-logo-wide.gif"), GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );

	// Keep checking for data until there is nothing left.
	if( bResults )
	{
		do 
		{
			// Check for available data.
			dwSize = 0;
			if( !WinHttpQueryDataAvailable( hRequest, &dwSize ) )
				printf( "Error %u in WinHttpQueryDataAvailable.\n",
				GetLastError( ) );

			// Allocate space for the buffer.
			pszOutBuffer = new char[dwSize+1];
			if( !pszOutBuffer )
			{
				printf( "Out of memory\n" );
				dwSize=0;
			}
			else
			{
				// Read the data.
				ZeroMemory( pszOutBuffer, dwSize+1 );
				
				if( !WinHttpReadData( hRequest, (LPVOID)pszOutBuffer, 
					dwSize, &dwDownloaded ) )
					printf( "Error %u in WinHttpReadData.\n", GetLastError( ) );
				else
					WriteFile( hFile, pszOutBuffer, dwDownloaded, &dwWritten, NULL );

				// Free the memory allocated to the buffer.
				delete [] pszOutBuffer;
			}
		} while( dwSize > 0 );
	}
	CloseHandle( hFile );

	// Report any errors.
	if( !bResults )
		printf( "Error %d has occurred.\n", GetLastError( ) );

	// Close any open handles.
	if( hRequest ) WinHttpCloseHandle( hRequest );
	if( hConnect ) WinHttpCloseHandle( hConnect );
	if( hSession ) WinHttpCloseHandle( hSession );

}