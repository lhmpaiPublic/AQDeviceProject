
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
	namespace TrafficCard
	{
		//NFC Mode 타입
		enum Enum{
			nonecard = 0xF0000000,
			tmoney_data = 0xF0000011,
			tmoney_balance = 0xF0000012,
			tmoney_dataparser = 0xF0000021,
			tmoney_balanceparser = 0xF0000022,
			tmoney_combiMifare = 0xF00000F1,
			tmoney_nottmoneycard = 0xF00000F2,
			end = 0xF0000001
		};
	}
class CAQWinModule
{
private:
	HMODULE  m_module;
	BOOL   bLoadModule;
	HWND	hWndp;
	//AQ Module 객체 생성
	typedef BOOL (WINAPI *type_initAQModule)(LPVOID, LPCTSTR);
	type_initAQModule mp_initAQModule;
	//AQ NFc 객체 소멸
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
	//NFC Mode serial
	typedef BOOL (WINAPI *type_GetAQSerial)(char* , int& );
	type_GetAQSerial mp_GetAQSerial;
	//NFC Mode firmware
	typedef BOOL (WINAPI *type_FirmwareUpdate)(char* , int );
	type_FirmwareUpdate mp_FirmwareUpdate;
	//Firmware version
	typedef BOOL (WINAPI *type_GetFirmwareVersion)(char* , int& );
	type_GetFirmwareVersion mp_GetFirmwareVersion;
	//NFC Mode 
	typedef BOOL (WINAPI *type_TrafficCardService)(TrafficCard::Enum);
	type_TrafficCardService mp_TrafficCardService;

	FARPROC GetProcAddressFunc(LPCTSTR lpProcName);
public:
	//생성자
	CAQWinModule(void);
	//소멸자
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
	//펌웨어 버전 정보 외부 노출
	//Firmware version
	BOOL  GetFirmwareVersion(char* version, int& versionlen);
	//traffic card
	BOOL TrafficCardService(TrafficCard::Enum traffickind);
private:
	//AQ 객체 생성
	BOOL initAQModule(LPVOID lphWnd, LPCTSTR infofile);
	//인스턴스 객체 소멸
	void  AQModuleDestroy(void);
};
#ifdef __cplusplus
	}
#endif //__cplusplus
#endif// __AQWINMODULE_74F736E25AB94b5dA789E4730F58F2A1_H__
