// AQModule.h : CAQModule의 선언입니다.

#pragma once
#include "resource.h"       // 주 기호입니다.

#include "AQModuleServer_i.h"
#include "_IAQModuleEvents_CP.h"
#include "IAQModuleEvent_CP.H"


#if defined(_WIN32_WCE) && !defined(_CE_DCOM) && !defined(_CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA)
#error "단일 스레드 COM 개체는 전체 DCOM 지원을 포함하지 않는 Windows Mobile 플랫폼과 같은 Windows CE 플랫폼에서 제대로 지원되지 않습니다. ATL이 단일 스레드 COM 개체의 생성을 지원하고 단일 스레드 COM 개체 구현을 사용할 수 있도록 _CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA를 정의하십시오. rgs 파일의 스레딩 모델은 DCOM Windows CE가 아닌 플랫폼에서 지원되는 유일한 스레딩 모델이므로 'Free'로 설정되어 있습니다."
#endif



// CAQModule

class ATL_NO_VTABLE CAQModule :
	public CComObjectRootEx<CComSingleThreadModel>,
	public CComCoClass<CAQModule, &CLSID_AQModule>,
	public ISupportErrorInfo,
	public IConnectionPointContainerImpl<CAQModule>,
	public CProxy_IAQModuleEvents<CAQModule>,
	public IDispatchImpl<IAQModule, &IID_IAQModule, &LIBID_AQModuleServerLib, /*wMajor =*/ 1, /*wMinor =*/ 0>,
	public IProvideClassInfo2Impl<&CLSID_AQModule, &DIID__IAQModuleEvents, &LIBID_AQModuleServerLib, 1, 0>,
	public CProxyIAQModuleEvent<CAQModule>
{
public:
	CAQdeviceCmd AQDevice;
	AQErrorCode::Enum bAQStart;
	BSTR nfcdata;
	LONG datalen;
	AQNfcStartMode::Enum NfcMode;
//	TCHAR ModuleName[MAX_PATH];
	//jscript
	DISPID jdispid;
	IDispatch* pjWindow;
	BSTR jmethodname;

	CAQModule():
	nfcdata(NULL),
	datalen(0),
	jdispid(0),
	pjWindow(NULL),
	jmethodname(NULL),
	NfcMode(AQNfcStartMode::Mode_None)
	{
	}

DECLARE_REGISTRY_RESOURCEID(IDR_AQMODULE)


BEGIN_COM_MAP(CAQModule)
	COM_INTERFACE_ENTRY(IAQModule)
	COM_INTERFACE_ENTRY(IDispatch)
	COM_INTERFACE_ENTRY(ISupportErrorInfo)
	COM_INTERFACE_ENTRY(IConnectionPointContainer)
	COM_INTERFACE_ENTRY(IProvideClassInfo2)
	COM_INTERFACE_ENTRY(IProvideClassInfo)
END_COM_MAP()

BEGIN_CONNECTION_POINT_MAP(CAQModule)
	CONNECTION_POINT_ENTRY(__uuidof(IAQModuleEvent))
	CONNECTION_POINT_ENTRY(__uuidof(_IAQModuleEvents))
END_CONNECTION_POINT_MAP()
// ISupportsErrorInfo
	STDMETHOD(InterfaceSupportsErrorInfo)(REFIID riid);

	DECLARE_PROTECT_FINAL_CONSTRUCT()

	HRESULT FinalConstruct()
	{
		::CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
// 		//윈도우 이름을 자신의 실행파일 이름으로 한다
// 		memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
// 		GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
// 		//파일의 경로(path)를 지워준다
// 		PathStripPath(ModuleName);
		if(AQDevice.initAQdeviceCmd(NULL, _T("AQdeviceDll.dll")))
			bAQStart = AQDevice.AQNFCManager(this);

		switch(bAQStart)
		{
		case AQErrorCode::Any_Ok:
			{
// 				memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
// 				GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
			}
			break;
		case AQErrorCode::Any_E_NotNfcOpen:
			{
				
			}
			break;
		case AQErrorCode::Any_E_NotSerialPort:
			{
				
			}
			break;
		case AQErrorCode::Any_E_NotLoadLib:
			{
				
			}
			break;
		}
		return S_OK;
	}

	void FinalRelease()
	{
		if(bAQStart==AQErrorCode::Any_Ok)
			AQDevice.AQNFCDestroy();
		::CoUninitialize();
	}

public:
	//Card 모드 콜백
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);

	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);

	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);

	STDMETHOD(NfcStartMode)(BYTE StartMode);
	STDMETHOD(TransferNfcData)(BSTR bstrData, LONG Datalen);
	STDMETHOD(JscriptCall)(IDispatch* pWindow, BSTR methodname);

	void JscriptEvent(BSTR bstrData, LONG Datalen);
};

OBJECT_ENTRY_AUTO(__uuidof(AQModule), CAQModule)
