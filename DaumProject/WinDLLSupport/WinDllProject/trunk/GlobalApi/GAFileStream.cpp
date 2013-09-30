
#include "stdAfx.h"
#include <io.h>
#define MAX_FILEREADBUF 1024
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
GAFileStream::GAFileStream(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
GAFileStream::~GAFileStream(void)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateLineReadFile(CString filename, vecFileStreamString& vecfile)
{
	TCHAR buf[MAX_FILEREADBUF];
	size_t len;
	FILE* fp;
	_tfopen_s(&fp, filename, _T("rt"));
	if(fp)
	{
		 while (TRUE)
		 {
			 memset(buf, 0, sizeof(buf));
			 _fgetts(buf, MAX_FILEREADBUF, fp);
			 len = _tcslen(buf);
			 if(len==0) break;
			 if(buf[len-2]=='\r')
			 {
				 buf[len-2]='\0';
			 }
			 else if(buf[len-1]=='\n')
			 {
				buf[len-1]='\0';
			 }
			 else
			 {
				 buf[len]='\0';
			 }
			 vecfile.push_back(buf);
		 }
		 fclose(fp);
		 return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateLineWriteFile(CString filename, vecFileStreamString& vecfile)
{
	FILE* fp;
	_tfopen_s(&fp, filename, _T("wt"));
	if(fp)
	{
		for (int i=0; i<(int)vecfile.size();i++)
		{
			if(vecfile[i].GetLength())
			{
				_fputts(vecfile[i].GetBuffer(vecfile[i].GetLength()),fp);
				_fputts(_T("\r\n"),fp);
			}
		}
		fclose(fp);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#define GA_CRLP_CODE _T("\r\n")
BOOL GAFileStream::CreateFEFFWriteFile(CString filename, LPTSTR file)
{
	HANDLE hFile;
	hFile = CreateFile(filename.GetBuffer(filename.GetLength()),GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		               FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwWritten;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		if(dwfilesz==0)
		{
			WORD wd = 0xFEFF;
			WriteFile(hFile, &wd, sizeof(WORD),&dwWritten,NULL);
		}
		else
		{
			DWORD dwfilepointer = SetFilePointer(hFile, 0, NULL, FILE_END);
			WriteFile(hFile, GA_CRLP_CODE, _tcslen(GA_CRLP_CODE)*sizeof(TCHAR),&dwWritten,NULL);
		}
		WriteFile(hFile, file, _tcslen(file)*sizeof(TCHAR),&dwWritten,NULL);
		CloseHandle(hFile);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateByteReadFile(CString filename, LPBYTE& bytefile, int& dwFileSize)
{
	HANDLE hFile;
	hFile = CreateFile(filename.GetBuffer(filename.GetLength()),GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwRead;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		bytefile = new BYTE[dwfilesz+1];
		memset(bytefile, 0, dwfilesz+1);
		ReadFile(hFile, bytefile, dwfilesz ,&dwRead,NULL);
		CloseHandle(hFile);
		if(dwfilesz==dwRead)
		{
			dwFileSize=dwRead;	return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::DirectoryFileFind(CString filename, vecFileStreamString& filelist)
{
	_finddata_t fd;
	intptr_t handle;
	int result=1;
	handle=_findfirst(filename+_T("\\*.*"),&fd);
	if (handle == -1) return FALSE;
	while (result != -1) 
	{
		if(_tcscmp(_T("."), fd.name)!=0 && _tcscmp(_T(".."), fd.name)!=0)
		{
			filelist.push_back(filename+_T("\\")+fd.name);
		}
		result=_findnext(handle,&fd);
	}
	_findclose(handle);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateWriteFile(CString filename, BYTE* bytefile, DWORD dwFileSize, DWORD dwMoveMethod)
{
	TCHAR fullpath[MAX_PATH];
	memset(&fullpath[0], 0, MAX_PATH);
	_stprintf_s(fullpath,MAX_PATH ,_T("%s"), filename);
	HANDLE hFile;
	hFile = CreateFile(fullpath,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwWritten;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		if(dwfilesz)
		{
			DWORD dwfilepointer = SetFilePointer(hFile, 0, NULL, dwMoveMethod);
		}
		WriteFile(hFile, bytefile, dwFileSize,&dwWritten,NULL);
		CloseHandle(hFile);
		if(dwFileSize==dwWritten)
		{
			return TRUE;
		}
	}
	return FALSE;
}
BOOL GAFileStream::CreateWriteFile(CString filename, vecFileStreamString& vecfile)
{
	TCHAR fullpath[MAX_PATH];
	memset(&fullpath[0], 0, MAX_PATH);
	_stprintf_s(fullpath,MAX_PATH ,_T("%s"), filename);
	HANDLE hFile;
	hFile = CreateFile(fullpath,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		if(dwfilesz)
		{
			DWORD dwfilepointer = SetFilePointer(hFile, 0, NULL, FILE_END);
		}
		for (int i=0; i < (int)vecfile.size(); i++)
		{
			DWORD dwWritten;
			CString WriteData = vecfile[i]+GA_CRLP_CODE;
			WriteFile(hFile, WriteData, WriteData.GetLength(),&dwWritten,NULL);
		}
		CloseHandle(hFile);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL GAFileStream::FileMove(LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName)
{
	if(FileExist(lpExistingFileName) && FileExist(lpNewFileName))
	{
		DeleteFile(lpNewFileName);
	}
	return MoveFile(lpExistingFileName, lpNewFileName);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL GAFileStream::FileCopy(LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName)
{
	if(FileExist(lpExistingFileName) && FileExist(lpNewFileName))
	{
		DeleteFile(lpNewFileName);
	}
	return CopyFile(lpExistingFileName, lpNewFileName, FALSE);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL GAFileStream::FileDelete(LPCTSTR lpFileName)
{
	if(FileExist(lpFileName))
	{
		return DeleteFile(lpFileName);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//파일이 존재하는지 여부를 검사
//|
//---------------------------------------------------------------

BOOL GAFileStream::FileExist(LPCTSTR lpPathName)
{
	if(lpPathName == NULL)
		return FALSE;
	DWORD attr = ::GetFileAttributes(lpPathName);
	if(attr != 0xFFFFFFFFL)
	{
		return ((attr & FILE_ATTRIBUTE_DIRECTORY)==0);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//폴더가 존재하는지 여부를 검사
//|
//---------------------------------------------------------------

BOOL GAFileStream::FolderExist(LPCTSTR lpPathName)
{
	if(lpPathName == NULL)
		return FALSE;
	DWORD attr = ::GetFileAttributes(lpPathName);
	if(attr != 0xFFFFFFFFL)
	{
		return ((attr & FILE_ATTRIBUTE_DIRECTORY)!=0);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//폴더생성
//|
//---------------------------------------------------------------
BOOL GAFileStream::FolderMake(LPCTSTR lpPathName)
{
	if(FolderExist(lpPathName)==FALSE)
	{
		return CreateDirectory(lpPathName,NULL);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//파일 정보 읽기
//|
//---------------------------------------------------------------
#pragma comment(lib, "Version.lib")        // GetFileVersion... 등을 사용하기 위한 필수 링크
struct LANGCODEPAGE
{
	WORD wLanguage;
	WORD wCodePage;
};

BOOL GAFileStream::GetProductVersion(const TCHAR* pszFilePath, CString& version)
{
	BOOL b = FALSE;
	if( pszFilePath == NULL )
		return b;
	LANGCODEPAGE* lpLang = NULL; // 파일의 언어 정보
	UINT uiTranslate = 0;
	UINT dwResultLenth = 0;  
	TCHAR* pszResult = NULL;
	TCHAR* pszVer  = NULL;
	TCHAR  szSub[MAX_PATH];
	// 1. 파일의 크기를 얻어와 그만큼의 Buffer 준비
	INT iVerSize = GetFileVersionInfoSize(pszFilePath, NULL );
	pszVer = (TCHAR*)malloc(sizeof(TCHAR) * iVerSize);
	memset(pszVer, 0, sizeof(TCHAR) * iVerSize);
	// 2. 파일정보 버퍼 읽어오기
	GetFileVersionInfo(pszFilePath, 0, iVerSize, OUT pszVer);
	// 3. Query를 통해 언어관련 정보 얻기
	VerQueryValue(pszVer, _T("\\VarFileInfo\\Translation"), OUT (LPVOID *)&lpLang, OUT &uiTranslate);
	// 4. Query를 ProductVersion을 얻기
	wsprintf(szSub, _T("\\StringFileInfo\\%04x%04x\\ProductVersion"), lpLang[0].wLanguage, lpLang[0].wCodePage);
	//wsprintf(szSub, _T("\\StringFileInfo\\%04x%04x\\FileVersion"), lpLang[0].wLanguage, lpLang[0].wCodePage);
	//wsprintf(szSub, L"\\StringFileInfo\\%04x%04x\\Comments", lpLang[0].wLanguage, lpLang[0].wCodePage);
	//wsprintf(szSub, L"\\StringFileInfo\\%04x%04x\\CompanyName", lpLang[0].wLanguage, lpLang[0].wCodePage);
	VerQueryValue(pszVer, szSub, OUT (LPVOID*)&pszResult, OUT &dwResultLenth);
	version = pszResult; // CString으로 복사 반환
	free(pszVer);
	return b;
}
//--------------------------------------------------------------
//|
//|에러 파일 출력 전역함수
//|
//---------------------------------------------------------------
void GAFileStream::DebugWriteFile(CString ErrorString)
{
	GAFileStream::FolderMake(_T("SharedFile"));
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("SharedFile/SharedLog-%02d-%02d-%02d.log"),dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour());
	GAFileStream::CreateWriteFile(strtime.GetBuffer(0),(BYTE*)ErrorString.GetBuffer(0), ErrorString.GetLength(), FILE_END);
}