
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
	//AQ NFc 객체 생성
	typedef AQErrorCode (WINAPI *type_AQNFCManager)(LPVOID);
	type_AQNFCManager mp_AQNFCManager;
	//AQ NFc 객체 소멸
	typedef void (WINAPI *type_AQNFCDestroy)();
	type_AQNFCDestroy mp_AQNFCDestroy;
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
	//버전 체크
	typedef AQErrorCode (WINAPI *type_AQDeviceVersion)(byte*, int&);
	type_AQDeviceVersion mp_AQDeviceVersion;
	//AQ  서버 인증값 초기화(가져오기)
	typedef AQErrorCode (WINAPI *type_AQAuthSamInit)(byte*, int&);
	type_AQAuthSamInit mp_AQAuthSamInit;
	//서버 인증값으로 응답값 받기
	typedef AQErrorCode (WINAPI *type_AQAuthVerify)(byte*, int, byte*, int&);
	type_AQAuthVerify mp_AQAuthVerify;
	//NFC 함수
	//polling Stop
	typedef AQErrorCode (WINAPI *type_PollingStop)();
	type_PollingStop mp_PollingStop;

	//Paramter Set
	typedef AQErrorCode (WINAPI *type_SetParameter)(SetParameterCmdType, byte*, int);
	type_SetParameter mp_SetParameter;
	//Parameter get
	typedef AQErrorCode (WINAPI *type_GetParameter)(GetParameterCmdType, byte*, int&);
	type_GetParameter mp_GetParameter;
	//APDU Command
	typedef AQErrorCode (WINAPI *type_NfcApduCommand)(byte* , int , byte* , int&);
	type_NfcApduCommand mp_NfcApduCommand;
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
	//Mifare 인증 함수
	typedef AQErrorCode (WINAPI *type_MIFAREAuth)(byte , byte , byte* , int);
	type_MIFAREAuth mp_MIFAREAuth;
	//Mifare Read 함수
	typedef AQErrorCode (WINAPI *type_MIFARERead)(byte , byte , byte* , int&);
	type_MIFARERead mp_MIFARERead;
	//Mifare Write 함수
	typedef AQErrorCode (WINAPI *type_MIFAREWrite)(byte , byte , byte* , int&);
	type_MIFAREWrite mp_MIFAREWrite;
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
	//Sam Count
	typedef AQErrorCode (WINAPI *type_GetSamCount)(byte, int&);
	type_GetSamCount mp_GetSamCount;
	//
	FARPROC GetProcAddressFunc(LPCTSTR lpProcName);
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
	//디바이스 버전 채크
	AQErrorCode  AQDeviceVersion(byte* version, int& resplen);
	//AQ Sam 인증값 초기화 함수
	AQErrorCode AQAuthSamInit(byte* SamAuth, int& SamAuthlen);
	//AQ Sam 서버 인증 확인
	AQErrorCode AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen);
	//NFC 함수
	//Polling Stop
	AQErrorCode PollingStop();
	//Paramter Set
	AQErrorCode SetParameter(SetParameterCmdType param, byte* data, int datalen);
	//Parameter get
	AQErrorCode GetParameter(GetParameterCmdType param, byte* respdata, int& resplen);
	//Apdu cmdresp
	AQErrorCode  NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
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
	//Mifare
	//키 인증 함수
	AQErrorCode  MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
	//Data Read 함수
	AQErrorCode  MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
	//Data Write 함수
	AQErrorCode  MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);
	//Uri Type Data Write
	AQErrorCode ActiveUriDataWrite(NfcHeader headertype, byte* _uridata, int len);
	//Uri Type  Data Mifare Write
	AQErrorCode ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen);
	//Media data text/ Write
	AQErrorCode ActiveMediaTextDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
	//Media data application/ Write
	AQErrorCode ActiveMediaApplicationDataWrite(NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
	//Sam Count
	AQErrorCode GetSamCount(byte samIndex, int& _count);

};
#ifdef __cplusplus
	}
#endif //__cplusplus
#endif// __AQDEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
