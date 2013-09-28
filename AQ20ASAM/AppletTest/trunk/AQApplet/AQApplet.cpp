
#include "stdAfx.h"
#include "AQApplet.h"
#include "../Encryption/DES.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAQApplet::CAQApplet(void):
AppletName(_T(""))
{
	//
	memset(AppletIssue, 0, MAX_APPLETDATA);
	AppletIssuelen=0;
	//Header AID
	memset(szHeaderAID, 0, MAX_PATH);
	szHeaderAIDlen=0;
	//Applet AID
	memset(szAppletAID, 0, MAX_PATH);
	szAppletAIDlen=0;
	//
	memset(HostRandom, 0, MAX_PATH);
	HostRandomlen=0;
	//
	memset(CapfileKind, 0, MAX_APPLETDATA);
	CapfileKindlen=0;
	//
	bPutData=FALSE;
	//
	memset(SerialNumber, 0, MAX_PATH);
	SerialNumberlen=0;
	//
	memset(LicenseCount, 0, MAX_PATH);
	LicenseCountlen=0;
	//
	memset(LicenseDate, 0, MAX_PATH);
	LicenseDatelen=0;
	//
	AppletSeparator=0;
	AppletSeparatorlen=0;
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAQApplet::~CAQApplet(void)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAQApplet::initAQApplet(LPSTR appfile)
{
	BOOL b=FALSE;
	byte *AppletData=NULL;
	int Appletlen=0;
	//
	AppletName = appfile;
	if(GAFileStream::CreateByteReadFile(appfile, AppletData, Appletlen))
	{
		CString CapOrder[11]={_T("Header.cap"),_T("Directory.cap"),_T("Import.cap"), _T("Applet.cap"),
			_T("Class.cap"), _T("Method.cap"), _T("StaticField.cap"), _T("Export.cap"), _T("ConstantPool.cap"),
			_T("RefLocation.cap"), _T("Descriptor.cap")};
		// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
		//스트링 저장 CAtlMap //쿠폰, 영상, 멀티쿠폰 아이디 찾기 - ActiveURL로 찾음
		typedef CAtlMap<CString,DWORD,CStringElementTraits<CString> > AppletMap;
		typedef CAtlMap<CString,DWORD,CStringElementTraits<CString> >::CPair* AppletMapPair;
		AppletMap AppletMapFile;

		int pos = 0;
		while(pos < Appletlen)
		{
			if(AppletData[pos]!=0x50 || AppletData[pos+1]!=0x4B || AppletData[pos+2]!=0x03 || AppletData[pos+3]!=0x04)
				break;
			//byte Temp[MAX_COMMANDDATA]={0, };
			//memcpy(Temp, &AppletData[pos], Appletlen-pos);
			pos += 30;
			int len=0;
			char capname[MAX_PATH];
			char chlen[5];
			memset(capname, 0, MAX_PATH);
			memcpy(&len, &AppletData[pos-4], 4);
			memcpy(capname, &AppletData[pos], len);
			CString NameCap = 0;
			TCHAR* point = _tcsrchr(&capname[0], '/')+1;
			NameCap = point;
			pos+=len;
			len = 0;
			byte Capfile[MAX_APPLETDATA];
			memset(Capfile, 0, MAX_APPLETDATA);
			memset(chlen, 0, 5);
			chlen[0]=AppletData[pos+2];
			chlen[1]=AppletData[pos+1];
			memcpy(&len, &chlen[0], 4);
			len+=3;
			memcpy(Capfile, &AppletData[pos], len);
			AppletMapFile[NameCap]= MAKELONG(pos, len);
			pos+=len;
			if(NameCap.Compare(_T("Header.cap"))==0)
			{
				//AID 저장 변수
				memset(szHeaderAID, 0, MAX_PATH);
				szHeaderAIDlen = Capfile[12]+1;
				memcpy(&szHeaderAID[0],&Capfile[12],szHeaderAIDlen);
			}
			if(NameCap.Compare(_T("Applet.cap"))==0)
			{
				//AID 저장 변수
				memset(szAppletAID, 0, MAX_PATH);
				szAppletAIDlen = Capfile[4]+1;
				memcpy(&szAppletAID[0],&Capfile[4],szAppletAIDlen);
			}
		}
		//발급 Cap Data Make
		AppletIssuelen = 0;
		memset(AppletIssue, 0, MAX_APPLETDATA);
		AppletIssue[AppletIssuelen++]=0xC4;
		AppletIssue[AppletIssuelen++]=0x82;
		AppletIssuelen+=2;
		for(int i = 0; i < 11; i++)
		{
			AppletMapPair apPair = AppletMapFile.Lookup(CapOrder[i]);
			if(apPair)
			{
				memcpy(&AppletIssue[AppletIssuelen], &AppletData[LOWORD(apPair->m_value)], HIWORD(apPair->m_value));
				int ii = HIWORD(apPair->m_value);
				AppletIssuelen+=HIWORD(apPair->m_value);
			}
		}
		int templen = AppletIssuelen - 4;//0xC4, 0x82 len => 총 길이에서 - 4byte applet 순수 길이
		byte templenbuf[5];
		memset(templenbuf, 0, 5);
		memcpy(templenbuf, &templen, 4);
		AppletIssue[2] = templenbuf[1];
		AppletIssue[3] = templenbuf[0];

		//Cap file Kind
		memset(CapfileKind, 0, MAX_APPLETDATA);
		CapfileKindlen=0;
		while(pos < Appletlen)
		{
			if(AppletData[pos]!=0x50 || AppletData[pos+1]!=0x4B || AppletData[pos+2]!=0x01 || AppletData[pos+3]!=0x02)
				break;
			pos += 28;
			int len=0;
			memcpy(&len, &AppletData[pos], 4);
			pos += 18;
			memcpy(&CapfileKind[CapfileKindlen], &AppletData[pos], len);
			CapfileKindlen+=len;
			CapfileKind[CapfileKindlen++]=0x2C;
			pos+=len;
		}
		//애플릿 파일 Load Data 메모리 해제
		if(AppletData)
		{
			delete AppletData; Appletlen = 0;
		}
		b=TRUE;
	}
	return b;
}
int CAQApplet::SessionKeyGeneration_SCP02(byte* szCardRandom, byte* szHostRandom, byte* szKey, byte* szResult)
{
	int nRet = 0 ;
	BYTE szData[20] ;

	memset( szData , 0x00 , 20 ) ;
	szData[0] = 0x01;
	szData[1] = 0x82;
	memcpy( &szData[2] , &szCardRandom[0] , 2 ) ;
	Encipher_CBC(szData, szKey, szResult); 
	return nRet ;
}
int CAQApplet::VOP_MAC(byte * Sv , byte * PBlock , byte * Key , int nNum )
{
	int i;
	int nBlk;
	BYTE Block[1024] ;
	BYTE MSBKey[10] ;
	BYTE Source[10];

	memset(Source, 0x00, 10);
	memset(Block, 0x00, 1024);
	memcpy(Block, PBlock, nNum);

	memset( MSBKey , 0x00 , 10 ) ;
	memcpy( MSBKey , (char *)&Key[0] , 8 ) ;
	if ( (nNum % 8) == 0 )
		nBlk = ( nNum / 8 ) + 1 ;
	else
		nBlk = ( nNum / 8 ) + 1 ;
	Block[nNum] = 0x80 ;
	for(i=0;i<nBlk;i++)
	{
		Xor(Source,Block+i*8,8);
		Encipher(Source,Key,Source);
	}
	memcpy( Sv , Source , 8 );	
	return 1 ;
}
int CAQApplet::MAC_KeyGeneration_SCP02(byte* szCardRandom, byte* szHostRandom, byte* szKey, byte* szResult)
{
	int nRet = 0 ;
	BYTE szData[20] ;

	memset( szData , 0x00 , 20 ) ;
	szData[0] = 0x01;
	szData[1] = 0x01;
	memcpy( &szData[2] , &szCardRandom[0] , 2 ) ;

	Encipher_CBC(szData, szKey, szResult); 
	return nRet ;
}
int CAQApplet::VOP_MAC_SCP02(byte * Sv , byte * PBlock , byte * Key , int nNum)
{
	int i;
	int nBlk;
	BYTE Block[1024] ;
	BYTE MSBKey[10] ;
	BYTE Source[10];

	memset(Source, 0x00, 10);
	memset(Block, 0x00, 1024);
	memcpy(Block, PBlock, nNum);

	memset( MSBKey , 0x00 , 10 ) ;
	memcpy( MSBKey , (char *)&Key[0] , 8 ) ;
	if ( (nNum % 8) == 0 )
		nBlk = ( nNum / 8 ) + 1 ;
	else
		nBlk = ( nNum / 8 ) + 1 ;
	Block[nNum] = 0x80 ;
	//---------------------------

	for(i=0;i<nBlk;i++)
	{
		Xor(Source,Block+i*8,8);
		Encipher_DES(Source,Key,Source);
	}

	Decipher_DES(Source, &Key[8], Source);
	Encipher_DES(Source, Key, Source);
	memcpy( Sv , Source , 8 );	
	return 1 ;
}
// BOOL CAQApplet::InitExternalAuth()
// {
// 	int nRet = 0 , nLen = 0 , nLen1 = 0 , L = 0 ;
// 	BYTE HostRandom[10] , MAC_Data[10] ,CardRandom[10],CardCryptogram[10], RetData[4];
// 	BYTE S[48] , D[128] , szTemporary[20] , szSessionKey[20] , szResult[20] ;
// 	BYTE szData[20] ;
// 
// 	memset( RetData , 0x00 , 4 ) ;
// 	memset( S , 0x00 , 48 ) ;
// 	memset( D , 0x00 , 128 ) ;
// 	memset( HostRandom , 0x00 , 10 ) ;
// 	memset( CardRandom , 0x00 , 10 ) ;
// 	memset( MAC_Data , 0x00 , 10 ) ;
// 	memset( CardCryptogram , 0x00 , 10 ) ;
// 	memset( szSessionKey , 0x00 , 20 ) ;
// 
// 	srand(0xff) ;
// 	for ( int i = 0 ; i < 8 ; i++ )
// 	{
// 		HostRandom[i] = rand() % 0xff ;
// 	}
// 	CString hex = CTypeChangHelp::byteToHexbyteValue(HostRandom, 8);
// 	CString randomapdu;
// 	randomapdu.Format(_T("%s%02X%s00"),_T("80500000"), 8, hex);
// 	byte sendData[MAX_COMMANDDATA];
// 	int  sendDatalen=MAX_COMMANDDATA;
// 	byte RespData[MAX_COMMANDDATA];
// 	int  RespDatalen=MAX_COMMANDDATA;
// 	sendDatalen = CTypeChangHelp::ChangeHexCord(randomapdu, sendData, sendDatalen);
// 	if(GetISO7816CmdResp(sendData, sendDatalen, RespData, RespDatalen))
// 	{
// 
// 		memcpy(CardRandom		, &RespData[0x0D] , 8 ) ;
// 		memcpy(CardCryptogram	, &RespData[0x15] , 8 ) ;
// 
// 		CString enc = _T("404142434445464748494A4B4C4D4E4F");
// 		CString mac = _T("404142434445464748494A4B4C4D4E4F");
// 		BYTE Kenc[20] , Kmac[20] ;
// 		int Kenclen=20, Kmaclen=20;
// 		memset( Kenc , 0x00 , 20 ) ;
// 		memset( Kmac , 0x00 , 20 ) ;
// 		Kenclen = CTypeChangHelp::ChangeHexCord(enc, Kenc, Kenclen);
// 		Kmaclen = CTypeChangHelp::ChangeHexCord(enc, Kmac, Kmaclen);
// 
// 		memset( szTemporary , 0x00 , 20 ) ;
// 		memset( szResult , 0x00 , 20 ) ;
// 		memset( szData , 0x00 , 20 ) ;
// 
// 		nRet = SessionKeyGeneration_SCP02(CardRandom, HostRandom , Kenc , szSessionKey ) ;
// 
// 
// 		memcpy( szData		, HostRandom , 8 ) ;	// generate card cryptogram data
// 		memcpy( &szData[8]	, CardRandom , 8 ) ;
// 
// 		nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;
// 
// 		//AppendLog_Byte( szResult , 8 ) ;
// 
// 		if ( memcmp( szResult , CardCryptogram , 8 ) != 0 )
// 		{
// 			return FALSE;
// 		}
// 		memset( szData , 0x00 , 20 ) ;
// 		memset( szResult , 0x00 , 20 ) ;
// 		memcpy( szData		, CardRandom , 8 ) ;	// generate input data for host cryptogram data
// 		memcpy( &szData[8]	, HostRandom , 8 ) ;
// 		nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;
// 
// 		memset( S , 0x00 , 48 ) ;
// 		S[0] = 0x84 ;
// 		S[1] = 0x82 ;
// 		S[2] = 0x00 ;
// 		S[3] = 0x00 ;
// 		S[4] = 0x10 ;
// 		memcpy( &S[5] , &szResult[0] , 8 ) ; 
// 		memset( szSessionKey , 0x00 , 20 ) ;
// 		nRet = MAC_KeyGeneration_SCP02( CardRandom , HostRandom , Kmac , szSessionKey ) ;
// 		memset( szResult , 0x00 , 20 ) ;
// 		nRet = VOP_MAC_SCP02( szResult , S , szSessionKey , 13 ) ;
// 		memcpy( &S[13] , szResult , 8 ) ;
// 		nLen = 21 ;
// 
// 		byte RespData[MAX_COMMANDDATA];
// 		int  RespDatalen=MAX_COMMANDDATA;
// 		if(GetISO7816CmdResp(S, nLen, RespData, RespDatalen))
// 		{
// 			return TRUE;
// 		}
// 	}
// 	return FALSE;
// }
void CAQApplet::GetIssueState(byte* state, int& statelen)
{
	//_T("80CA006600")
	memset( state , 0x00 , statelen);
	statelen=0;
	state[statelen++]=0x80;
	state[statelen++]=0xCA;
	state[statelen++]=0x00;
	state[statelen++]=0x66;
	state[statelen++]=0x00;
}
void CAQApplet::GetHostRandom(byte* random, int& randomlen)
{
	memset( HostRandom , 0x00 , MAX_PATH);
	HostRandomlen=0;
	memset( random , 0x00 , randomlen);
	randomlen=0;
	random[randomlen++]=0x80;
	random[randomlen++]=0x50;
	random[randomlen++]=0x00;
	random[randomlen++]=0x00;
	random[randomlen++]=0x08;
	srand(0xff) ;
	for ( int i = 0 ; i < 8 ; i++ )
	{
		HostRandom[HostRandomlen++]=rand()%0xff;
	}
	memcpy(&random[randomlen], HostRandom, HostRandomlen);
	randomlen+=HostRandomlen;
}
BOOL CAQApplet::GetExternalAuth(byte* CardRandom, byte* CardCryptogram, byte* S, int& nSlen)
{
	int nRet = 0;
	BYTE RetData[4];
	BYTE szSessionKey[20] , szResult[20] ;
	BYTE szData[20] ;

	memset( RetData , 0x00 , 4 ) ;
	memset( S , 0x00 , nSlen) ;
	nSlen = 0;
	memset( szSessionKey , 0x00 , 20 ) ;

	//CString enc = _T("404142434445464748494A4B4C4D4E4F");
	//CString mac = _T("404142434445464748494A4B4C4D4E4F");

	int Kenclen=20, Kmaclen=20;
	BYTE Kenc[20];
	BYTE Kmac[20];
	GetAppletKeyENC(Kenc, Kenclen);
	GetAppletKeyMAC(Kmac, Kmaclen);

	memset( szResult , 0x00 , 20 ) ;
	memset( szData , 0x00 , 20 ) ;

	nRet = SessionKeyGeneration_SCP02(CardRandom, HostRandom , Kenc , szSessionKey ) ;


	memcpy( szData		, HostRandom , 8 ) ;	// generate card cryptogram data
	memcpy( &szData[8]	, CardRandom , 8 ) ;

	nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;

	if ( memcmp( szResult , CardCryptogram , 8 ) != 0 )
	{
		return FALSE;
	}
	memset( szData , 0x00 , 20 ) ;
	memset( szResult , 0x00 , 20 ) ;
	memcpy( szData		, CardRandom , 8 ) ;	// generate input data for host cryptogram data
	memcpy( &szData[8]	, HostRandom , 8 ) ;
	nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;

	memset( S , 0x00 , 48 ) ;
	S[0] = 0x84 ;
	S[1] = 0x82 ;
	S[2] = 0x00 ;
	S[3] = 0x00 ;
	S[4] = 0x10 ;
	memcpy( &S[5] , &szResult[0] , 8 ) ; 
	memset( szSessionKey , 0x00 , 20 ) ;
	nRet = MAC_KeyGeneration_SCP02( CardRandom , HostRandom , Kmac , szSessionKey ) ;
	memset( szResult , 0x00 , 20 ) ;
	nRet = VOP_MAC_SCP02( szResult , S , szSessionKey , 13 ) ;
	memcpy( &S[13] , szResult , 8 ) ;
	nSlen = 21 ;
	return TRUE;
}

byte CAQApplet::GetAppletWriteData(byte num, byte* ap, int& len)
{
	byte flag = 0;
	if(AppletIssuelen<=0)
		return flag;
	memset(ap, 0, len);
	len=0;
	ap[len++]=0x80;
	ap[len++]=0xE8;
	ap[len++]=0x00;
	ap[len++]=num;
	if(0xEF * (num+1) < AppletIssuelen)
	{
		ap[len++]=0xEF;
		memcpy(&ap[len], &AppletIssue[num*0xEF], 0xEF);
		len+=0xEF;
		ap[len++]=0x00;
		flag=0x01;
	}
	else
	{
		ap[2]=0x80;
		ap[len++]=AppletIssuelen%0xEF;
		memcpy(&ap[len], &AppletIssue[num*0xEF], ap[4]);
		len+=ap[4];
		ap[len++]=0x00;
		flag=0x02;
	}
	return flag;
}
BOOL CAQApplet::GetAppletDeleteData(byte* del, int& dellen)
{
	BOOL b=FALSE;
	if(szHeaderAIDlen>0)
	{
		memset(del, 0, dellen);
		dellen=0;
		del[dellen++]=0x80;
		del[dellen++]=0xE4;
		del[dellen++]=0x00;
		del[dellen++]=0x80;
		del[dellen++]=(szHeaderAID[0]+2)&0xFF;
		del[dellen++]=0x4F;
		memcpy(&del[dellen], &szHeaderAID[0], szHeaderAIDlen);
		dellen+=szHeaderAIDlen;
		del[dellen++]=0x00;
		b=TRUE;
	}
	return b;
}
BOOL CAQApplet::GetAppletUpdateSelect(byte* sel, int& sellen)
{
	BOOL b=FALSE;
	if(szHeaderAIDlen>0)
	{
		memset(sel, 0, sellen);
		sellen=0;
		sel[sellen++]=0x80;
		sel[sellen++]=0xE6;
		sel[sellen++]=0x02;
		sel[sellen++]=0x00;
		sel[sellen++]=(szHeaderAIDlen+12)&0xFF;
		memcpy(&sel[sellen], &szHeaderAID[0], szHeaderAIDlen);
		sellen+=szHeaderAIDlen;
		sel[sellen++]=0x08;
		sel[sellen++]=0xA0;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		sel[sellen++]=0x03;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		sel[sellen++]=0x00;
		b=TRUE;
	}
	return b;
}
BOOL CAQApplet::AppletRegister(byte* reg, int& reglen)
{
	BOOL b=FALSE;
	if(szHeaderAIDlen>0 && szAppletAIDlen > 0)
	{
		memset(reg, 0, reglen);
		reglen=0;
		reg[reglen++]=0x80;
		reg[reglen++]=0xE6;
		reg[reglen++]=0x0C;
		reg[reglen++]=0x00;
		reg[reglen++]=(szHeaderAIDlen+(2*szAppletAIDlen)+6)&0xFF;
		memcpy(&reg[reglen], &szHeaderAID[0], szHeaderAIDlen);
		reglen+=szHeaderAIDlen;
		memcpy(&reg[reglen], &szAppletAID[0], szAppletAIDlen);
		reglen+=szAppletAIDlen;
		memcpy(&reg[reglen], &szAppletAID[0], szAppletAIDlen);
		reglen+=szAppletAIDlen;
		reg[reglen++]=0x01;
		reg[reglen++]=0x00;
		reg[reglen++]=0x02;
		reg[reglen++]=0xC9;
		reg[reglen++]=0x00;
		reg[reglen++]=0x00;
		reg[reglen++]=0x00;
		b=TRUE;
	}
	return b;
}
//
void CAQApplet::GetAppletKeyENC(byte* key, int& keylen)
{
	//_T("404142434445464748494A4B4C4D4E4F");
	memset(key, 0, keylen);
	keylen=0;
	key[keylen++]=0x40;
	key[keylen++]=0x41;
	key[keylen++]=0x42;
	key[keylen++]=0x43;
	key[keylen++]=0x44;
	key[keylen++]=0x45;
	key[keylen++]=0x46;
	key[keylen++]=0x47;
	key[keylen++]=0x48;
	key[keylen++]=0x49;
	key[keylen++]=0x4A;
	key[keylen++]=0x4B;
	key[keylen++]=0x4C;
	key[keylen++]=0x4D;
	key[keylen++]=0x4E;
	key[keylen++]=0x4F;
}
//
void CAQApplet::GetAppletKeyMAC(byte* key, int& keylen)
{
	//_T("404142434445464748494A4B4C4D4E4F");
	memset(key, 0, keylen);
	keylen=0;
	key[keylen++]=0x40;
	key[keylen++]=0x41;
	key[keylen++]=0x42;
	key[keylen++]=0x43;
	key[keylen++]=0x44;
	key[keylen++]=0x45;
	key[keylen++]=0x46;
	key[keylen++]=0x47;
	key[keylen++]=0x48;
	key[keylen++]=0x49;
	key[keylen++]=0x4A;
	key[keylen++]=0x4B;
	key[keylen++]=0x4C;
	key[keylen++]=0x4D;
	key[keylen++]=0x4E;
	key[keylen++]=0x4F;
}
BOOL CAQApplet::AppletSelect(byte* appsel, int& appsellen)
{
	BOOL b=FALSE;
	if(szAppletAIDlen > 0)
	{
		memset(appsel, 0, appsellen);
		appsellen=0;
		appsel[appsellen++]=0x00;
		appsel[appsellen++]=0xA4;
		appsel[appsellen++]=0x04;
		appsel[appsellen++]=0x00;
		memcpy(&appsel[appsellen], &szAppletAID[0], szAppletAIDlen);
		appsellen+=szAppletAIDlen;
		b=TRUE;
	}
	return b;
}
//
BOOL CAQApplet::GetAppletData(byte Appletkind, byte* appletcmd, int& appletcmdlen)
{
	BOOL b=FALSE;
	memset(appletcmd, 0, appletcmdlen);
	appletcmdlen=0;
	appletcmd[appletcmdlen++]=0x00;
	appletcmd[appletcmdlen++]=0xCA;
	appletcmd[appletcmdlen++]=0x00;
	switch(Appletkind)
	{
		//시리얼 번호 정보
	case 0x01:
		{
			appletcmd[appletcmdlen++]=Appletkind;
			appletcmd[appletcmdlen++]=0x14;
			b=TRUE;
		}break;
		//라이선스 카운트 정보
	case 0x02:
		{
			appletcmd[appletcmdlen++]=Appletkind;
			appletcmd[appletcmdlen++]=0x04;
			b=TRUE;
		}break;
		//유효기간 정보
	case 0x03:
		{
			appletcmd[appletcmdlen++]=Appletkind;
			appletcmd[appletcmdlen++]=0x08;
			b=TRUE;
		}break;
		//라이선스 정보
	case 0x04:
		{
			appletcmd[appletcmdlen++]=Appletkind;
			appletcmd[appletcmdlen++]=0x01;
			b=TRUE;
		}break;
	}
	return b;
}
//
int CAQApplet::AppletInfoData(byte Appletkind, byte* appletdata, int appletdatalen)
{
	int len = 0;
	switch(Appletkind)
	{
		//시리얼 번호 정보
	case 0x01:
		{
			if(appletdatalen>=0x14)
			{
				memcpy(&SerialNumber[0], &appletdata[0], 0x14);
				SerialNumberlen=0x14;
				len = SerialNumberlen;
			}
		}break;
		//라이선스 카운트 정보
	case 0x02:
		{
			if(appletdatalen>=0x04)
			{
				memcpy(&LicenseCount[0], &appletdata[0], 0x04);
				LicenseCountlen=0x04;
				len = LicenseCountlen;
			}
		}break;
		//유효기간 정보
	case 0x03:
		{
			if(appletdatalen>=0x08)
			{
				memcpy(&LicenseDate[0], &appletdata[0], 0x08);
				LicenseDatelen=0x08;
				len = LicenseDatelen;
			}
		}break;
		//라이선스 정보
	case 0x04:
		{
			if(appletdatalen>=0x01)
			{
				AppletSeparator=appletdata[0];
				AppletSeparatorlen=0x01;
				len = AppletSeparatorlen;
			}
		}break;
	case 0x10:
		{
			if(SerialNumberlen&&LicenseCountlen&&LicenseDatelen&&AppletSeparatorlen)
			{
				len = SerialNumberlen+LicenseCountlen+LicenseDatelen+AppletSeparatorlen;
			}
		}break;
	}
	return len;
}
//
BOOL CAQApplet::PutAppletData(byte Appletkind, byte* appletcmd, int& appletcmdlen)
{
	BOOL b=FALSE;
	memset(appletcmd, 0, appletcmdlen);
	appletcmdlen=0;
	appletcmd[appletcmdlen++]=0x00;
	appletcmd[appletcmdlen++]=0xDA;
	appletcmd[appletcmdlen++]=Appletkind;
	appletcmd[appletcmdlen++]=0x00;
	switch(Appletkind)
	{
		//시리얼 번호 정보
	case 0x01:
		{
			if(SerialNumberlen==0x14)
			{
				appletcmd[appletcmdlen++]=0x14;
				memcpy(&appletcmd[appletcmdlen], &SerialNumber[0], 0x14);
				appletcmdlen+=0x14;
				b=TRUE;
			}
		}break;
		//라이선스 카운트 정보
	case 0x02:
		{
			if(LicenseCountlen==0x04)
			{
				appletcmd[appletcmdlen++]=0x04;
				memcpy(&appletcmd[appletcmdlen], &LicenseCount[0], 0x04);
				appletcmdlen+=0x04;
				b=TRUE;
			}
		}break;
		//유효기간 정보
	case 0x03:
		{
			if(LicenseDatelen==0x08)
			{
				appletcmd[appletcmdlen++]=0x08;
				memcpy(&appletcmd[appletcmdlen], &LicenseDate[0], 0x08);
				appletcmdlen+=0x08;
				b=TRUE;
			}
		}break;
		//라이선스 정보
	case 0x04:
		{
			if(AppletSeparatorlen)
			{
				appletcmd[appletcmdlen++]=0x01;
				appletcmd[appletcmdlen++]=AppletSeparator;
				b=TRUE;
			}
		}break;
	}
	return b;
}
BOOL CAQApplet::PutAppletDefultData(byte Appletkind, byte* appletcmd, int& appletcmdlen)
{
	BOOL b=FALSE;
	memset(appletcmd, 0, appletcmdlen);
	appletcmdlen=0;
	appletcmd[appletcmdlen++]=0x00;
	appletcmd[appletcmdlen++]=0xDA;
	appletcmd[appletcmdlen++]=Appletkind;
	appletcmd[appletcmdlen++]=0x00;
	switch(Appletkind)
	{
		//시리얼 번호 정보
	case 0x01:
		{
			appletcmd[appletcmdlen++]=0x14;
			byte data[]={0x41, 0x30, 0x41, 0x30, 0x30, 0x31, 0x31, 0x33, 0x30, 0x37, 0x30, 0x33, 0x30, 0x30, 0x32, 0x33, 0x37, 0x35, 0x37, 0x34};
			memcpy(&appletcmd[appletcmdlen], &data[0], 0x14);
			appletcmdlen+=0x14;
			b=TRUE;
		}break;
		//라이선스 카운트 정보
	case 0x02:
		{
			appletcmd[appletcmdlen++]=0x04;
			byte data[]={0x7F, 0xFF, 0xFE, 0x63};
			memcpy(&appletcmd[appletcmdlen], &data[0], 0x04);
			appletcmdlen+=0x04;
			b=TRUE;
		}break;
		//유효기간 정보
	case 0x03:
		{
			appletcmd[appletcmdlen++]=0x08;
			byte data[]={0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
			memcpy(&appletcmd[appletcmdlen], &data[0], 0x08);
			appletcmdlen+=0x08;
			b=TRUE;
		}break;
		//라이선스 정보
	case 0x04:
		{
			appletcmd[appletcmdlen++]=0x01;
			appletcmd[appletcmdlen++]=0x4C;
			b=TRUE;
		}break;
	}
	return b;
}
//
BOOL CAQApplet::AQAppletPinCertification(byte* pin, int& pinlen)
{
	BOOL b= FALSE;
	memset(pin, 0, pinlen);
	pinlen=0;
	pin[pinlen++]=0x00;
	pin[pinlen++]=0x20;
	pin[pinlen++]=0x00;
	pin[pinlen++]=0x00;
	pin[pinlen++]=0x04;
	pin[pinlen++]=0x30;
	pin[pinlen++]=0x30;
	pin[pinlen++]=0x30;
	pin[pinlen++]=0x30;
	b=TRUE;
	return b;
}