// AQConsole.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include <stdio.h>
#include <Windows.h>
#include "AQDevice/DeviceCmd.h"
DWORD  __stdcall  ReaderEventMessage(LPVOID lpThreadParameter, AQEventReaderKind readkind, byte* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case TargetDiscovered:
		{
			printf("Card Detect\n");
			ReaderModeDiscovered targettype = (ReaderModeDiscovered)eventdata[0];
			switch(targettype)
			{
			case TypeA:
				{
				}break;
			case MifareEtcTag:
				{
				}break;
			case Mifare1k4k:
				{

				}break;
			case TypeB:
				{

				}break;
			case Felica:
				{

				}break;
			case Iso15693:
				{

				}break;
			}
		}break;
	case TargetEventLost:
		{
			printf("Card Lost\n");
		}break;
	}
	return 0;
}
DWORD  __stdcall  P2pEventMessage(LPVOID lpThreadParameter, AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen)
{
	switch(p2pkind)
	{
	case NfcActivated:
		{
			printf("NfcActivated\n");
		}break;
	case NfcDeactivated:
		{
			printf("NfcDeactivated\n");
		}break;
	case NfcReciveData:
		{
			printf("P2p Data Recive\n");
		}break;
	case NfcNppData:
		{
			printf("NfcNppData Mode\n");
		}break;
	case Llcp_Activated:
		{
			printf("P2p Card Detect\n");
		}break;
	case Llcp_DeActivated:
		{
			printf("P2p Card Lost\n");
		}break;
	}
	return 0;
}
DWORD  __stdcall CardEventMessage(LPVOID lpThreadParameter, AQEventCardKind cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case FieldOn:
		{
			printf("Card Detect\n");
		}break;
	case CardDeactivated:
		{
			printf("CardDeactivated");
		}break;
	case CardActivated:
		{
			printf("CardActivated\n");
		}break;
	case FieldOff:
		{
			printf("Card Lost\n");
		}break;
	case Transaction:
		{
			printf("Card data Transfer Complet\n");
		}break;
	}
	return 0;
}
#define PollingStartType 2
#define ReaderModeType   0
int main(int argc, char* argv[])
{
	AQErrorCode err = initAQNFC("COM3");
	switch(err)
	{
	case Any_Ok:
		{
			printf("NFC Ok\n");
			switch(PollingStartType)
			{
				//card mode
			case 0:
				{
					//Call back Function Setting
					if(SetNFCCardMode((CARDEVENTFUNC_ROUTINE)CardEventMessage)==Any_Ok)
					{
						printf("Card Mode Start Ok\n");
					}
				}
				break;
				//p2p mode
			case 1:
				{
					//Call back Function Setting
					if(SetNFCP2PMode((P2PEVENTFUNC_ROUTINE)P2pEventMessage)==Any_Ok)
					{
						printf("P2p Mode Start Ok\n");
					}
				}
				break;
			case 2:
				{
					//Call back Function Setting
					AQPollingReaderType ReaderType;
					switch(ReaderModeType)
					{
					case 0: ReaderType = Reader_TypeA;
						break;
					case 1: ReaderType = Reader_TypeB;
						break;
					case 2: ReaderType = Reader_Felica212;
						break;
					case 3: ReaderType = Reader_Felica424;
						break;
					case 4: ReaderType = Reader_Iso15693;
						break;
					}
					if(SetNFCReaderMode((READEREVENTFUNC_ROUTINE)ReaderEventMessage, ReaderType)==Any_Ok)
					{
						printf("Reader Mode Start Ok\n");
					}
				}
				break;
			}
		}
		break;
	case Any_E_NotNfcOpen:
		{
			printf("NFC Open Error\n");
		}
		break;
	case Any_E_NotSerialPort:
		{
			printf("Serial Potr Error\n");
		}
		break;
	}

	char versionbuff[20];
	int versionlen = 20;
	err = AQDeviceVersion((byte*)&versionbuff[0], versionlen);
	printf("version:%s\n",versionbuff);
	getchar();
	AQCmd_Release();
	return 0;
}

