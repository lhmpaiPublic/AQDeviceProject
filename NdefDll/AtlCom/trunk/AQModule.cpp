// AQModule.cpp : CAQModule의 구현입니다.

#include "stdafx.h"
#include "AQModule.h"


// CAQModule

STDMETHODIMP CAQModule::InterfaceSupportsErrorInfo(REFIID riid)
{
	static const IID* arr[] = 
	{
		&IID_IAQModule
	};

	for (int i=0; i < sizeof(arr) / sizeof(arr[0]); i++)
	{
		if (InlineIsEqualGUID(*arr[i],riid))
			return S_OK;
	}
	return S_FALSE;
}

DWORD WINAPI CAQModule::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CAQModule* mdlg = (CAQModule*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CAQModule::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	BSTR bstr=NULL;
	int len = 0;
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
					CString str = _T("TypeA Connection");
					len = str.GetLength();
					bstr = str.AllocSysString();
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					// 받은 데이터 길이
					byte RespData[MAX_PATH];
					//받은 데이터 길이
					int Resplen=MAX_PATH;
					memset(&RespData[0], NULL, MAX_PATH);
					int datapos = 0;
					AQErrorCode::Enum error;
					for (int i = 4; i <= 12; i+=4)
					{
						error = AQDevice.MIFARERead(0, i, &RespData[datapos], Resplen);
						datapos+=Resplen;
					}
					len=datapos;
					if(error==AQErrorCode::Any_Ok)
					{
						CString TransString = _T("");
						byte ParserTemp11[MAX_PATH];
						if(RespData[0]==0x03)
						{
							int lenless = RespData[1];
							int pos = 2;
							if(lenless > 5 && (RespData[pos]== 0xD1 || RespData[pos]== 0xD2 || RespData[pos]== 0x91 || RespData[pos]== 0x92))
							{
								while (TRUE)
								{
									int temppos = 0;
									int ParserTemp11len=MAX_PATH;
									AQErrorCode::Enum er = AQDevice.NFCDataParser(&RespData[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
									if(er == AQErrorCode::Any_Ok)
									{
										TransString.Append((char*)ParserTemp11, ParserTemp11len);
										lenless -= temppos;
										pos += temppos;
										if(lenless<=0)
										{
											break;
										}
										else
										{
											TransString.Append(_T(","));
										}
									}
								}
								TransString.Append(_T("\0"));
								len = TransString.GetLength();
							}
							else
							{
								TransString = _T("Parser Error");
								len = TransString.GetLength();
							}
						}
						if(TransString.GetLength())
						{
							bstr = TransString.AllocSysString();
						}
					}
				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
					CString str = _T("Mifare1k4k Connection");
					len = str.GetLength();
					bstr = str.AllocSysString();
				}break;
			case ReaderModeDiscovered::TypeB:
				{
					CString str = _T("TypeB Connection");
					len = str.GetLength();
					bstr = str.AllocSysString();
				}break;
			case ReaderModeDiscovered::Felica:
				{
					CString str = _T("Felica Connection");
					len = str.GetLength();
					bstr = str.AllocSysString();
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					CString str = _T("Iso15693 Connection");
					len = str.GetLength();
					bstr = str.AllocSysString();
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			CString str = _T("TargetEventLost");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	}
	if(bstr!=NULL)
	{
		::CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
		CProxy_IAQModuleEvents<CAQModule>::Fire_GetNfcData(bstr, len);
		CProxyIAQModuleEvent<CAQModule>::Fire_GetNfcData(bstr, len);
		::CoUninitialize();
		if(bstr)
		{
			SysFreeString(bstr);
		}
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQModule::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CAQModule* mdlg = (CAQModule*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CAQModule::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	BSTR bstr=NULL;
	int len = 0;
	switch(cardkind)
	{
	case AQEventCardKind::FieldOn:
		{
			CString str = _T("FieldOn");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			CString str = _T("CardDeactivated");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventCardKind::CardActivated:
		{
			CString str = _T("CardActivated");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventCardKind::FieldOff:
		{
			CString str = _T("FieldOff");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventCardKind::Transaction:
		{
			CString str = _T("Transaction");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	}
	if(bstr!=NULL)
	{
		CProxy_IAQModuleEvents<CAQModule>::Fire_GetNfcData(bstr, len);
		CProxyIAQModuleEvent<CAQModule>::Fire_GetNfcData(bstr, len);
		if(bstr)
		{
			SysFreeString(bstr);
		}
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQModule::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	CAQModule* mdlg = (CAQModule*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CAQModule::P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	BSTR bstr=NULL;
	int len = 0;
	switch(p2pkind)
	{
	case AQEventP2PKind::NfcActivated:
		{
			CString str = _T("NfcActivated");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			CString str = _T("NfcDeactivated");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			CString str = _T("NfcReciveData");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventP2PKind::NfcNppData:
		{
			CString str = _T("NfcNppData");
			len = str.GetLength();
			bstr = str.AllocSysString();

		}break;
	case AQEventP2PKind::Llcp_Activated:
		{
			CString str = _T("Llcp_Activated");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			CString str = _T("Llcp_Activated");
			len = str.GetLength();
			bstr = str.AllocSysString();
		}break;
	}
	if(bstr!=NULL)
	{
		CProxy_IAQModuleEvents<CAQModule>::Fire_GetNfcData(bstr, len);
		CProxyIAQModuleEvent<CAQModule>::Fire_GetNfcData(bstr, len);
		if(bstr)
		{
			SysFreeString(bstr);
		}
	}
	return 0;
}
STDMETHODIMP CAQModule::NfcStartMode(BYTE StartMode)
{
	BSTR bstr=NULL;
	int len = 0;
	// TODO: 여기에 구현 코드를 추가합니다.
	switch(StartMode)
	{
	case AQNfcStartMode::ReaderMode_TypeA:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeA)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Reader TypeA Mode Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::ReaderMode_TypeA;
			}
		}break;
	case AQNfcStartMode::ReaderMode_TypeB:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeB)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Reader TypeB Mode Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::ReaderMode_TypeB;
			}
		}break;
	case AQNfcStartMode::ReaderMode_Felica212:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Felica212)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Reader Felica212 Mode Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::ReaderMode_Felica212;
			}
		}break;
	case AQNfcStartMode::ReaderMode_Felica424:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Felica424)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Reader Felica424 Mode Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::ReaderMode_Felica424;
			}
		}break;
	case AQNfcStartMode::ReaderMode_Iso15693:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Iso15693)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Reader Iso15693 Mode Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::ReaderMode_Iso15693;
			}
		}break;
	case AQNfcStartMode::P2PMode_106Kpassive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_106Kpassive)==AQErrorCode::Any_Ok)
			{
				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					CString str = _T("P2p Server Mode 106Kpassive Start");
					len = str.GetLength();
					bstr = str.AllocSysString();
					NfcMode = AQNfcStartMode::P2PMode_106Kpassive;
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_212Kpassive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_212Kpassive)==AQErrorCode::Any_Ok)
			{
				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					CString str = _T("P2p Server Mode 212Kpassive Start");
					len = str.GetLength();
					bstr = str.AllocSysString();
					NfcMode = AQNfcStartMode::P2PMode_212Kpassive;
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_424Kpassive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_424Kpassive)==AQErrorCode::Any_Ok)
			{
				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					CString str = _T("P2p Server Mode 424Kpassive Start");
					len = str.GetLength();
					bstr = str.AllocSysString();
					NfcMode = AQNfcStartMode::P2PMode_424Kpassive;
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_106Kactive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_106Kactive)==AQErrorCode::Any_Ok)
			{
				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					CString str = _T("P2p Server Mode 106Kactive Start");
					len = str.GetLength();
					bstr = str.AllocSysString();
					NfcMode = AQNfcStartMode::P2PMode_106Kactive;
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_212Kactive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_212Kactive)==AQErrorCode::Any_Ok)
			{
				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					CString str = _T("P2p Server Mode 212Kactive Start");
					len = str.GetLength();
					bstr = str.AllocSysString();
					NfcMode = AQNfcStartMode::P2PMode_212Kactive;
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_424Kactive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_424Kactive)==AQErrorCode::Any_Ok)
			{
				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					CString str = _T("P2p Server Mode 424Kactive Start");
					len = str.GetLength();
					bstr = str.AllocSysString();
					NfcMode = AQNfcStartMode::P2PMode_424Kactive;
				}
			}
		}break;
	case AQNfcStartMode::CardMode_Hostcard:
		{
			if(AQDevice.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Hostcard)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Card Emulation Mode Hostcard Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::CardMode_Hostcard;
			}
		}break;
	case AQNfcStartMode::CardMode_Swpcard:
		{
			if(AQDevice.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Swpcard)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Card Emulation Mode Swpcard Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::CardMode_Swpcard;
			}
		}break;
	case AQNfcStartMode::CardMode_Wicard:
		{
			if(AQDevice.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Wicard)==AQErrorCode::Any_Ok)
			{
				CString str = _T("Card Emulation Mode Wicard Start");
				len = str.GetLength();
				bstr = str.AllocSysString();
				NfcMode = AQNfcStartMode::CardMode_Wicard;
			}
		}break;
	}
	if(bstr!=NULL)
	{
		CProxy_IAQModuleEvents<CAQModule>::Fire_GetNfcData(bstr, len);
		CProxyIAQModuleEvent<CAQModule>::Fire_GetNfcData(bstr, len);
		if(bstr)
		{
			SysFreeString(bstr);
		}
	}
	return S_OK;
}
#define MAX_COMMANDDATA 2048
STDMETHODIMP CAQModule::TransferNfcData(BSTR bstrData, LONG Datalen)
{
	BSTR bstr=NULL;
	int len = 0;
	CString strData(bstrData);

	AQErrorCode::Enum error = AQDevice.AQDeviceNFCData(strData.GetBuffer(0), MAX_COMMANDDATA);
	if(error==AQErrorCode::Any_Ok)
	{
		CString str = _T("Data Write Ok");
		bstr = strData.AllocSysString();
		len = str.GetLength();
	}
	if(bstr!=NULL)
	{
		CProxy_IAQModuleEvents<CAQModule>::Fire_GetNfcData(bstr, len);
		CProxyIAQModuleEvent<CAQModule>::Fire_GetNfcData(bstr, len);
		if(bstr)
		{
			SysFreeString(bstr);
		}
	}
	return S_OK;
}
STDMETHODIMP CAQModule::JscriptCall(IDispatch* pWindow, BSTR methodname)
{
	// TODO: 여기에 구현 코드를 추가합니다.
	if(!pWindow)
	{
		::MessageBox(NULL, _T("need window interface"), NULL, MB_OK); return S_OK;
	}
	CComQIPtr<IHTMLDocument2> spDoc = pWindow;
	jmethodname = methodname;
	HRESULT hr;
	pjWindow = *((IDispatch**)&pWindow);
	//VARIANT FAR *pVarResult;
	//EXCEPINFO FAR *pExcepInfo;
	//unsigned int FAR *puArgErr;

	//
// 	hr = pWindow->GetIDsOfNames(IID_NULL, &methodname, 1, LOCALE_USER_DEFAULT, &jdispid);
// 	if(FAILED(hr))
// 	{
// 		::MessageBox(NULL, _T("no function"), NULL, MB_OK);return S_OK;
// 	}
// 	//스크립트 함수 실행
// 	DISPPARAMS disp = {NULL, NULL, 0, 0};
// 	hr = pWindow->Invoke(jdispid, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_METHOD, &disp,
// 		/*pVarResult*/NULL,/*pExcepInfo*/ NULL,/*puArgErr*/ NULL);
	return S_OK;
}
void CAQModule::JscriptEvent(BSTR bstrData, LONG Datalen)
{
	if (pjWindow)
	{
		HRESULT hr;
		CComVariant avarParams[2];
		avarParams[1] = bstrData;
		avarParams[1].vt = VT_BSTR;
		avarParams[0] = Datalen;
		avarParams[0].vt = VT_I4;
		CComVariant varResult;

		hr = pjWindow->GetIDsOfNames(IID_NULL, &jmethodname, 1, LOCALE_USER_DEFAULT, &jdispid);
		if(FAILED(hr))
		{
			CString str(jmethodname);
			::MessageBox(NULL, str, NULL, MB_OK);return;
		}
		//DISPPARAMS params = { avarParams, NULL, 2, 0 };
		DISPPARAMS params = {NULL, NULL, 0, 0};
		hr = pjWindow->Invoke(jdispid, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_METHOD, &params, NULL, NULL, NULL);
	}
}