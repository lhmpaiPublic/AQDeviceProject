
// AQDeviceDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"

namespace TMFlagH
{
	enum Enum{
		TMFH_0 = 0x0000,
		TMFH_1 = 0x0001,
		TMFH_2 = 0x0002,
		TMFH_3 = 0x0003,
		TMFH_4 = 0x0004,
		TMFH_5 = 0x0005,
		TMFH_6 = 0x0006,
		TMFH_7 = 0x0007,
		TMFH_8 = 0x0008,
		TMFH_9 = 0x0009,
		TMFH_21 = 0x0021
	};
}
namespace TMFlagL
{
	enum Enum{
		TMFL_0 = 0x0000,
		TMFL_1 = 0x0001,
		TMFL_2 = 0x0002,
		TMFL_3 = 0x0003,
		TMFL_4 = 0x0004,
		TMFL_5 = 0x0005,
		TMFL_6 = 0x0006,
		TMFL_7 = 0x0007,
		TMFL_8 = 0x0008,
		TMFL_9 = 0x0009
	};
}
// CAQDeviceDlg 대화 상자
class CAQDeviceDlg : public CDialog
{
	//스크롤 크기 계산용
	int strSettingLength;
	CString strMaxData;
// 생성입니다.
public:
	CAQDeviceDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AQDEVICE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

//AQ Device 객체
	CDeviceCmd* AQDevice;
	//Polling start type


	//=======================================================//
	//			콜백 함수 정의
	//======================================================//
	//리더모드 콜백
	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	//P2P 모드 콜백
	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	//Card 모드 콜백
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	//Firmware Update 모드 콜백
	static DWORD WINAPI FirmwareUpdateEventFunc(LPVOID lpThreadParameter, FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
	//클래스 함수 호출
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  FirmwareUpdateEventMessage(FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
	CComboBox m_PollingType;
	CComboBox m_PollingReaderKind;
	CListBox m_DataPrint;
	//디버그 출력
	void  DebugWrite(CString data);
	afx_msg void OnBnClickedButPollingstart();
	afx_msg void OnBnClickedButPollingstop();
	afx_msg void OnBnClickedButNdefdatawrite();
	afx_msg void OnBnClickedButSamcount();
	afx_msg void OnBnClickedButAqsamauth();
	CComboBox m_getParametervalue;
	afx_msg void OnBnClickedButGetparameter();
	afx_msg void OnBnClickedButFirmwareupdate();
	//이벤트에 대한 처리 메시지 함수
	afx_msg LRESULT OnIpcAtomMessage(WPARAM wParam, LPARAM lParam);

	//
	void SetListBoxHorizonalScroll();
	//
	void  TransferMessage(CString dat, TMFlagL::Enum Wparaml=TMFlagL::TMFL_0, TMFlagH::Enum Wparamh=TMFlagH::TMFH_0);
	void  TransferMessage(void* dat, int len, TMFlagL::Enum Wparaml=TMFlagL::TMFL_0, TMFlagH::Enum Wparamh=TMFlagH::TMFH_0);
};
