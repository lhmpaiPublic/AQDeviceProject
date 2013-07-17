// AQdeviceDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

//CDeviceCmd *AQDeviceClass = NULL; 
// 
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  AQNFCManager(LPVOID lpThreadParameter) 
{ 
	CAQCmdFormat::AQErrorCode ErrorCode = CAQCmdFormat::Any_E_None;
	if(CDeviceCmd::getInstance()!=NULL)
	{
		ErrorCode = AQDC->initAQNFC(lpThreadParameter);
	}
	return ErrorCode;
} 
extern "C" __declspec(dllexport) void __stdcall  AQNFCDestroy(void) 
{ 
	CDeviceCmd::ReleaseInstance(); 
}
//CDeviceCmd *AQDeviceClass = NULL; 
// 
extern "C" __declspec(dllexport) void* __stdcall  getInstance(void) 
{ 
	return CDeviceCmd::getInstance(); 
} 
extern "C" __declspec(dllexport) void __stdcall  ReleaseInstance(void) 
{ 
	CDeviceCmd::ReleaseInstance(); 
}
//디바이스 초기화
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc)
{
	return AQDC->initDevice(lpThreadParameter, _readfunc, _p2pfunc, _cardfunc);
}
//Card Mode 처음 세팅 함수
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc)
{
	return AQDC->SetNFCCardMode(_cardfunc);
}
//Reader Mode 처음 세팅 함수
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, CAQCmdFormat::AQPollingReaderType readermode)
{
	return AQDC->SetNFCReaderMode(_readfunc, readermode);
}
//P2P Mode 처음 세팅 함수
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc)
{
	return AQDC->SetNFCP2PMode(_p2pfunc);
}
//Card Mode 처음 세팅 함수
extern "C" __declspec(dllexport) void __stdcall  SetFirstNFCCardModeSetting(CAQCmdFormat::AQPollingCardType cardmode)
{
	AQDC->SetFirstNFCCardModeSetting(cardmode);
}
//Reader Mode 처음 세팅 함수
extern "C" __declspec(dllexport) void __stdcall  SetFirstNFCReaderModeSetting(CAQCmdFormat::AQPollingReaderType readermode)
{
	AQDC->SetFirstNFCReaderModeSetting(readermode);
}
//P2P Mode 처음 세팅 함수
extern "C" __declspec(dllexport) void __stdcall  SetFirstNFCP2PModeSetting(CAQCmdFormat::AQPollingP2PType p2pmode)
{
	AQDC->SetFirstNFCP2PModeSetting(p2pmode);
}

//디바이스 다시 초기화(시리얼 포트까지 초기화)
extern "C" __declspec(dllexport) BOOL __stdcall  ModeReset_init()
{
	return AQDC->ModeReset_init();
}
//
extern "C" __declspec(dllexport) BOOL __stdcall  GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen)
{
	return AQDC->GetNFCCommandErrorData(ErrorData, ErrorDatalen);
}

//NFC 함수
//Polling Start
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  PollingStart(byte reader, byte p2p, byte card)
{
	return AQDC->PollingStart(reader, p2p, card);
}
//Polling ReStart
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  PollingReStart()
{
	return AQDC->PollingReStart();
}
//Polling Stop
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  PollingStop()
{
	return AQDC->PollingStop();
}
//SetParmeter
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  SetParameter(CAQCmdFormat::SetParameterCmdType param, byte* data, int datalen)
{
	return AQDC->SetParameter(param, data, datalen);
}
//GetPrameter
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  GetParameter(CAQCmdFormat::GetParameterCmdType param, byte* respdata, int& resplen)
{
	return AQDC->GetParameter(param, respdata, resplen);
}
//Session close
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  SESSIONClose()
{
	return AQDC->SESSIONClose();
}
//디바이스 버전 채크
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  AQDeviceVersion(byte* version, int& resplen)
{
	return AQDC->AQDeviceVersion(version, resplen);
}
//AQ Sam init
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  AQAuthSamInit(byte* SamAuth, int& SamAuthlen)
{
	return AQDC->AQAuthSamInit(SamAuth, SamAuthlen);
}
//AQ Sam Server
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen)
{
	return AQDC->AQAuthVerify(Authdata, Authlen, respdata, resplen);
}
//Apdu cmdresp
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
	return AQDC->NfcApduCommand(Apdudata, len, respdata, resplen);
}
//Ndef data Write
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  NDEFDataWrite(byte* Ndefdata, int len)
{
	return AQDC->NDEFDataWrite(Ndefdata, len);
}
//Ndef data Read
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  NDEFDataRead(byte* respdata, int& resplen)
{
	return AQDC->NDEFDataRead(respdata, resplen);
}
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
{
	return AQDC->JEWELTOPAZCmdResp(_cmd, _data, len, respdata, resplen);
}
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
{
	return AQDC->ISO15693CmdResp(_cmd, payload, len, respdata, resplen);
}
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ISO7816Open(byte samIndex)
{
	return AQDC->ISO7816Open(samIndex);
}
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ISO7816Close()
{
	return AQDC->ISO7816Close();
}
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	return AQDC->ISO7816CmdResp(cmddata, len, respdata, resplen);
}
//P2p 구현 함수
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  NFCIp1Send(byte mi, byte* _data, int len)
{
	return AQDC->NFCIp1Send(mi, _data, len);
}
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  NPPServer()
{
	return AQDC->NPPServer();
}
//
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  NPPClient(byte* _data, int len)
{
	return AQDC->NPPClient(_data, len);
}
//Mifare
//키 인증 함수
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
{
	return AQDC->MIFAREAuth(sector, keykind, keydata, len);
}
//Data Read 함수
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
{
	return AQDC->MIFARERead(sector, blocknum, respdata, resplen);
}
//Data Write 함수
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
	return AQDC->MIFAREWrite(sector, blocknum, _data, len);
}
//Uri Parser 함수
extern "C" __declspec(dllexport) void __stdcall  NDEFUriParser(CAQCmdFormat::NfcHeader headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcUriRecord::makePayloadData(headertype, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//Mifare Uri Parser 함수
extern "C" __declspec(dllexport) void __stdcall  NDEFMifareUriParser(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcUriRecord::makeMifareWriteData(uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//Media Type "text/" Parser 함수
extern "C" __declspec(dllexport) void __stdcall  NDEFMediaTextParser(CAQCmdFormat::NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcTnfMediaType::makePayloadData(headertype, CAQCmdFormat::mime_text, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//Media Type "application/" Parser 함수
extern "C" __declspec(dllexport) void __stdcall  NDEFMediaApplicationParser(CAQCmdFormat::NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	CNfcTnfMediaType::makePayloadData(headertype, CAQCmdFormat::mime_application, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//Uri Type Ndef Data Write
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ActiveUriDataWrite(CAQCmdFormat::NfcHeader headertype, byte* Ndefdata, int len)
{
	return AQDC->ActiveUriDataWrite(headertype, Ndefdata, len);
}
//Uri Type Ndef Data Mifare Write
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen)
{
	return AQDC->ActiveMifareUriDataWrite(sector, blocknum, _uridata, uridatalen);
}
////Ndef Media data text/ Write
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ActiveMediaTextDataWrite(CAQCmdFormat::NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	return AQDC->ActiveMediaTextDataWrite(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen);
}
////Ndef Media data application/ Write
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  ActiveMediaApplicationDataWrite(CAQCmdFormat::NfcHeader headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	return AQDC->ActiveMediaApplicationDataWrite(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen);
}
//Sam Count 확인
extern "C" __declspec(dllexport) CAQCmdFormat::AQErrorCode __stdcall  GetSamCount(byte samIndex, int& _count)
{
	return AQDC->GetSamCount(samIndex, _count);
}