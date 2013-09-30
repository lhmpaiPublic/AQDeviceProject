
#include "stdAfx.h"
#include "TmoneyApplet.h"
byte CTMoneyApplet::szAppletAID[0x08]={0x07, 0xD4, 0x10, 0x00, 0x00, 0x03, 0x00, 0x01};
byte CTMoneyApplet::szFID[0x03]={0x02, 0x00, 0x04};
//--------------------------------------------------------------
//|
//|持失切
//|
//---------------------------------------------------------------
CTMoneyApplet::CTMoneyApplet(void)
{
}
//--------------------------------------------------------------
//|
//|社瑚切
//|
//---------------------------------------------------------------
CTMoneyApplet::~CTMoneyApplet(void)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CTMoneyApplet::initTMoneyApplet()
{
	BOOL b=FALSE;
	
	return b;
}
BOOL CTMoneyApplet::AppletSelect(byte* appsel, int& appsellen)
{
	BOOL b=FALSE;
	if(szAppletAID[0] > 0)
	{
		memset(appsel, 0, appsellen);
		appsellen=0;
		appsel[appsellen++]=0x00;
		appsel[appsellen++]=0xA4;
		appsel[appsellen++]=0x04;
		appsel[appsellen++]=0x00;
		memcpy(&appsel[appsellen], &szAppletAID[0], 0x08);
		appsellen+=0x08;
		b=TRUE;
	}
	return b;
}
BOOL CTMoneyApplet::FidSelect(byte* fid, int& fidlen)
{
	BOOL b=FALSE;
	if(szFID[0] > 0)
	{
		memset(fid, 0, fidlen);
		fidlen=0;
		fid[fidlen++]=0x00;
		fid[fidlen++]=0xA4;
		fid[fidlen++]=0x00;
		fid[fidlen++]=0x00;
		memcpy(&fid[fidlen], &szFID[0], 0x03);
		fidlen+=0x03;
		b=TRUE;
	}
	return b;
}
//
BOOL CTMoneyApplet::ReadRecord(byte select, byte* record, int& recordlen)
{
	BOOL b=FALSE;
	if(select > 0)
	{
		memset(record, 0, recordlen);
		recordlen=0;
		record[recordlen++]=0x00;
		record[recordlen++]=0xB2;
		record[recordlen++]=select;
		record[recordlen++]=0x24;
		record[recordlen++]=0x2E;
		b=TRUE;
	}
	return b;
}
//
BOOL CTMoneyApplet::ReadBalance(byte* record, int& recordlen)
{
	BOOL b=FALSE;
	memset(record, 0, recordlen);
	recordlen=0;
	record[recordlen++]=0x90;
	record[recordlen++]=0x4C;
	record[recordlen++]=0x00;
	record[recordlen++]=0x00;
	record[recordlen++]=0x04;
	b=TRUE;
	return b;
}