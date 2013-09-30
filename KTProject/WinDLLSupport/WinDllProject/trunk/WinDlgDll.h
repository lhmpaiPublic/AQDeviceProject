// WinDlgDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall initAQModule(LPVOID lphWnd, LPCTSTR _infofile);
//
extern "C" __declspec(dllimport) void  _stdcall AQModuleDestroy(void);
//
extern "C" __declspec(dllimport) void  _stdcall CallWebPage(LPCTSTR urlpage);
//
extern "C" __declspec(dllimport) BOOL  _stdcall GetDllMainhWnd(LPVOID* lphWnd);
//
extern "C" __declspec(dllimport) BOOL  _stdcall WindowCondition();
//
extern "C" __declspec(dllimport) void  _stdcall DllWindowPos(int _left, int _top, int cx, int cy, int flage);
//
extern "C" __declspec(dllimport) BOOL  _stdcall NFCTagWrite(byte mode, LPCTSTR TagData, int redirect);
//
extern "C" __declspec(dllimport) BOOL  _stdcall NFCTagRead(byte mode);
//
extern "C" __declspec(dllimport) BOOL  _stdcall PollingStop(int tm);
//
extern "C" __declspec(dllimport) BOOL  _stdcall GetAQSerial(char* _serial, int& _seiallen);
//
extern "C" __declspec(dllimport) BOOL  _stdcall FirmwareUpdate(char* _fileName, int _fileNamelen);
//
extern "C" __declspec(dllimport) BOOL  _stdcall GetFirmwareVersion(char* version, int& versionlen);
//
extern "C" __declspec(dllimport) BOOL  _stdcall TrafficCardService(TrafficCard::Enum traffickind);