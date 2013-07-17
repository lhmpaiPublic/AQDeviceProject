// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이
// 들어 있는 포함 파일입니다.
//

#pragma once

#include "targetver.h"
//Win7 Web 페이지 Gesture Message 누락 정의 값
#define WM_GESTURE  0x119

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

#include <atlapp.h>
extern CAppModule _Module;
extern HMODULE _hModule;
//윈도우 기반의 기본 클래스
#include <atlwin.h>
// MSG_WM_ 메시지를 사용하기 위한 클래스
#include <atlcrack.h>

#include <ATLComTime.h>
#ifdef _LOGFILE
#define __DEBUGWRITE_ 1
#else
#define __DEBUGWRITE_ 0
#endif

//이미지 관련 클래스
#include <atlimage.h> //CImage Class 사용
#include "ImageLoadApi/ImageLoadApi.h"

extern TCHAR ExternModuleName[MAX_PATH];
namespace TMFlagH
{
	enum Enum{
		TMFH_0 = 0x0000,
		TMFH_1 = 0x0001,
		TMFH_2 = 0x0002,
		TMFH_3 = 0x0003,
		TMFH_4 = 0x0004,
		TMFH_5 = 0x0005,
		TMFH_6 = 0x0006,
		TMFH_7 = 0x0007,
		TMFH_8 = 0x0008,
		TMFH_9 = 0x0009,
		TMFH_A = 0x000A,
		TMFH_B = 0x000B,
		TMFH_C = 0x000C
	};
}
//
#define WM_IPCATOM WM_APP + 11
//
#define WM_DLLAPPUSER WM_APP + 1

//Tagging 이벤트 메시지
#define WM_TAGGINGMESSAGE WM_USER + 22

//html Tag write 이벤트 메시지
#define WM_HTMLTAGWRITEMESSAGE WM_USER + 41
//html Tag 초기화 이벤트 메시지
#define WM_HTMLTAGRESETMESSAGE WM_USER + 42
//
#define MAX_COMMANDDATA 1024

#include "BaseClass/BaseClass.h"
//
#include "HelpClass/TypeChangeHelp.h"
//
#include "GlobalApi/GAFileStream.h"
//dlg interface
#include "DlgInterface/IDlgInterface.h"
//
#include "AQDevice/AQDevice.h"

// TODO: 프로그램에 필요한 추가 헤더는 여기에서 참조합니다.
