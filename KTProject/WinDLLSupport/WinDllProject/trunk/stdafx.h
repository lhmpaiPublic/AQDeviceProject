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

//atl 베이스 클래스
#include <atlbase.h>
//CString 클래스 사용
#include <atlstr.h>
//#define _WTL_NO_WTYPES
#include <atltypes.h>

#include <atlapp.h>
extern CAppModule _Module;
//윈도우 기반의 기본 클래스
#include <atlwin.h>
// MSG_WM_ 메시지를 사용하기 위한 클래스
#include <atlcrack.h>

//다이얼로그 기반 기본 클래스
#include <atlframe.h>
#include <atlctrls.h>
#include <atldlgs.h>
#include <atlcoll.h>
//COleDateTime 클래스
#include <ATLComTime.h>
//이미지 관련 클래스
#include <atlimage.h> //CImage Class 사용

//STL 관련 클래스
#include <vector>
#include <deque>
#include <queue>
#include <algorithm>
//_bstr_t
#include <comutil.h>

extern CAppModule _Module;
extern HMODULE _hModule;

using namespace std;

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
namespace AgentMessage
{
	enum Enum{
		Revice_0 = 0x40000001,
		Revice_1 = 0x40000002,
		Revice_2 = 0x40000003
	};
}
namespace NfcModeType
{
	enum Enum{
		NfcModeType_Card = 0x00,
		NfcModeType_P2PWrite = 0x01,
		NfcModeType_P2PServer = 0x02,
		NfcModeType_ReaderA = 0x03,
		NfcModeType_ReaderB = 0x04,
		NfcModeType_None = 0xFF
	};
}
namespace NfcJusticeEventMsg
{
	//NFC Mode 타입
	enum Enum{
		nfc_open = 0x1001,
		nfc_close = 0x1002,
		nfc_stop = 0x1003,
		nfc_openfail = 0x1004,
		card_mode = 0x2001,
		card_transfer = 0x2002,
		p2p_modeclient = 0x3001,
		firm_start = 0xF001,
		firm_run = 0xF002,
		firm_stop = 0xF003,
		firm_ready = 0xF004
	};
}
namespace TimerMsg
{
	//NFC Mode 타입
	enum Enum{
		TimeCheck = 0x00
	};
}
#define TIMECHECKLOOP 100
//buffer size 크기
#define BUFFSIZE_1024 1024
#define BUFFSIZE_2048 2048
#define BUFFSIZE_4096 4096
//
#define WM_IPCATOM WM_APP + 0xB
//
#define WM_DLLAPPUSER WM_APP + 0x1
//
#define WM_AQDEVICEEVENTMSG WM_APP + 0x14

//Tagging 이벤트 메시지
#define WM_TAGGINGMESSAGE WM_USER + 22

//html Tag write 이벤트 메시지
#define WM_HTMLTAGWRITEMESSAGE WM_USER + 41
//html Tag 초기화 이벤트 메시지
#define WM_HTMLTAGRESETMESSAGE WM_USER + 42
//html Traffic Card 이벤트 메시지
#define WM_HTMLTRAFFICCARDMESSAGE WM_USER + 43
//
#define MAX_COMMANDDATA 2048

#include "BaseClass/BaseClass.h"

//사운드 플레이 객체
#include <mmsystem.h> 
//http download 기능 구현
//ftp 서버
#include <WinInet.h>
//Ms xml 파서
#include <MsXml2.h>
#undef BOOLAPI
#undef SECURITY_FLAG_IGNORE_CERT_DATE_INVALID
#undef SECURITY_FLAG_IGNORE_CERT_CN_INVALID

#define URL_COMPONENTS URL_COMPONENTS_ANOTHER
#define URL_COMPONENTSA URL_COMPONENTSA_ANOTHER
#define URL_COMPONENTSW URL_COMPONENTSW_ANOTHER

#define LPURL_COMPONENTS LPURL_COMPONENTS_ANOTHER
#define LPURL_COMPONENTSA LPURL_COMPONENTS_ANOTHER
#define LPURL_COMPONENTSW LPURL_COMPONENTS_ANOTHER

#define INTERNET_SCHEME INTERNET_SCHEME_ANOTHER
#define LPINTERNET_SCHEME LPINTERNET_SCHEME_ANOTHER

#define HTTP_VERSION_INFO HTTP_VERSION_INFO_ANOTHER
#define LPHTTP_VERSION_INFO LPHTTP_VERSION_INFO_ANOTHER
#include "SoundPlay/SoundPlay.h"

#include <winhttp.h>

#undef URL_COMPONENTS
#undef URL_COMPONENTSA
#undef URL_COMPONENTSW

#undef LPURL_COMPONENTS
#undef LPURL_COMPONENTSA
#undef LPURL_COMPONENTSW

#undef INTERNET_SCHEME
#undef LPINTERNET_SCHEME

#undef HTTP_VERSION_INFO
#undef LPHTTP_VERSION_INFO

// TODO: 프로그램에 필요한 추가 헤더는 여기에서 참조합니다.
//
#include "HelpClass/TypeChangeHelp.h"
#include "HelpClass/ProcApiHelp.h"
#include "HelpClass/RegistHelp.h"
//
#include "GlobalApi/GAFileStream.h"
//dlg interface
#include "DlgInterface/IDlgInterface.h"
//
#include "AQDevice/AQDevice.h"
//
#include "ZipUtil/unzip.h"
#include "ZipUtil/zip.h"

//WinDlg Log 출력
#define WINDLGLOG

#ifdef WINDLGLOG
#define  DEBUGDEFAULTFOLDER _T("WinDlgLogMessage")
#endif

//T Money 조회 기능
#define TMONEY
#ifdef TMONEY
//T머니
#include "AppletRead/TmoneyApplet.h"
#endif //TMONEY