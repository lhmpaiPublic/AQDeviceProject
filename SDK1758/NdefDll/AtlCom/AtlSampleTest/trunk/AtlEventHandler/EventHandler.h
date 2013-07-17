// Coclass

class ATL_NO_VTABLE CEventHandler : 
public CComObjectRoot,
public IDispatchImpl<IAQModuleEvent,&IID_IAQModuleEvent, &LIBID_AQModuleServerLib>
{
public:
	BEGIN_COM_MAP(CEventHandler)
		COM_INTERFACE_ENTRY(IDispatch)
		COM_INTERFACE_ENTRY(IAQModuleEvent)
		END_COM_MAP()
		
		STDMETHOD(raw_GetNfcData) (BSTR nfcdata, LONG datalen);
};
