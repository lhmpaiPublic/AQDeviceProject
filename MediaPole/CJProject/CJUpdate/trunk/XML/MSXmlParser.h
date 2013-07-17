// MSXmlParser.h

#ifndef __MSXMLPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __MSXMLPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CMSXmlParser
{
	IXMLDOMDocument2* pDoc;
	IXMLDOMNode* pNode;
	IXMLDOMNodeList* pNodeList;
	IXMLDOMAttribute* pAttribute;
	IXMLDOMNamedNodeMap* pNameNM;
// 	IXMLDOMText* pText;
// 	IXMLDOMProcessingInstruction* pPl;
// 	IXMLDOMElement* pRootElement;
// 	IXMLDOMElement* pElement;

public:
	CMSXmlParser();
	~CMSXmlParser();
	BOOL initMSXmlParser(LPCTSTR _hostmane, LPCTSTR _file);
	BOOL initLoadMSXmlParser(LPCTSTR _file);
	void ReleaseXmlParser();
	BOOL Parser(LPCTSTR savename = _T(""));
};

#endif//__MSXMLPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__
