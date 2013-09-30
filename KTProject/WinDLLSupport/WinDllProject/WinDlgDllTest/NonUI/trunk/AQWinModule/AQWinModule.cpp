
#include "stdAfx.h"
#include "AQWinModule.h"

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAQWinModule::CAQWinModule(void):
m_module(NULL),
bLoadModule(FALSE)
,mp_initAQModule(NULL)
,mp_AQModuleDestroy(NULL)
,mp_DllWindowPos(NULL)
,mp_NFCTagWrite(NULL)
,mp_NFCTagRead(NULL)
,mp_CallWebPage(NULL)
,mp_PollingStop(NULL)
,mp_GetAQSerial(NULL)
,mp_FirmwareUpdate(NULL)
,mp_GetFirmwareVersion(NULL)
,mp_TrafficCardService(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAQWinModule::~CAQWinModule(void)
{
	Release();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQWinModule::Release(void)
{
	if( bLoadModule && m_module!=NULL)
	{
		AQModuleDestroy();
		::FreeLibrary(m_module);
	}
	m_module=NULL;
	bLoadModule=FALSE;
	mp_initAQModule=NULL;
	mp_AQModuleDestroy=NULL;
	mp_DllWindowPos=NULL;
	mp_NFCTagWrite=NULL;
	mp_NFCTagRead=NULL;
	mp_CallWebPage=NULL;
	mp_PollingStop=NULL;
	mp_GetAQSerial=NULL;
	mp_FirmwareUpdate=NULL;
	mp_GetFirmwareVersion=NULL;
	mp_TrafficCardService=NULL;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
FARPROC CAQWinModule::GetProcAddressFunc(LPCTSTR lpProcName)
{
	if(m_module==NULL) return NULL;
	TCHAR ProcName[MAX_PATH];
	ZeroMemory(ProcName, MAX_PATH*sizeof(TCHAR));
	memcpy(ProcName, lpProcName, lstrlen(lpProcName)*sizeof(TCHAR));
	return ::GetProcAddress(m_module,ProcName);
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
BOOL CAQWinModule::initAQModuleCmd(HWND _hWnd, LPCTSTR dlllib, LPCTSTR infofile)
{
	BOOL b = FALSE;
	//
	hWndp=_hWnd;
	//AQ NFC DLL 객체 변수 초기화
	Release();
	//DLL 동적 로딩 부분
	if(dlllib && *dlllib)
	{
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
			if(bLoadModule)
			{
				b = initAQModule(_hWnd, infofile);
			}
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|AQ NFc 객체 생성
//|
//---------------------------------------------------------------
BOOL CAQWinModule::initAQModule(LPVOID lphWnd, LPCTSTR infofile)
{
	FARPROC pfn = NULL;
	if(mp_initAQModule==NULL && bLoadModule)
	{
		if( m_module )
		{	
			mp_initAQModule = (type_initAQModule) GetProcAddressFunc(_T("initAQModule"));
		}
	}
	if(mp_initAQModule)
		return mp_initAQModule(lphWnd, infofile);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|AQ NFc 객체 소멸
//|
//---------------------------------------------------------------
void CAQWinModule::AQModuleDestroy()
{
	if(mp_AQModuleDestroy==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_AQModuleDestroy = (type_AQModuleDestroy) GetProcAddressFunc("AQModuleDestroy");
		}
	}
	if(mp_AQModuleDestroy)
		mp_AQModuleDestroy();
}
//--------------------------------------------------------------
//|
//|Pos
//|
//---------------------------------------------------------------
void CAQWinModule::DllWindowPos(int _left, int _top, int cx, int cy, int flage)
{
	if(mp_DllWindowPos==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_DllWindowPos = (type_DllWindowPos) GetProcAddressFunc("DllWindowPos");
		}
	}
	if(mp_DllWindowPos)
		mp_DllWindowPos(_left, _top, cx, cy, flage);
}
//--------------------------------------------------------------
//|
//|Tag Write
//|
//---------------------------------------------------------------
BOOL CAQWinModule::NFCTagWrite(byte mode, LPCTSTR TagData, int redirect) 
{
	if(mp_NFCTagWrite==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NFCTagWrite = (type_NFCTagWrite) GetProcAddressFunc("NFCTagWrite");
		}
	}
	if(mp_NFCTagWrite)
		return mp_NFCTagWrite(mode, TagData, redirect);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|Tag Write
//|
//---------------------------------------------------------------
BOOL CAQWinModule::NFCTagRead(byte mode) 
{
	if(mp_NFCTagRead==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NFCTagRead = (type_NFCTagRead) GetProcAddressFunc("NFCTagRead");
		}
	}
	if(mp_NFCTagRead)
		return mp_NFCTagRead(mode);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|Web Page Call
//|
//---------------------------------------------------------------
void CAQWinModule::CallWebPage(LPCTSTR urlpage)
{
	if(mp_CallWebPage==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_CallWebPage = (type_CallWebPage) GetProcAddressFunc("CallWebPage");
		}
	}
	if(mp_CallWebPage)
		mp_CallWebPage(urlpage);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQWinModule::PollingStop(int tm)
{
	if(mp_PollingStop==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_PollingStop = (type_PollingStop) GetProcAddressFunc("PollingStop");
		}
	}
	if(mp_PollingStop)
		return mp_PollingStop(tm);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQWinModule::GetAQSerial(char* _serial, int& _seiallen)
{
	if(mp_GetAQSerial==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_GetAQSerial = (type_GetAQSerial) GetProcAddressFunc("GetAQSerial");
		}
	}
	if(mp_GetAQSerial)
		return mp_GetAQSerial( _serial, _seiallen);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQWinModule::FirmwareUpdate(char* _fileName, int _fileNamelen)
{
	if(mp_FirmwareUpdate==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_FirmwareUpdate = (type_FirmwareUpdate) GetProcAddressFunc("FirmwareUpdate");
		}
	}
	if(mp_FirmwareUpdate)
		return mp_FirmwareUpdate( _fileName, _fileNamelen);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQWinModule::GetFirmwareVersion(char* version, int& versionlen)
{
	if(mp_GetFirmwareVersion==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_GetFirmwareVersion = (type_GetFirmwareVersion) GetProcAddressFunc("GetFirmwareVersion");
		}
	}
	if(mp_GetFirmwareVersion)
		return mp_GetFirmwareVersion( version, versionlen);
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|traffic card
//|
//---------------------------------------------------------------
BOOL CAQWinModule::TrafficCardService(TrafficCard::Enum traffickind)
{
	if(mp_TrafficCardService==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_TrafficCardService = (type_TrafficCardService) GetProcAddressFunc("TrafficCardService");
		}
	}
	if(mp_TrafficCardService)
		return mp_TrafficCardService(traffickind);
	return  FALSE;
}