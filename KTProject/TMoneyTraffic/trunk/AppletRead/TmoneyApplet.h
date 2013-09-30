
#ifndef __TMONEYAQAPPLET_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __TMONEYAQAPPLET_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CTMoneyApplet
{
private:
	//애플릿 AID
	static byte szAppletAID[0x08];
	//FID
	static byte szFID[0x03];
public:
	//생성자
	CTMoneyApplet(void);
	//소멸자
	~CTMoneyApplet(void);
	//초기화
	BOOL initTMoneyApplet();
	//
	BOOL AppletSelect(byte* appsel, int& appsellen);
	//
	BOOL FidSelect(byte* fid, int& fidlen);
	//
	BOOL ReadRecord(byte select, byte* record, int& recordlen);
	
	//
	BOOL ReadBalance(byte* record, int& recordlen);
};
#endif// __TMONEYAQAPPLET_74F736E25AB94b5dA789E4730F58F2A1_H__
