// AQdeviceDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

// 
extern "C" __declspec(dllimport) void*  _stdcall getInstance(void);
extern "C" __declspec(dllimport) void  _stdcall ReleaseInstance(void);

//Card Mode 처음 세팅 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall  SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte _cardtype);
//Reader Mode 처음 세팅 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte _readermode);
//P2P Mode 처음 세팅 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall  SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte _p2ptype);

//NFC 함수
//Polling Start
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall PollingStart(byte reader, byte p2p, byte card);
//Polling ReStart
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall PollingReStart();
//Polling Stop
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall PollingStop();
//Session close
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SESSIONClose();
//SetParameter
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen);
//GetPrameter
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen);
//디바이스 버전 채크
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQDeviceVersion();
//디바이스 버전 채크
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall GetFirmwareVersion();
//Apdu cmdresp
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
//Apdu cmdresp
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall GetNfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
//Ndef data Write
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NDEFDataWrite(byte* Ndefdata, int len);
//Ndef data Read
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NDEFDataRead(byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816Open(byte samIndex);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816Close();
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall GetISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
//P2p 구현 함수
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NFCIp1Send(byte mi, byte* _data, int len);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NPPServer();
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NPPClient(byte* _data, int len);
//Mifare
//키 인증 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
//Data Read 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
//Data Write 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);

//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQDeviceNFCData(char* strData, int maxbuflen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall  NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen);

//Led control
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall LEDControl(LedFParam::Enum fparam, byte ms);
//soft Reset
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SOFTReset();
//Serial number write
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SERIALNumberWrite(byte* number, int numberlen);
//Serial number Read
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SERIALNumberRead(byte* number, int& numberlen);
//Card Mode Write
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQDeviceNFCDataCardWrite(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype);
//P2P Mode Write
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQDeviceNFCDataP2PWrite(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype);
//P2P Mode Server
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQDeviceNFCDataP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype);

//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcDelayP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcDelayP2PClient(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcDelayCard(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype, int delay);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcDelayReader(READEREVENTFUNC_ROUTINE _readerfunc, byte readertype, int delay);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcDelayPollingStop(GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNFCDelayManager(LPVOID lpThreadParameter, GENERALEVENTFUNC_ROUTINE _genfunc, int delay, LPTSTR lic) ;
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcDelayNfcOpen(GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcDelayLed(char* strData, int maxbuflen, GENERALEVENTFUNC_ROUTINE _genfunc, int delay);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQNfcOpenState();
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall CreateAQNfcShared(LPVOID lpThreadParameter, SHAREDEVENTFUNC_ROUTINE _sharedfunc);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SharedCommand(AQCmdKind::Enum cmd, byte* senddata, int senddatalen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SharedCommandResp(AQCmdKind::Enum cmd, byte* senddata, int senddatalen, byte* respdata, int& respdatalen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816Openshared(byte samIndex);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816CmdRespShared(byte* cmddata, int len, byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816CloseShared();
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall GetWebLicenseSend32Data(byte samNum, byte* _resp, int& _resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall GetWebLicenseSend16Data(byte* _data, int _len);