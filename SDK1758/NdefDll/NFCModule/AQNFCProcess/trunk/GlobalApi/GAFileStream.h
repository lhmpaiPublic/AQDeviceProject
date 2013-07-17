
#ifndef __GAFILESTREAM_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __GAFILESTREAM_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _GAFILESTREAM  GAFileStream
typedef vector<CString> vecFileStreamString;
class GAFileStream
{
public:
	//생성자
	GAFileStream(void);
	//소멸자
	~GAFileStream(void);
	//파일을 라인단위로 읽어 들인다
	static BOOL CreateLineReadFile(CString filename, vecFileStreamString& vecfile);
	//파일을 라인 단위로 저장한다
	static BOOL CreateLineWriteFile(CString filename, vecFileStreamString& vecfile);
	//유니코드 타입으로 파일 저장한다
	static BOOL CreateFEFFWriteFile(CString filename, LPTSTR file);
	//파일을 바이트 버퍼로 읽어 들인다, 사용후 메모리 해제 필수, 파일 사이즈 넘겨준다
	static BOOL CreateByteReadFile(CString filename, LPBYTE& bytefile, int& dwFileSize);
	//특정 디렉토리 파일 목록
	static BOOL DirectoryFileFind(CString filename, vecFileStreamString& filelist);
	//파일 
	static BOOL CreateWriteFile(CString filename, BYTE* bytefile, DWORD dwFileSize, DWORD dwMoveMethod=FILE_END);

	//파일 이동
	static BOOL FileMove(LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName);
	//파일 삭제
	static BOOL FileDelete(LPCTSTR lpFileName);
	//파일 존재 여부확인
	static BOOL FileExist(LPCTSTR lpPathName);
	//폴더 존재 여부 확인
	static BOOL FolderExist(LPCTSTR lpPathName);
	//폴더 생성
	static BOOL FolderMake(LPCTSTR lpPathName);
};
#endif// __GAFILESTREAM_B7A15A9D01DC403996FC45F7F92F52D3_H__
