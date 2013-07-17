// MSXmlParser.cpp

#include "stdafx.h"
#include <MsXml2.h>
#include "MSXmlParser.h"
#include "../HttpClient/HttpApi.h"

#pragma comment(lib, "msxml2.lib")
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CMSXmlParser::CMSXmlParser():
pDoc(NULL)
,pNodeList(NULL)
,pNode(NULL)
,pNameNM(NULL)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CMSXmlParser::~CMSXmlParser()
{
	ReleaseXmlParser();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::initMSXmlParser(LPCTSTR _hostmane, LPCTSTR _file)
{
	CoCreateInstance(CLSID_DOMDocument, NULL, CLSCTX_INPROC_SERVER, IID_IXMLDOMDocument2, (void**)&pDoc);
	HRESULT hr;
	VARIANT_BOOL bLoad;

	CString updatestr;
	CHttpApi xmldatastring;
	xmldatastring.initinternet(_hostmane);
	xmldatastring.HttpDownloadString(_file, updatestr);
	DWORD uplen = updatestr.GetLength();
	BSTR bstrXML = updatestr.AllocSysString();

	hr = pDoc->loadXML(bstrXML, &bLoad);
	SysFreeString(bstrXML);

	if(FAILED(hr)) return FALSE;
	return TRUE;
}
BOOL CMSXmlParser::initLoadMSXmlParser(LPCTSTR _file)
{
	CoCreateInstance(CLSID_DOMDocument, NULL, CLSCTX_INPROC_SERVER, IID_IXMLDOMDocument2, (void**)&pDoc);
	HRESULT hr;
	VARIANT_BOOL bLoad;

	variant_t file(_file);
	hr = pDoc->load(file, &bLoad);
	if(FAILED(hr)) return FALSE;
	return TRUE;
}
void CMSXmlParser::ReleaseXmlParser()
{
	if(pDoc)
	{
		pDoc->Release(); pDoc = NULL;
	}
	if(pNodeList)
	{
		pNodeList->Release(); pNodeList = NULL;
	}
	if(pNode)
	{
		pNode->Release(); pNode = NULL;
	}
	if(pNameNM)
	{
		pNameNM->Release(); pNameNM = NULL;
	}
}

BOOL CMSXmlParser::Parser(LPCTSTR savename)
{
	HRESULT hr;
	if(pDoc)
	{
		BSTR bstr;
		CString strValue;
		pDoc->get_xml(&bstr);
		// BSTR º¯È¯
		USES_CONVERSION;
		strValue.Format("%s", W2A(bstr));
		SysFreeString(bstr);
		if(strValue.GetLength()==0)
			return FALSE;

		IXMLDOMElement* DOMElement;
		hr = pDoc->get_documentElement(&DOMElement);
		BSTR tagName;
		DOMElement->get_tagName(&tagName);

		IXMLDOMNodeList* pNodeDocList;
		IXMLDOMNode* pNodeDocChile;
		pDoc->get_childNodes(&pNodeDocList);
		long docnodelen; 
		long docnodecount = 0;
		BSTR docbstr;
		pNodeDocList->get_length(&docnodelen);
		while(docnodecount < docnodelen)
		{
			hr = pNodeDocList->get_item(docnodecount, &pNodeDocChile);
			pNodeDocChile->get_nodeName(&docbstr);
			IXMLDOMNamedNodeMap* docMap;
			pNodeDocChile->get_attributes(&docMap);
			long docMaplen;
			long Mapcount = 0;
			docMap->get_length(&docMaplen);

			VARIANT docValue;
			IXMLDOMNode* pRootXMLNode;
			while (Mapcount < docMaplen)
			{
				docMap->get_item(Mapcount, &pRootXMLNode);
				pRootXMLNode->get_nodeName(&bstr);
				pRootXMLNode->get_nodeValue(&docValue);
				Mapcount++;
			}
			docnodecount++;
		}
		hr = pDoc->selectNodes(L"//Item0", &pNodeList);
		long nodelen; 
		long catecount = 0;
		pNodeList->get_length(&nodelen);
		while (catecount < nodelen)
		{

			hr = pNodeList->get_item(catecount, &pNode);

			pNode->get_nodeName(&bstr);

			IXMLDOMNodeList* pNodeListtemp;
			IXMLDOMNode* pNodetemp;
			// 		pNode->get_childNodes(&pNodeListtemp);
			// 		hr = pNodeListtemp->get_item(0, &pNodetemp);
			// 		
			// 		BSTR bstr2;
			// 		BSTR bstr3;
			// 		pNodetemp->get_nodeName(&bstr3);
			// 		pNodetemp->get_text(&bstr2);
			// 
			// 		pNodetemp->get_attributes(&pNameNM);

			BSTR bstrtext;
			pNode->get_text(&bstrtext);
			pNode->get_attributes(&pNameNM);
			long countatt = 0;
			long totalatt = 0;

			pNameNM->get_length(&totalatt);
			VARIANT vardoc;
			while (countatt < totalatt)
			{
				pNameNM->get_item(countatt, &pNodetemp);
				pNodetemp->get_nodeName(&bstr);
				pNodetemp->get_nodeValue(&vardoc);
				CString __str = (LPCTSTR)_bstr_t(vardoc);
				countatt++;
			}
			catecount++;

		}
		if(_tcslen(savename)!=0)
		{
			variant_t filename(savename);
			pDoc->save(filename);
		}
		return TRUE;
	}
	return FALSE;
}