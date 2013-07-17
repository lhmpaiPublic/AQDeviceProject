// HtttApi.h

#ifndef __HTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __HTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CHttpApi
{
	HINTERNET hInternet;
	HINTERNET hHttp;
	HINTERNET hHttpData;
	HINTERNET hURL;

	CString m_strBoundary;
public:

	CHttpApi();
	~CHttpApi();
	BOOL initinternet();
	//URL 접속과 파일 데이터 읽기
	BOOL OpenHttpConnect(CString HttpServer, CString ObjName, CString& Read);
	//URL 접속과 파일 데이터 읽기
	BOOL HttpDownload(CString URL, CString LocalName);

	BOOL UseHttpSendReqEx(HINTERNET hRequest, DWORD dwPostSize);

	BOOL HttpConnectDownload(CString ObjName, CString LocalName);

	BOOL HttpConnectUpload(CString ObjName, CString LocalName);

	BOOL HttpConnectUpload2(CString ObjName, CString LocalName);

	static void HttpPutFile(LPCTSTR wszServerURL, LPCTSTR wszRemoteFilePath, 
		LPCTSTR wszLocalFilePath, WORD nPort, 
		LPCTSTR wszLoginUserID, LPCTSTR wszLoginPassword );

	static char * CHttpApi::Post_Query (char * szURL, char * szPostData);

	BOOL WriteFile2(HINTERNET hInternet, LPCTSTR lpszFilePath);
	DWORD GetFileSize2(LPCTSTR lpszFilePath);
	BOOL UploadFile(LPCTSTR lpszFilePath, LPCTSTR lpszFileName, LPCTSTR lpResponseName);
};
#endif//__HTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__
