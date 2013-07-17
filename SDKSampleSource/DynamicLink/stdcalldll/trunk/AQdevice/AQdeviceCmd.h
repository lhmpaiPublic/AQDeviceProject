
#ifndef __AQDEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQDEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifdef __cplusplus
extern "C"
{
#endif //__cplusplus
class CAQdeviceCmd
{
	HMODULE  m_module;
	BOOL   bLoadModule;
	HWND	hWndp;
public:

private:
	void *AQInstance;
	//AQ NFc 객체 생성
	typedef AQErrorCode (WINAPI *type_AQNFCManager)(LPVOID);
	type_AQNFCManager mp_AQNFCManager;
	//AQ NFc 객체 소멸
	typedef void (WINAPI *type_AQNFCDestroy)();
	type_AQNFCDestroy mp_AQNFCDestroy;
	//인스턴스 객체 생성
	typedef void* (WINAPI *type_getInstance)();
	type_getInstance mp_getInstance;
	//인스턴스 객체 소멸
	typedef void (WINAPI *type_ReleaseInstance)();
	type_ReleaseInstance mp_ReleaseInstance;
	//NFC 초기화 함수
	typedef AQErrorCode (WINAPI *type_initDevice)(LPVOID , READEREVENTFUNC_ROUTINE , P2PEVENTFUNC_ROUTINE , CARDEVENTFUNC_ROUTINE );
	type_initDevice mp_initDevice;
	//카드 모드 세팅
	typedef void (WINAPI *type_SetFirstNFCCardModeSetting)(AQPollingCardType);
	type_SetFirstNFCCardModeSetting mp_SetFirstNFCCardModeSetting;
	//카드 모드 세팅
	typedef void (WINAPI *type_SetFirstNFCReaderModeSetting)(AQPollingReaderType);
	type_SetFirstNFCReaderModeSetting mp_SetFirstNFCReaderModeSetting;
	//카드 모드 세팅
	typedef void (WINAPI *type_SetFirstNFCP2PModeSetting)(AQPollingP2PType);
	type_SetFirstNFCP2PModeSetting mp_SetFirstNFCP2PModeSetting;
	//카드 모드 세팅
	typedef AQErrorCode (WINAPI *type_SetNFCCardMode)(CARDEVENTFUNC_ROUTINE);
	type_SetNFCCardMode mp_SetNFCCardMode;
	//카드 모드 세팅
	typedef AQErrorCode (WINAPI *type_SetNFCReaderMode)(READEREVENTFUNC_ROUTINE, AQPollingReaderType);
	type_SetNFCReaderMode mp_SetNFCReaderMode;
	//카드 모드 세팅
	typedef AQErrorCode (WINAPI *type_SetNFCP2PMode)(P2PEVENTFUNC_ROUTINE);
	type_SetNFCP2PMode mp_SetNFCP2PMode;
	//디바이스 리셋 함수
	typedef BOOL (WINAPI *type_ModeReset_init)();
	type_ModeReset_init mp_ModeReset_init;
	//에러 값 가져오는 함수
	typedef BOOL (WINAPI *type_GetNFCCommandErrorData)(byte* , UINT&);
	type_GetNFCCommandErrorData mp_GetNFCCommandErrorData;
	//NFC 함수
	//polling start
	typedef AQErrorCode (WINAPI *type_PollingStart)(byte , byte , byte);
	type_PollingStart mp_PollingStart;
	//polling ReStart
	typedef AQErrorCode (WINAPI *type_PollingReStart)();
	type_PollingReStart mp_PollingReStart;
	//polling Stop
	typedef AQErrorCode (WINAPI *type_PollingStop)();
	type_PollingStop mp_PollingStop;
	//Session close
	typedef AQErrorCode (WINAPI *type_SESSIONClose)();
	type_SESSIONClose mp_SESSIONClose;
	//버전 체크
	typedef AQErrorCode (WINAPI *type_AQDeviceVersion)(byte*, int&);
	type_AQDeviceVersion mp_AQDeviceVersion;
	//AQ  서버 인증값 초기화(가져오기)
	typedef AQErrorCode (WINAPI *type_AQAuthSamInit)(byte*, int&);
	type_AQAuthSamInit mp_AQAuthSamInit;
	//서버 인증값으로 응답값 받기
	typedef AQErrorCode (WINAPI *type_AQAuthVerify)(byte*, int, byte*, int&);
	type_AQAuthVerify mp_AQAuthVerify;
	//APDU Command
	typedef AQErrorCode (WINAPI *type_NfcApduCommand)(byte* , int , byte* , int&);
	type_NfcApduCommand mp_NfcApduCommand;
	//Ndef Card Mode Write
	typedef AQErrorCode (WINAPI *type_NDEFDataWrite)(byte* , int);
	type_NDEFDataWrite mp_NDEFDataWrite;
	//Ndef Card Mode Read
	typedef AQErrorCode (WINAPI *type_NDEFDataRead)(byte* , int&);
	type_NDEFDataRead mp_NDEFDataRead;
	//Jewel
	typedef AQErrorCode (WINAPI *type_JEWELTOPAZCmdResp)(byte , byte* , int , byte* , int&);
	type_JEWELTOPAZCmdResp mp_JEWELTOPAZCmdResp;
	//ISO 15693
	typedef AQErrorCode (WINAPI *type_ISO15693CmdResp)(byte , byte* , int , byte* , int&);
	type_ISO15693CmdResp mp_ISO15693CmdResp;
	//ISO 7816 Open
	typedef AQErrorCode (WINAPI *type_ISO7816Open)(byte);
	type_ISO7816Open mp_ISO7816Open;
	//ISO 7816 Close
	typedef AQErrorCode (WINAPI *type_ISO7816Close)();
	type_ISO7816Close mp_ISO7816Close;
	//ISO 7816 Apdu Command
	typedef AQErrorCode (WINAPI *type_ISO7816CmdResp)(byte* , int , byte* , int&);
	type_ISO7816CmdResp mp_ISO7816CmdResp;
	//P2P IP1타입
	typedef AQErrorCode (WINAPI *type_NFCIp1Send)(byte , byte* , int);
	type_NFCIp1Send mp_NFCIp1Send;
	//P2P Receive
	typedef AQErrorCode (WINAPI *type_NPPServer)();
	type_NPPServer mp_NPPServer;
	//P2P Send 함수
	typedef AQErrorCode (WINAPI *type_NPPClient)(byte* , int);
	type_NPPClient mp_NPPClient;
	//Mifare 인증 함수
	typedef AQErrorCode (WINAPI *type_MIFAREAuth)(byte , byte , byte* , int);
	type_MIFAREAuth mp_MIFAREAuth;
	//Mifare Read 함수
	typedef AQErrorCode (WINAPI *type_MIFARERead)(byte , byte , byte* , int&);
	type_MIFARERead mp_MIFARERead;
	//Mifare Write 함수
	typedef AQErrorCode (WINAPI *type_MIFAREWrite)(byte , byte , byte* , int&);
	type_MIFAREWrite mp_MIFAREWrite;
	//Uri Parser 함수
	typedef void (WINAPI *type_NDEFUriParser)(NfcHeader, byte*, int, byte*, int&);
	type_NDEFUriParser mp_NDEFUriParser;
	//Mifare Uri Parser 함수
	typedef void (WINAPI *type_NDEFMifareUriParser)(byte*, int, byte*, int&);
	type_NDEFMifareUriParser mp_NDEFMifareUriParser;
	//Media Type "text/" Parser 함수
	typedef void (WINAPI *type_NDEFMediaTextParser)(NfcHeader, byte*, int, byte*, int, byte*, int&);
	type_NDEFMediaTextParser mp_NDEFMediaTextParser;
	//Media Type "application/" Parser 함수
	typedef void (WINAPI *type_NDEFMediaApplicationParser)(NfcHeader, byte*, int, byte*, int, byte*, int&);
	type_NDEFMediaApplicationParser mp_NDEFMediaApplicationParser;
	//Uri Type Ndef Data Write
	typedef AQErrorCode (WINAPI *type_ActiveUriDataWrite)(NfcHeader, byte*, int);
	type_ActiveUriDataWrite mp_ActiveUriDataWrite;
	//Uri Type Ndef Data Mifare Write
	typedef AQErrorCode (WINAPI *type_ActiveMifareUriDataWrite)(byte, byte, byte*, int);
	type_ActiveMifareUriDataWrite mp_ActiveMifareUriDataWrite;
	//Ndef Media data text/ Write
	typedef AQErrorCode (WINAPI *type_ActiveMediaTextDataWrite)(NfcHeader, byte*, int, byte*, int);
	type_ActiveMediaTextDataWrite mp_ActiveMediaTextDataWrite;
	//Ndef Media data application/ Write
	typedef AQErrorCode (WINAPI *type_ActiveMediaApplicationDataWrite)(NfcHeader, byte*, int, byte*, int);
	type_ActiveMediaApplicationDataWrite mp_ActiveMediaApplicationDataWrite;

	FARPROC GetProcAddressFunc(LPCTSTR lpProcName);
	void DebugEditCall(CString str);
public:
	//생성자
	CAQdeviceCmd(void);
	//소멸자
	~CAQdeviceCmd(void);
	//
	BOOL initAQdeviceCmd(HWND _hWnd, LPCTSTR dlllib);
	//AQ NFc 객체 생성
	AQErrorCode AQNFCManager(LPVOID lpThreadParameter);
	//인스턴스 객체 소멸
	void  AQNFCDestroy(void);
	//AQ Device Instance 객체 가져오기
	void* getInstance();
	//인스턴스 객체 소멸
	void ReleaseInstance();
	//NFC 초기화 함수
	AQErrorCode initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc);
	//카드 모드 세팅
	void SetFirstNFCCardModeSetting(AQPollingCardType cardmode);
	//Reader 모드 세팅
	void SetFirstNFCReaderModeSetting(AQPollingReaderType readermode);
	//Card 모드 세팅
	void SetFirstNFCP2PModeSetting(AQPollingP2PType p2pmode);
	//Card Mode 처음 세팅 함수
	AQErrorCode  SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc);
	//Reader Mode 처음 세팅 함수
	AQErrorCode SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, AQPollingReaderType readermode);
	//P2P Mode 처음 세팅 함수
	AQErrorCode  SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc);
	//디바이스 리셋 함수
	BOOL ModeReset_init();
	//에러 값 가져오는 함수
	BOOL GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen);
	//NFC 함수
	//폴링 스타트 함수
	AQErrorCode PollingStart(byte reader, byte p2p, byte card);
	//폴링 다시 스타트
	AQErrorCode PollingReStart();
	//Polling Stop
	AQErrorCode PollingStop();
	//Session close
	AQErrorCode SESSIONClose();
	//디바이스 버전 채크
	AQErrorCode  AQDeviceVersion(byte* version, int& resplen);
	//AQ Sam 인증값 초기화 함수
	AQErrorCode AQAuthSamInit(byte* SamAuth, int& SamAuthlen);
	//AQ Sam 서버 인증 확인
	AQErrorCode AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen);
	//Apdu cmdresp
	AQErrorCode  NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
	//Ndef data Write
	AQErrorCode  NDEFDataWrite(byte* Ndefdata, int len);
	//Ndef data Read
	AQErrorCode  NDEFDataRead(byte* respdata, int& resplen);
	//jewel
	AQErrorCode  JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen);
	//ISO15693 APDU Command
	AQErrorCode  ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen);
	//ISO 7816 Open
	AQErrorCode  ISO7816Open(byte samIndex);
	//ISO 7816 Close
	AQErrorCode  ISO7816Close();
	//ISO 7816 APDU Command
	AQErrorCode  ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	//P2p 구현 함수
	//Ip1타입 P2p
	AQErrorCode  NFCIp1Send(byte mi, byte* _data, int len);
	//P2p Receive
	AQErrorCode  NPPServer();
	//P2p Send
	AQErrorCode  NPPClient(byte* _data, int len);
	//Mifare
	//키 인증 함수
	AQErrorCode  MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
	//Data Read 함수
	AQErrorCode  MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
	//Data Write 함수
	AQErrorCode  MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);

	//Uri Parser 함수
	void  NDEFUriParser(NfcHeader headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Mifare Uri Parser 함수
	void NDEFMifareUriParser(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Media Type "text/" Parser 함수
	void NDEFMediaTextParser(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Media Type "application/" Parser 함수
	void NDEFMediaApplicationParser(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Uri Type Ndef Data Write
	AQErrorCode ActiveUriDataWrite(NfcHeader headertype, byte* Ndefdata, int len);
	//Uri Type Ndef Data Mifare Write
	AQErrorCode ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen);
	//Ndef Media data text/ Write
	AQErrorCode ActiveMediaTextDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
	//Ndef Media data application/ Write
	AQErrorCode ActiveMediaApplicationDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
};
#ifdef __cplusplus
	}
#endif //__cplusplus
#endif// __AQDEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
