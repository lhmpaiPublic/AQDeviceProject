
#ifndef __AQAPPLET_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQAPPLET_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CAQApplet
{
private:
	CString AppletName;
	//
	byte AppletIssue[MAX_APPLETDATA];
	int AppletIssuelen;
	//Header AID
	byte szHeaderAID[MAX_PATH];
	int szHeaderAIDlen;
	//Applet AID
	byte szAppletAID[MAX_PATH];
	int szAppletAIDlen;
	//
	byte HostRandom[MAX_PATH];
	int HostRandomlen;
	//Capfile Kind
	char CapfileKind[MAX_APPLETDATA];
	int CapfileKindlen;
	//
	BOOL bPutData;
	//
	byte SerialNumber[MAX_PATH];
	int SerialNumberlen;
	//
	byte LicenseCount[MAX_PATH];
	int LicenseCountlen;
	//
	byte LicenseDate[MAX_PATH];
	int LicenseDatelen;
	//
	byte AppletSeparator;
	int AppletSeparatorlen;
	//
	int SessionKeyGeneration_SCP02(byte* szCardRandom, byte* szHostRandom, byte* szKey, byte* szResult);
	//
	int VOP_MAC(byte * Sv , byte * PBlock , byte * Key , int nNum );
	//
	int MAC_KeyGeneration_SCP02(byte* szCardRandom, byte* szHostRandom, byte* szKey, byte* szResult);
	//
	int VOP_MAC_SCP02(byte * Sv , byte * PBlock , byte * Key , int nNum);
	//
	void GetAppletKeyENC(byte* key, int& keylen);
	//
	void GetAppletKeyMAC(byte* key, int& keylen);
public:
	//생성자
	CAQApplet(void);
	//소멸자
	~CAQApplet(void);
	//초기화
	BOOL initAQApplet(LPSTR appfile);
	//
	//BOOL InitExternalAuth();
	//
	void GetIssueState(byte* state, int& statelen);
	//
	void GetHostRandom(byte* random, int& randomlen);
	//
	BOOL GetExternalAuth(byte* CardRandom, byte* CardCryptogram, byte* S, int& nSlen);
	//
	byte GetAppletWriteData(byte num, byte* ap, int& len);
	//
	BOOL GetAppletDeleteData(byte* del, int& dellen);
	//
	BOOL GetAppletUpdateSelect(byte* sel, int& sellen);
	//
	BOOL AppletRegister(byte* reg, int& reglen);
	//
	BOOL AppletSelect(byte* appsel, int& appsellen);
	//
	BOOL GetAppletData(byte Appletkind, byte* appletcmd, int& appletcmdlen);
	//
	int AppletInfoData(byte Appletkind, byte* appletdata, int appletdatalen);
	//
	BOOL PutAppletData(byte Appletkind, byte* appletcmd, int& appletcmdlen);
	//
	BOOL PutAppletDefultData(byte Appletkind, byte* appletcmd, int& appletcmdlen);
	//
	BOOL AQAppletPinCertification(byte* pin, int& pinlen);
};
#endif// __AQAPPLET_74F736E25AB94b5dA789E4730F58F2A1_H__
