
#ifndef __AQWINMODULE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQWINMODULE_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifdef __cplusplus
extern "C"
{
#endif //__cplusplus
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
		//NFC Mode 鸥涝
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
class CAQWinModule
{
private:
	HMODULE  m_module;
	BOOL   bLoadModule;
	HWND	hWndp;
	//AQ Module 按眉 积己
	typedef BOOL (WINAPI *type_initAQModule)(LPVOID, LPCTSTR);
	type_initAQModule mp_initAQModule;
	//AQ NFc 按眉 家戈
	typedef void (WINAPI *type_AQModuleDestroy)();
	type_AQModuleDestroy mp_AQModuleDestroy;
	//Window Pos
	typedef void (WINAPI *type_DllWindowPos)(int , int , int , int , int );
	type_DllWindowPos mp_DllWindowPos;
	//Tag Write
	typedef BOOL (WINAPI *type_NFCTagWrite)(byte , LPCTSTR, int );
	type_NFCTagWrite mp_NFCTagWrite;
	//Tag Read
	typedef BOOL (WINAPI *type_NFCTagRead)(byte );
	type_NFCTagRead mp_NFCTagRead;
	//Web Pag Call
	typedef void (WINAPI *type_CallWebPage)(LPCTSTR );
	type_CallWebPage mp_CallWebPage;
	//NFC Mode Stop
	typedef BOOL (WINAPI *type_PollingStop)(int );
	type_PollingStop mp_PollingStop;
	//NFC Mode Stop
	typedef BOOL (WINAPI *type_GetAQSerial)(char* , int& );
	type_GetAQSerial mp_GetAQSerial;
	//NFC Mode Stop
	typedef BOOL (WINAPI *type_FirmwareUpdate)(char* , int );
	type_FirmwareUpdate mp_FirmwareUpdate;

	FARPROC GetProcAddressFunc(LPCTSTR lpProcName);
public:
	//积己磊
	CAQWinModule(void);
	//家戈磊
	~CAQWinModule(void);
	//
	BOOL initAQModuleCmd(HWND _hWnd, LPCTSTR dlllib, LPCTSTR infofile);
	//
	void Release(void);
	// Pos
	void DllWindowPos(int _left=0, int _top=0, int cx=0, int cy=0, int flage=SW_HIDE);
	// mode => 0 : CardMode, 1 : P2PClient(Write)Mode
	BOOL NFCTagWrite(byte mode, LPCTSTR TagData, int redirect) ;
	// mode => 2 : P2PServerMode, 3 : Reader Atype, 4 : Reader Btype
	BOOL NFCTagRead(byte mode);
	//Web Page Call
	void CallWebPage(LPCTSTR urlpage);
	//NFC Mode Stop
	BOOL PollingStop(int tm);
	//AQ Serial Num
	BOOL GetAQSerial(char* _serial, int& _seiallen);
	//Firmware Update
	BOOL FirmwareUpdate(char* _fileName, int _fileNamelen);
private:
	//AQ 按眉 积己
	BOOL initAQModule(LPVOID lphWnd, LPCTSTR infofile);
	//牢胶畔胶 按眉 家戈
	void  AQModuleDestroy(void);
};
#ifdef __cplusplus
	}
#endif //__cplusplus
#endif// __AQWINMODULE_74F736E25AB94b5dA789E4730F58F2A1_H__
