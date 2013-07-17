#pragma once

template<class T>
class CProxy_IAQModuleEvents :
	public IConnectionPointImpl<T, &__uuidof(_IAQModuleEvents)>
{
public:
	HRESULT Fire_GetNfcData( BSTR nfcdata,  LONG datalen)
	{
		HRESULT hr = S_OK;
		T * pThis = static_cast<T *>(this);
		int cConnections = m_vec.GetSize();
		for (int iConnection = 0; iConnection < cConnections; iConnection++)
		{
			pThis->Lock();
			CComPtr<IUnknown> punkConnection = m_vec.GetAt(iConnection);
			pThis->Unlock();

			IDispatch * pConnection = static_cast<IDispatch *>(punkConnection.p);

			if (pConnection)
			{
				CComVariant avarParams[2];
				avarParams[1] = nfcdata;
				avarParams[1].vt = VT_BSTR;
				avarParams[0] = datalen;
				avarParams[0].vt = VT_I4;
				CComVariant varResult;

				DISPPARAMS params = { avarParams, NULL, 2, 0 };
				hr = pConnection->Invoke(1, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_METHOD, &params, &varResult, NULL, NULL);
				CString str;
				str.Format(_T("%X"), hr);
				MessageBox(NULL, str, _T(""), MB_OK);
			}
		}
		return hr;
	}
};

