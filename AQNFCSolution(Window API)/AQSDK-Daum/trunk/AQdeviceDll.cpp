// AQdeviceDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

//기간 라이센트 체크 (SDK 사용 기간 체크)
#define _DATALICENSECHECK

#ifdef _DATALICENSECHECK
#include "liccheck.h"
#pragma comment(lib, "liccheck.lib")
#endif// _DATALICENSECHECK

//CDeviceCmd *AQDeviceClass = NULL; 
// 
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNFCManager(LPVOID lpThreadParameter, LPTSTR lic) 
{ 
	AQErrorCode::Enum ErrorCode;
#ifdef _DATALICENSECHECK
	ErrorCode = AQErrorCode::Any_E_SamLicense;
	int licensecheck = VerifyLicFile(lic);
	if(licensecheck == 0)
	{
#endif //_DATALICENSECHECK
		ErrorCode = AQErrorCode::Any_E_NotConnected;
		if(CDeviceCmd::getInstance()!=NULL)
		{
			ErrorCode = AQDC->initAQNFC(lpThreadParameter);
		}
#ifdef _DATALICENSECHECK
	}
#endif //_DATALICENSECHECK
	return ErrorCode;
} 
//
extern "C" __declspec(dllexport) void __stdcall  AQNFCDestroy(void) 
{ 
	CDeviceCmd::ReleaseInstance(); 
}
//Card Mode 처음 세팅 함수
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte _cardtype)
{
	return AQDC->SetNFCCardMode(_cardfunc, _cardtype);
}
//Reader Mode 처음 세팅 함수
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte _readermode)
{
	return AQDC->SetNFCReaderMode(_readfunc, _readermode);
}
//P2P Mode 처음 세팅 함수
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte _p2ptype)
{
	return AQDC->SetNFCP2PMode(_p2pfunc, _p2ptype);
}
//NFC 함수
//Polling Start
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  PollingStart(byte reader, byte p2p, byte card)
{
	return AQDC->PollingStart(reader, p2p, card);
}
//Polling ReStart
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  PollingReStart()
{
	return AQDC->PollingReStart();
}
//Polling Stop
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  PollingStop()
{
	return AQDC->PollingStop();
}
//SetParmeter
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen)
{
	return AQDC->SetParameter(param, data, datalen);
}
//GetPrameter
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen)
{
	return AQDC->GetParameter(param, respdata, resplen);
}
//Session close
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SESSIONClose()
{
	return AQDC->SESSIONClose();
}
//디바이스 버전 채크
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQDeviceVersion(byte* version, int& resplen)
{
	return AQDC->AQDeviceVersion(version, resplen);
}
//디바이스 버전 채크
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  GetFirmwareVersion(byte* version, int& resplen)
{
	return AQDC->GetFirmwareVersion(version, resplen);
}
//AQ Sam init
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQAuthSamInit(byte* SamAuth, int& SamAuthlen)
{
	return AQDC->AQAuthSamInit(SamAuth, SamAuthlen);
}
//AQ Sam Server
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen)
{
	return AQDC->AQAuthVerify(Authdata, Authlen, respdata, resplen);
}
//Apdu cmdresp
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
	return AQDC->NfcApduCommand(Apdudata, len, respdata, resplen);
}
//Ndef data Write
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  NDEFDataWrite(byte* Ndefdata, int len)
{
	return AQDC->NDEFDataWrite(Ndefdata, len);
}
//Ndef data Read
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  NDEFDataRead(byte* respdata, int& resplen)
{
	return AQDC->NDEFDataRead(respdata, resplen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
{
	return AQDC->JEWELTOPAZCmdResp(_cmd, _data, len, respdata, resplen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
{
	return AQDC->ISO15693CmdResp(_cmd, payload, len, respdata, resplen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ISO7816Open(byte samIndex)
{
	return AQDC->ISO7816Open(samIndex);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ISO7816Close()
{
	return AQDC->ISO7816Close();
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	return AQDC->ISO7816CmdResp(cmddata, len, respdata, resplen);
}
//P2p 구현 함수
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  NFCIp1Send(byte mi, byte* _data, int len)
{
	return AQDC->NFCIp1Send(mi, _data, len);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  NPPServer()
{
	return AQDC->NPPServer();
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  NPPClient(byte* _data, int len)
{
	return AQDC->NPPClient(_data, len);
}
//Mifare
//키 인증 함수
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
{
	return AQDC->MIFAREAuth(sector, keykind, keydata, len);
}
//Data Read 함수
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
{
	return AQDC->MIFARERead(sector, blocknum, respdata, resplen);
}
//Data Write 함수
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
	return AQDC->MIFAREWrite(sector, blocknum, _data, len);
}
//Sam Count 확인
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  GetSamCount(byte samIndex, int& _count)
{
	return AQDC->GetSamCount(samIndex, _count);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen) 
{ 
	return AQDC->CommandNFCData(strData, maxbuflen, NFCParsebuf, NFCParselen); 
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQDeviceNFCData(char* strData, int maxbuflen) 
{ 
	return AQDC->AQDeviceNFCData(strData, maxbuflen); 
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen) 
{ 
	return AQDC->NFCDataParser(strData, strDatalen, parserpos, NFCParsebuf, NFCParselen); 
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SetFirmwareUpdateMode(FIRMWAREUPDATEEVENTFUNC_ROUTINE _firmwareupdatefunc, char* filename, int filenamelen) 
{ 
	return AQDC->SetFirmwareUpdateMode(_firmwareupdatefunc, filename, filenamelen); 
}
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  FWUpdateRequest() 
{ 
	return AQDC->FWUpdateRequest(); 
}
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  FWUpdateStart() 
{ 
	return AQDC->FWUpdateStart(); 
}
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  FWUpdateRun(byte* data, int len) 
{ 
	return AQDC->FWUpdateRun(data, len); 
}
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  FWUpdateStop() 
{ 
	return AQDC->FWUpdateStop(); 
}
//Led control
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  LEDControl(LedFParam::Enum fparam, byte ms)
{
	return AQDC->LEDControl(fparam, ms);
}
//soft Reset
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SOFTReset()
{
	return AQDC->SOFTReset();
}
//serial number write
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SERIALNumberWrite(byte* number, int numberlen)
{
	return AQDC->SERIALNumberWrite(number, numberlen);
}
//seral number read
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SERIALNumberRead(byte* number, int& numberlen)
{
	return AQDC->SERIALNumberRead(number, numberlen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQDeviceNFCDataCardWrite(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype)
{
	return AQDC->AQDeviceNFCDataCardWrite(strData, maxbuflen, _cardfunc, cardtype);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQDeviceNFCDataP2PWrite(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	return AQDC->AQDeviceNFCDataP2PWrite(strData, maxbuflen, _p2pfunc, p2ptype);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQDeviceNFCDataP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	return AQDC->AQDeviceNFCDataP2PServer(_p2pfunc, p2ptype);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcDelayP2PServer(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay)
{
	return AQDC->AQNfcDelayP2PServer(_p2pfunc, p2ptype, delay);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcDelayP2PClient(char* strData, int maxbuflen, P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype, int delay)
{
	return AQDC->AQNfcDelayP2PClient(strData, maxbuflen, _p2pfunc, p2ptype, delay);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcDelayCard(char* strData, int maxbuflen, CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype, int delay)
{
	return AQDC->AQNfcDelayCard(strData, maxbuflen, _cardfunc, cardtype, delay);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcDelayReader(READEREVENTFUNC_ROUTINE _readerfunc, byte readertype, int delay)
{
	return AQDC->AQNfcDelayReader(_readerfunc, readertype, delay);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcDelayPollingStop(GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	return AQDC->AQNfcDelayPollingStop(_genfunc, delay);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNFCDelayManager(LPVOID lpThreadParameter, GENERALEVENTFUNC_ROUTINE _genfunc, int delay, LPTSTR lic) 
{ 
	AQErrorCode::Enum ErrorCode;
#ifdef _DATALICENSECHECK
	ErrorCode = AQErrorCode::Any_E_SamLicense;
	int licensecheck = VerifyLicFile(lic);
	if(licensecheck == 0)
	{
#endif //_DATALICENSECHECK
		ErrorCode = AQErrorCode::Any_E_NotConnected;
		if(CDeviceCmd::getInstance()!=NULL)
		{
			ErrorCode = AQDC->initDelayAQNFC(lpThreadParameter, _genfunc, delay);
		}
#ifdef _DATALICENSECHECK
	}
#endif //_DATALICENSECHECK
	return ErrorCode;
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcDelayNfcOpen(GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	return AQDC->AQNfcDelayNfcOpen(_genfunc, delay);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcDelayLed(char* strData, int maxbuflen, GENERALEVENTFUNC_ROUTINE _genfunc, int delay)
{
	return AQDC->AQNfcDelayLed(strData, maxbuflen, _genfunc, delay);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  AQNfcOpenState()
{
	return AQDC->AQNfcOpenState();
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  CreateAQNfcShared(LPVOID lpThreadParameter, SHAREDEVENTFUNC_ROUTINE _sharedfunc)
{
	return AQDC->CreateAQNfcShared(lpThreadParameter, _sharedfunc);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ReleaseAQNfcShared()
{
	return AQDC->ReleaseAQNfcShared();
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SharedCommand(AQCmdKind::Enum cmd, byte* senddata, int senddatalen)
{
	return AQDC->SharedCommand(cmd, senddata, senddatalen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  SharedCommandResp(AQCmdKind::Enum cmd, byte* senddata, int senddatalen, byte* respdata, int& respdatalen)
{
	return AQDC->SharedCommandResp(cmd, senddata, senddatalen, respdata, respdatalen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ISO7816Openshared(byte samIndex)
{
	return AQDC->ISO7816Openshared(samIndex);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ISO7816CmdRespShared(byte* cmddata, int len, byte* respdata, int& resplen)
{
	return AQDC->ISO7816CmdRespShared( cmddata, len, respdata, resplen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  ISO7816CloseShared()
{
	return AQDC->ISO7816CloseShared();
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  GetWebLicenseSend32Data(byte samNum, byte* _resp, int& _resplen)
{
	return AQDC->GetWebLicenseSend32Data(samNum, _resp, _resplen);
}
//
extern "C" __declspec(dllexport) AQErrorCode::Enum __stdcall  GetWebLicenseSend16Data(byte* _data, int _len)
{
	return AQDC->GetWebLicenseSend16Data( _data, _len);
}