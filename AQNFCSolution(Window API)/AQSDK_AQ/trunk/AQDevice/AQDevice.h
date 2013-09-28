
#ifndef __AQDEVICE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQDEVICE_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//
#define MAX_COMMANDDATA 4096
//FIRMWARE Update MAX_LEN(전체 길이)
#define MAX_FIRMWAREUPDATA 260
//펌웨어 업데이트 데이터 길이
#define MAX_FIRMWAREDATA 256
//펌웨어 버전 버퍼 크기
#define MAX_FIRMWAREVERSION 10
//스래드 루프 타임
#define THREAD_LOOPTIME 50
//이벤트 스래드 루프 타임
#define EVENTTHREAD_LOOPTIME 50
//Shared Event Loop
#define SHAREDEVENTTHREAD_LOOPTIME 50

//디버그 스래드
#ifdef _LOGFILE
#define DEBUGWRITETHREAD_LOOPTIME 100
#endif//
//
#define POLLINGSTARTLEN 3

//
#include "../HelpClass/TypeChangeHelp.h"
#include "../GlobalApi/GAFileStream.h"
#include "../HelpClass/ProcApiHelp.h"
#include "../HelpClass/RegistHelp.h"
#include "AQCmdformat.h"
#include "../AQNFCParser/AQNFCParser.h"
#include "DeviceCmd.h"
#define AQDC CDeviceCmd::getInstance()
#define AQDCParser CDeviceCmd::getParser()
#endif //__AQDEVICE_74F736E25AB94b5dA789E4730F58F2A1_H__