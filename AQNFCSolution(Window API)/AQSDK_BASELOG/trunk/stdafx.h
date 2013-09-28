// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이
// 들어 있는 포함 파일입니다.
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
// Windows 헤더 파일:
#include <windows.h>


#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 일부 CString 생성자는 명시적으로 선언됩니다.
//STL 관련 클래스
#include <vector>
#include <deque>
#include <queue>
#include <algorithm>
using namespace std;

#include <atlbase.h>
#include <atlstr.h>
#include <atlcoll.h>
#include <ATLComTime.h>

#include "BaseClass/BaseClass.h"
#include "Serial/Tserial_event.h"
//#include "Serial/Serial.h"
#include "AQDevice/AQDevice.h"
#include "ZipUtil/unzip.h"
#include "ZipUtil/zip.h"

//디버그 파일 생성 폴더
#define AQSDKDEBUGFOLDER _T("AQDeviceLogFile")
//DLL Module Handle
extern HMODULE hDLLModule;

// TODO: 프로그램에 필요한 추가 헤더는 여기에서 참조합니다.

//Log String 출력 
//#define _STRINGLOG
//펌웨어 Log 출력
//#define _FIRMWARELOG

//기간 라이센트 체크 (SDK 사용 기간 체크)
#define _DATALICENSECHECK

//const CString CDeviceCmd::mau = "00A404000BD4100000004151436F0001";
//const CString CDeviceCmd::mode_w_cmd = "00F10100020202";
//AQ NFC Tag 체크
//#define _AQNFCTAGCHECK
