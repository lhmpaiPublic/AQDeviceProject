
#include "stdafx.h"
#include "HttpApi.h"
CHttpApi::CHttpApi():
hInternet(NULL)
,hHttp(NULL)
,hHttpData(NULL)
,hURL(NULL)
{
}
CHttpApi::~CHttpApi()
{
	if(hInternet)
	{
		InternetCloseHandle(hInternet); hInternet=NULL;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp=NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
}
BOOL CHttpApi::initinternet()
{
	if(hInternet==NULL)
	{
		hInternet=InternetOpen("HTTP", INTERNET_OPEN_TYPE_PRECONFIG,	NULL, NULL, 0);
	}
// 	if(hInternet==NULL)
// 	{
// 		hInternet=InternetOpen("HTTP", INTERNET_OPEN_TYPE_DIRECT,	NULL, NULL, 0);
// 	}
	if(hInternet==NULL)
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CHttpApi::OpenHttpConnect(CString HttpServer, CString ObjName, CString& Read)
{
	DWORD dwRead;
	DWORD size;
	CHAR buf[65536];
	if (hInternet == NULL)  
	{
		return FALSE;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	hHttp=InternetConnect(hInternet,HttpServer,8080,"","",INTERNET_SERVICE_HTTP,0,0);
	if (hHttp == NULL)
	{
		return FALSE;
	}
	hHttpData = HttpOpenRequest(hHttp, _T("GET"), ObjName, NULL, NULL, NULL, INTERNET_FLAG_KEEP_CONNECTION, 0);
	if (hHttpData == NULL)
	{
		return FALSE;
	}
	HttpSendRequest(hHttpData, NULL, 0, NULL, 0);
	do 
	{
		dwRead=0;
		size=0;
		InternetQueryDataAvailable(hHttpData, &size, 0, 0);
		InternetReadFile(hHttpData, buf, 65536-1, &dwRead);
		buf[dwRead]=0;
		Read+=buf;
	} while (dwRead!=0);
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	return TRUE;
}
BOOL CHttpApi::HttpDownload(CString URL, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hURL)
	{
		InternetCloseHandle(hURL); hURL = NULL;
	}
	hURL=InternetOpenUrl(hInternet,URL,NULL, 0, INTERNET_FLAG_RELOAD, 0);
	if (hURL == NULL)
	{
		return FALSE;
	}
	MSG Message;
	HANDLE hFile;
	hFile = CreateFile( LocalName, GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead, dwWritten; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hURL, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( hURL, buf, size, &dwRead );
		WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
		delete buf;
		if(PeekMessage(&Message, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&Message);
			DispatchMessage(&Message);
		}
	} while (dwRead!=0);
	CloseHandle( hFile );
	if(hURL)
	{
		InternetCloseHandle(hURL); hURL = NULL;
	}
	return TRUE;
}
BOOL CHttpApi::UseHttpSendReqEx(HINTERNET hRequest, DWORD dwPostSize)
{
	INTERNET_BUFFERS BufferIn;
	DWORD dwBytesWritten;
	int n;
	BYTE pBuffer[1024];
	BOOL bRet;
	BufferIn.dwStructSize = sizeof( INTERNET_BUFFERS ); // Must be set or error will occur
	BufferIn.Next = NULL; 
	BufferIn.lpcszHeader = NULL;
	BufferIn.dwHeadersLength = 0;
	BufferIn.dwHeadersTotal = 0;
	BufferIn.lpvBuffer = NULL;                
	BufferIn.dwBufferLength = 0;
	BufferIn.dwBufferTotal = dwPostSize; // This is the only member used other than dwStructSize
	BufferIn.dwOffsetLow = 0;
	BufferIn.dwOffsetHigh = 0;
	if(!HttpSendRequestEx( hRequest, &BufferIn, NULL, 0, 0))
	{
		return FALSE;
	}
	FillMemory(pBuffer, 1024, 'D'); // Fill buffer with data
	bRet=TRUE;
	for(n=1; n<=(int)dwPostSize/1024 && bRet; n++)
	{
		bRet=InternetWriteFile( hRequest, pBuffer, 1024, &dwBytesWritten);
	}

	if(!bRet)
	{
		return FALSE;
	}
	if(!HttpEndRequest(hRequest, NULL, 0, 0))
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CHttpApi::HttpConnectDownload(CString ObjName, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	char szExtraInfo [MAX_PATH];
	char szHostName  [MAX_PATH];
	char szPassword  [MAX_PATH];
	char szScheme  [MAX_PATH];
	char szUrlPath  [MAX_PATH * 4];
	char szUserName  [MAX_PATH];

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(ObjName, sizeof(URL_COMPONENTS), NULL, &urlcomponent);

	urlcomponent.nScheme;
	hHttp=InternetConnect(hInternet,urlcomponent.lpszHostName,urlcomponent.nPort,
		urlcomponent.lpszUserName,
		urlcomponent.lpszPassword,
		INTERNET_SERVICE_HTTP
		,0,0);
	if (hHttp == NULL)
	{
		return FALSE;
	}
	hHttpData = HttpOpenRequest(hHttp, _T("POST"), ObjName, NULL, NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if (hHttpData == NULL)
	{
		return FALSE;
	}
	if(UseHttpSendReqEx(hHttpData, 2048))
	{
		HANDLE hFile;
		hFile = CreateFile( LocalName, GENERIC_WRITE, 0, NULL,
			CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
		DWORD size;
		DWORD dwRead, dwWritten; //, Recv=0;
		char* buf = NULL;
		do 
		{
			InternetQueryDataAvailable( hHttpData, &size, 0, 0 );
			buf = new char[size];
			InternetReadFile( hHttpData, buf, size, &dwRead );
			WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
			delete buf;

		} while (dwRead!=0);
		CloseHandle( hFile );
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	return TRUE;
}
BOOL CHttpApi::HttpConnectUpload(CString ObjName, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	char szExtraInfo [MAX_PATH];
	char szHostName  [MAX_PATH];
	char szPassword  [MAX_PATH];
	char szScheme  [MAX_PATH];
	char szUrlPath  [MAX_PATH * 4];
	char szUserName  [MAX_PATH];

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(ObjName, sizeof(URL_COMPONENTS), NULL, &urlcomponent);

	urlcomponent.nScheme;
	hHttp=InternetConnect(hInternet,urlcomponent.lpszHostName,urlcomponent.nPort,
		urlcomponent.lpszUserName,
		urlcomponent.lpszPassword,
		INTERNET_SERVICE_HTTP
		,0,0);
	if (hHttp == NULL)
	{
		return FALSE;
	}
	HANDLE hFile = CreateFile( LocalName, GENERIC_READ, FILE_SHARE_READ, NULL,
		OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	if(hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	INTERNET_BUFFERS BufferIn = {0};
	BYTE pBuffer[1024];

	hHttpData = HttpOpenRequest(hHttp, _T("POST"), urlcomponent.lpszUrlPath, NULL,
		NULL,NULL, INTERNET_FLAG_KEEP_CONNECTION && INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if (hHttpData == NULL)
	{
		return FALSE;
	}


	DWORD dwBytesRead;
	DWORD dwBytesWritten;
	DWORD sum = 0;
	BufferIn.dwStructSize = sizeof( INTERNET_BUFFERS);
	BufferIn.dwBufferTotal = GetFileSize(hFile, NULL);


	if(HttpSendRequestEx(hHttpData, &BufferIn, NULL, 0, 0))
	{
		do 
		{
			SetFilePointer( hFile, sum, NULL, FILE_BEGIN );
			if(!(ReadFile(hFile, pBuffer, sizeof(pBuffer), &dwBytesRead, NULL)))
			{
				break;
			}
			InternetSetFilePointer( hHttpData, sum, NULL, FILE_BEGIN, 0 );

			if(!(InternetWriteFile(hHttpData, pBuffer, dwBytesRead, &dwBytesWritten)))
			{
				break;
			}
			sum += dwBytesWritten;
		} while (dwBytesRead == sizeof(pBuffer));

		HttpEndRequest(hHttpData, NULL, 0, 0);
	}
	CloseHandle( hFile );
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	return TRUE;
}
BOOL CHttpApi::HttpConnectUpload2(CString ObjName, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	char szExtraInfo [MAX_PATH];
	char szHostName  [MAX_PATH];
	char szPassword  [MAX_PATH];
	char szScheme  [MAX_PATH];
	char szUrlPath  [MAX_PATH * 4];
	char szUserName  [MAX_PATH];

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(ObjName, sizeof(URL_COMPONENTS), NULL, &urlcomponent);

	urlcomponent.nScheme;
	hHttp=InternetConnect(hInternet,urlcomponent.lpszHostName,urlcomponent.nPort,
		urlcomponent.lpszUserName,
		urlcomponent.lpszPassword,
		INTERNET_SERVICE_HTTP
		,0,0);
	if (hHttp == NULL)
	{
		return FALSE;
	}
	HANDLE hFile = CreateFile( LocalName, GENERIC_READ, FILE_SHARE_READ, NULL,
		OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	if(hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	INTERNET_BUFFERS BufferIn = {0};
	BYTE pBuffer[1024];

	hHttpData = HttpOpenRequest(hHttp, _T("PUT"), LocalName, NULL,
		NULL,NULL, 0, 0);
	if (hHttpData == NULL)
	{
		return FALSE;
	}

	DWORD dwBytesRead;
	DWORD dwBytesWritten;
	DWORD sum = 0;
	BufferIn.dwStructSize = sizeof( INTERNET_BUFFERS);
	BufferIn.dwBufferTotal = GetFileSize(hFile, NULL);

	if(HttpSendRequestEx(hHttpData, &BufferIn, NULL, HSR_INITIATE, 0))
	{
		do 
		{
			SetFilePointer( hFile, sum, NULL, FILE_BEGIN );
			if(!(ReadFile(hFile, pBuffer, sizeof(pBuffer), &dwBytesRead, NULL)))
			{
				break;
			}
			InternetSetFilePointer( hHttpData, sum, NULL, FILE_BEGIN, 0 );

			if(!(InternetWriteFile(hHttpData, pBuffer, dwBytesRead, &dwBytesWritten)))
			{
				break;
			}
			sum += dwBytesWritten;
		} while (dwBytesRead == sizeof(pBuffer));
		CloseHandle( hFile );
		HttpEndRequest(hHttpData, NULL, 0, 0);
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	return TRUE;
}
void CHttpApi::HttpPutFile(LPCTSTR wszServerURL, LPCTSTR wszRemoteFilePath, 
				 LPCTSTR wszLocalFilePath, WORD nPort, 
				 LPCTSTR wszLoginUserID, LPCTSTR wszLoginPassword )
{
	/*
	TCHAR wszServerURL[100]         = L"solergy.com";
	TCHAR wszLocalFilePath[100]     = L"\Program Files\hanaro\Sign_AS\7250.bmp";
	TCHAR wszRemoteFilePath[100]  = L"/hanaro/sign/as/7250.bmp";
	TCHAR wszLoginUserID[100]       = L"";
	TCHAR wszLoginPassword[100]  = L"";
	TCHAR nPort                              = 80;
	*/
	HINTERNET hInternet, hURL, hRequest;

	// 연결
	hInternet = InternetOpen( "HTTPFILE", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	if ( hInternet == NULL )
	{
		MessageBox( NULL, "인터넷이 연결되어 있지 않습니다.", "Warning", MB_OK);
		return; 
	}

	// url
	hURL = InternetConnect( hInternet, wszServerURL, nPort, 
		wszLoginUserID, wszLoginPassword, 
		INTERNET_SERVICE_HTTP, 0, 0);
	if ( hURL==NULL )
	{
		InternetCloseHandle( hInternet );
		MessageBox( NULL, "서버오류로 연결할 수 없습니다.", "Warning", MB_OK);
		return;
	}

	INTERNET_BUFFERS        iBuf = {0};
	iBuf.dwStructSize = sizeof( INTERNET_BUFFERS );

	hRequest = HttpOpenRequest( hURL, "POST", wszRemoteFilePath, "HTTP/1.1", NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE, 0 );
	if ( !hRequest )
	{
		InternetCloseHandle( hURL );
		InternetCloseHandle( hInternet );
		MessageBox( NULL, "Request open Failed", "Warning", MB_OK);
		return;
	}
	char *szHeader = "Content-Type: application/x-www-form-urlencoded";
	char* postdt = "222222222";

	if(HttpSendRequest(hRequest, szHeader, (DWORD)strlen(szHeader), (LPVOID)postdt, (DWORD)strlen(postdt))!=1)
	{
		MessageBox( NULL, "SendRequest Failed", "warning", MB_OK);
	}
	HANDLE hFile;
	hFile = CreateFile( _T("POSTtxt.html"), GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead, dwWritten; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hRequest, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( hRequest, buf, size, &dwRead );
		WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
		delete buf;

	} while (dwRead!=0);
	CloseHandle( hFile );
	InternetCloseHandle( hRequest );
	InternetCloseHandle( hInternet );
	InternetCloseHandle( hURL );

}
//---------------------------------------------------------------------------||

//-- Post_Query

//---------------------------------------------------------------------------||

char * CHttpApi::Post_Query (char * szURL, char * szPostData)

{
	HINTERNET hInternetRoot = InternetOpen( "TestWinINet",

		INTERNET_OPEN_TYPE_PRECONFIG,

		NULL,

		NULL,

		0);



	HINTERNET hInternetConnect = InternetConnect(   hInternetRoot,

		"192.168.10.177",

		8080,

		"",

		"",

		INTERNET_SERVICE_HTTP,

		0,

		0);



// 	HINTERNET hOpenRequest = HttpOpenRequest(   hInternetConnect,
// 
// 		"POST",
// 
// 		"fileb.jsp",
// 
// 		HTTP_VERSION,
// 
// 		"",
// 
// 		NULL,
// 
// 		INTERNET_FLAG_SECURE|INTERNET_FLAG_IGNORE_CERT_CN_INVALID|INTERNET_FLAG_IGNORE_CERT_DATE_INVALID,
// 
// 		0);

	HINTERNET hOpenRequest = HttpOpenRequest( hInternetConnect, "POST", "fileb.jsp?text2print=22222", "HTTP/1.1", NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE, 0 );
	if ( !hOpenRequest )
	{
		MessageBox( NULL, "Request open Failed", "Warning", MB_OK);
	}

	DWORD dwFlags = 0 ;
	dwFlags = SECURITY_FLAG_IGNORE_UNKNOWN_CA   |
	SECURITY_FLAG_IGNORE_REVOCATION              |
	SECURITY_FLAG_IGNORE_REDIRECT_TO_HTTP   |
	SECURITY_FLAG_IGNORE_REDIRECT_TO_HTTPS |
	SECURITY_FLAG_IGNORE_CERT_DATE_INVALID   |
	SECURITY_FLAG_IGNORE_CERT_CN_INVALID;
	InternetSetOption (hOpenRequest, INTERNET_OPTION_SECURITY_FLAGS, &dwFlags, sizeof(dwFlags));





	// post header

	char szLen[MAX_PATH] = {0};

	char szHeader[2048] = {0};



	wsprintf(szLen, "%d", lstrlen(szPostData));

	lstrcpy(szHeader, "Accept: text/*\r\n");

	lstrcat(szHeader, "User-Agent: Mozilla/4.0 (compatible; MSIE 5.0;* Windows NT)\r\n");

	lstrcat(szHeader, "Content-type: application/x-www-form-urlencoded\r\n");

	lstrcat(szHeader, "Content-length: ");

	lstrcat(szHeader, szLen);

	lstrcat(szHeader, "\r\n\n");



	HttpAddRequestHeaders(hOpenRequest, szHeader, -1L, HTTP_ADDREQ_FLAG_ADD);



	BOOL bSendRequest = HttpSendRequest(hOpenRequest,

		NULL,

		0,

		szPostData,

		lstrlen(szPostData));

	HANDLE hFile;
	hFile = CreateFile( _T("POSTtxt.html"), GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead, dwWritten; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hOpenRequest, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( hOpenRequest, buf, size, &dwRead );
		WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
		delete buf;

	} while (dwRead!=0);
	CloseHandle( hFile );


	

	BOOL bRet = InternetCloseHandle(hOpenRequest);
	bRet = InternetCloseHandle(hInternetConnect);
	bRet = InternetCloseHandle(hInternetRoot);
	return 0;

}

BOOL CHttpApi::UploadFile(LPCTSTR lpszFilePath, LPCTSTR lpszFileName, LPCTSTR lpResponseName)
{
	m_strBoundary = _T("kljsladfjlkasjdfljasdkfj");

	BOOL bResult = FALSE;
	INTERNET_BUFFERS BufferIn;

	HINTERNET hInternet = ::InternetOpen(_T("IDASClient"), INTERNET_OPEN_TYPE_PRECONFIG, 0, 0, 0);

	if(hInternet == NULL)
		return FALSE;

	HINTERNET hConnection = InternetConnect(hInternet, "192.168.10.177", 8080, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
	if(hConnection == NULL)
	{
		::InternetCloseHandle(hInternet);
		return FALSE;
	}

	HINTERNET hRequest = ::HttpOpenRequest(hConnection, _T("POST"), "file_upload.jsp", NULL, NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if(hRequest == NULL)
	{
		::InternetCloseHandle(hConnection);
		::InternetCloseHandle(hInternet);
		return FALSE;
	}


	// HTTP Header
	_bstr_t strHeader;
	strHeader  = _T("Content-Type: multipart/form-data; boundary=");
	strHeader += (LPCTSTR)m_strBoundary;

	::HttpAddRequestHeaders(hRequest, (LPCTSTR)strHeader, -1, 0);



	// Part Header
	_bstr_t  strFilePartHead("--");
	strFilePartHead += (LPCTSTR)m_strBoundary;
	strFilePartHead += "\r\nContent-Disposition: form-data; name=\"attfile\"; filename=\"";
	strFilePartHead += lpszFileName;
	strFilePartHead += "\"\r\nContent-Type: application/octet-stream\r\n\r\n";



	// Part Tail
	_bstr_t  strFilePartTail("\r\n");
	strFilePartTail += "--";
	strFilePartTail += (LPCTSTR)m_strBoundary;
	strFilePartTail += "--\r\n";



	BufferIn.dwStructSize = sizeof(INTERNET_BUFFERS);
	BufferIn.dwHeadersLength = lstrlen((LPCTSTR)strHeader);
	BufferIn.dwHeadersTotal  = lstrlen((LPCTSTR)strHeader);
	BufferIn.lpcszHeader     = (LPCTSTR)strHeader;
	BufferIn.lpvBuffer       = NULL;
	BufferIn.Next            = NULL;
	BufferIn.dwBufferLength  = 0;
	BufferIn.dwBufferTotal   = GetFileSize2(lpszFilePath) + strlen((LPCSTR)strFilePartHead) + strlen((LPCSTR)strFilePartTail);
	BufferIn.dwOffsetHigh    = 0;
	BufferIn.dwOffsetLow     = 0;



	if(!::HttpSendRequestEx(hRequest, &BufferIn, NULL, 0, NULL))
	{
		DWORD dwError = GetLastError();

		::InternetCloseHandle(hRequest);
		::InternetCloseHandle(hConnection);
		::InternetCloseHandle(hInternet);
		return FALSE;
	}



	// Send Header(반드시 LPCSTR 타입으로 LPCTSTR 타입이면 UNICODE 시 오류)
	DWORD dwWritten = 0;
	InternetWriteFile(hRequest, (LPCVOID)(LPCSTR)strFilePartHead, strlen((LPCSTR)strFilePartHead), &dwWritten);



	// Send File content
	WriteFile2(hRequest, lpszFilePath);



	// Send Tailer(반드시 LPCSTR 타입으로 LPCTSTR 타입이면 UNICODE 시 오류)
	InternetWriteFile(hRequest, (LPCVOID)(LPCSTR)strFilePartTail, strlen((LPCSTR)strFilePartTail), &dwWritten);





	// 이 문장을 빼먹으면 아래 InternetQueryDataAvailable 실행 시 12019 오류 발생
	// 몇 시간 동안 삽질했음.
	::HttpEndRequest(hRequest, NULL, 0, NULL);


	HANDLE hFile;
	hFile = CreateFile( lpResponseName, GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead2, dwWritten2; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hRequest, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( hRequest, buf, size, &dwRead2 );
		WriteFile( hFile, buf, dwRead2, &dwWritten2, NULL );
		delete buf;

	} while (dwRead2!=0);
	CloseHandle( hFile );

	HttpEndRequest(hRequest, NULL, 0, 0);

	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnection);
	InternetCloseHandle(hInternet);

	return bResult;
}


BOOL CHttpApi::WriteFile2(HINTERNET hInternet, LPCTSTR lpszFilePath)
{
	BYTE chBuff[4096];
	DWORD dwRead = 0;
	DWORD dwWrite = 0;
	DWORD dwErrorCode = 0;
	BOOL  bResult = TRUE;

	HANDLE hFile = CreateFile(lpszFilePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if(hFile == INVALID_HANDLE_VALUE)
	{
		dwErrorCode = GetLastError();
		return FALSE;
	}

	while(ReadFile(hFile, (LPVOID)chBuff, 4096, &dwRead, NULL))
	{
		if(dwRead == 0)
			break;

		if(InternetWriteFile(hInternet, (LPCVOID)chBuff, dwRead, &dwWrite) == FALSE)
		{
			bResult = FALSE;
			break;
		}
	}

	CloseHandle(hFile);

	return bResult;
}

DWORD CHttpApi::GetFileSize2(LPCTSTR lpszFilePath)
{
	DWORD dwLength = 0;
	HANDLE hFile = CreateFile(lpszFilePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if(hFile != INVALID_HANDLE_VALUE)
	{
		BY_HANDLE_FILE_INFORMATION  FileInfo;
		GetFileInformationByHandle(hFile, &FileInfo);
		dwLength = FileInfo.nFileSizeLow;
	}

	CloseHandle(hFile);

	return dwLength;
}



