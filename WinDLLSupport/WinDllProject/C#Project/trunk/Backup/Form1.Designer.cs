using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Runtime.InteropServices;

namespace WindowsFormsApplication1
{
    //에러 코드
        public enum AQErrorCode
        {
            Any_Ok = 0x00,
            Any_E_NotConnected = 0x01,
            Any_E_CmdParUnknown = 0x02,
            Any_E_Nok = 0x03,
            Any_E_NoPipeAvailable = 0x04,
            Any_E_RegParUnknown = 0x05,
            Any_E_PipeNotOpened = 0x06,
            Any_E_CmdNotSupported = 0x07,
            Any_E_Inhibited = 0x08,
            Any_E_Timeout = 0x09,
            Any_E_RegAccessDenied = 0x0A,
            Any_E_PipeAccessDenied = 0x0B,
            Any_E_CrcError = 0x80,
            Any_E_SamCount = 0x81,
            Any_E_SamExpired = 0x82,
            Any_E_SamLicense = 0x83,
            Any_E_SamInvalid = 0x84,
            Any_E_SamEmpty = 0x85,
            Any_E_SamInvalidLicense = 0x86,
            Any_E_NotNfcOpen = 0xF1,
            Any_E_NotNfc7816Open = 0xF2,
            Any_E_NotSerialPort = 0xF3,
            Any_E_NotLoadLib = 0xF4,
            Any_FWUpdateReady = 0xFA,
            Any_E_FWUpdate = 0xFB,
            Any_E_NotPolling = 0xFC,
            Any_E_NFCParserLoad = 0xFD,
            Any_E_ReqInterface = 0xFE,
            Any_RespTimeout = 0xFF
        };
    //NFC CardMode Event Kind
	public enum AQEventCardKind{
		FieldOn = 0x11,
		CardDeactivated = 0x12,
		CardActivated = 0x13,
		FieldOff = 0x14,
		Transaction = 0x15,
		LicenseError = 0x20
	};
    //NFC Polling Card 타입
     //NFC Polling Card 타입
    public enum AQPollingCardType
     {
            //Card Emulation Mode Setting
            Card_None = 0x00,
            Card_Hostcard = 0x01,
            Card_Swpcard = 0x02,
            Card_Wicard = 0x04
     };
   public enum FirmUpdateEventKind
	{
		//Card Emulation Mode Setting
        FirmUpate_None = 0x00,
        FirmUpate_Start = 0x01,
        FirmUpate_Run = 0x02,
        FirmUpate_Stop = 0x03,
        FirmUpate_BinFileLoad = 0x04,
        FirmUpate_Success = 0x05,
        FirmUpate_FileSizeZero = 0x06,
        FirmUpate_UpdateComplet = 0x07
	};
    partial class Form1
    {
        [DllImport("AQdeviceDll_Logfile.dll")]
        public static extern AQErrorCode AQNFCManager(IntPtr obj);

        private delegate UInt32 CardModeCallback(IntPtr obj, AQEventCardKind cardevent, [MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String data, int len);
        [DllImport("AQdeviceDll_Logfile.dll")]
        private static extern AQErrorCode AQDeviceNFCDataCardWrite([MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String strData, int maxbuflen, CardModeCallback _cardfunc, byte cardtype);

        [DllImport("AQdeviceDll_Logfile.dll")]
        public static extern void AQNFCDestroy();

        [DllImport("user32.dll")]
        public static extern int SendMessage(IntPtr hWnd, uint Msg, int wParam, int lParam);
        public const int U_MSG_CARDEVENT = 0x0401;
        public const int U_MSG_FIRMEVENT = 0x0402;

        [DllImport("AQdeviceDll_Logfile.dll")]
        public static extern void SetFirmwareUpdateMode();

        private delegate UInt32 FirmwareUpdateCallback(IntPtr obj, FirmUpdateEventKind updatekind, [MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String data, int len);
        [DllImport("AQdeviceDll_Logfile.dll")]
        private static extern AQErrorCode SetFirmwareUpdateMode(FirmwareUpdateCallback _firmfunc, [MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String fileName, int len);

        [DllImport("AQdeviceDll_Logfile.dll")]
        public static extern AQErrorCode ModeReset_init();

        [DllImport("AQdeviceDll_Logfile.dll")]
        public static extern AQErrorCode SOFTReset();

        /// <summary>
        /// 필수 디자이너 변수입니다.
        /// </summary>
        private System.ComponentModel.IContainer components = null;
        //http://www.google.co.kr 을 쓰고자 하는 Tag로 변경하면 됨
        String Tagstr = "URLBASE,http://www.google.co.kr";
        private CardModeCallback cardcallback;
        private FirmwareUpdateCallback firmcallback;
        /// <summary>
        /// 사용 중인 모든 리소스를 정리합니다.
        /// </summary>
        /// <param name="disposing">관리되는 리소스를 삭제해야 하면 true이고, 그렇지 않으면 false입니다.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }
        //Card Mode 이벤트 콜백 함수
        //이곳의 스래드는 DLL 안의 스래드로 Main 스래드로 값을 던져서 처리한다
        private UInt32 CardModeCallbackfunc(IntPtr obj, AQEventCardKind cardevent, [MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String data, int len)
        {
            SendMessage(obj, U_MSG_CARDEVENT, (int)cardevent, 0);
            return 0;
        }
        //NFC 초기화
        //AQ NFC Module를 사용하기 위한 모든 작업을 진행한다
        //모듈 연결에서 부터 내부 프로세서 동작 NFC 동작까지 진행
        public void initNFC()
        {
           AQErrorCode ret = AQNFCManager(this.Handle);
           switch(ret)
           {
               case AQErrorCode.Any_Ok:
                   {
                       listBox1.Items.Add("Nfc ok");
                       listBox1.SelectedIndex = listBox1.Items.Count - 1;
                   } break;
               case AQErrorCode.Any_E_NotNfcOpen:
                   {

                   } break;
               case AQErrorCode.Any_E_NotSerialPort:
                   {

                   } break;
               case AQErrorCode.Any_FWUpdateReady:
                   {

                   } break;
               case AQErrorCode.Any_E_NotLoadLib:
                   {

                   } break;
           }
        }
        //NFC를 끈다
        //시리얼 통신 및 내부 프로세서들이 모두 종료 상태이다
        public void Destroy()
        {
            AQNFCDestroy();
        }
        //카드 모드 세팅 및 Tag를 Write
        //Tagstr 클래스 변수로 선언되어 있으며 뒤 URL 부분만 바꾸어 주면 다른 Tag 처리됨
        public void CardModeWrite()
        {
            int max = 1024;
            int len = Tagstr.Length;
            AQErrorCode ret = AQDeviceNFCDataCardWrite(Tagstr, max, cardcallback, (byte)AQPollingCardType.Card_Hostcard);
            switch (ret)
            {
                case AQErrorCode.Any_Ok:
                    {
                        listBox1.Items.Add("Card Mode Write ok");
                        listBox1.SelectedIndex = listBox1.Items.Count - 1;
                    } break;
            }
        }
        //프로그램이 처음 실행할 때 들어옴
        //이곳에서 1번만 초기화가 필요한 부분을 처리
        public void initform()
        {
            cardcallback = new CardModeCallback(CardModeCallbackfunc);
            firmcallback = new FirmwareUpdateCallback(FirmwareUpdateCallbackfunc);
        }
        //카드 모드 이벤트 처리 함수
        private void CardEventFunc(int wparam)
        {
            AQEventCardKind kind = (AQEventCardKind)wparam;
            switch(kind)
           {
               case AQEventCardKind.FieldOn:
                   {
                       listBox1.Items.Add("RF File On");
                       listBox1.SelectedIndex = listBox1.Items.Count - 1;
                   } break;
               case AQEventCardKind.FieldOff:
                   {
                       listBox1.Items.Add("RF File Off");
                       listBox1.SelectedIndex = listBox1.Items.Count - 1;
                   } break;
               case AQEventCardKind.Transaction:
                   {
                       //폰에서 NFC Tag를 읽기 성공한 상태
                       listBox1.Items.Add("Get Write");
                       listBox1.SelectedIndex = listBox1.Items.Count - 1;
                   } break;
               case AQEventCardKind.LicenseError:
                   {
                       listBox1.Items.Add("License Error");
                       listBox1.SelectedIndex = listBox1.Items.Count - 1;
                   } break;
           }
        }
        //펌웨어 처리 콜백함수(스래드가 DLL 안에 있어서 Main 스래드로 값을 던저서 처리)
        private UInt32 FirmwareUpdateCallbackfunc(IntPtr obj, FirmUpdateEventKind updatekind, [MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String data, int len)
        {
            SendMessage(obj, U_MSG_FIRMEVENT, (int)updatekind, 0);
            return 0;
        }
        //펌웨어 업데이트 진행을 위한 세팅 함수(firmupdate 클릭 시 들어옴)
        private void FimwareUpdate()
        {
            //펌웨어 update 파일 이름
            String firmFile = "uart_int.v0.59.1758.bin";
            AQErrorCode ret = SetFirmwareUpdateMode(firmcallback, firmFile, firmFile.Length);
            switch (ret)
            {
                case AQErrorCode.Any_Ok:
                    {
                        listBox1.Items.Add("firmware update set ok");
                        listBox1.SelectedIndex = listBox1.Items.Count - 1;
                    } break;
            }
        }
        //펌웨어 업데이트 진행 이벤트 값을 메시지 처리 함수
        private void FirmwareEventFunc(int wparam)
        {
            FirmUpdateEventKind kind = (FirmUpdateEventKind)wparam;
            switch (kind)
            {
                case FirmUpdateEventKind.FirmUpate_Start:
                    {
                        listBox1.Items.Add("Update Start");
                        listBox1.SelectedIndex = listBox1.Items.Count-1;
                    } break;
                case FirmUpdateEventKind.FirmUpate_Run:
                    {
                        //255byte 씩 업데이트 하므로 업데이트 완료까지 계속 발생
                        listBox1.Items.Add("Update Run");
                        listBox1.SelectedIndex = listBox1.Items.Count - 1;
                    } break;
                case FirmUpdateEventKind.FirmUpate_Stop:
                    {
                        listBox1.Items.Add("Update Stop");
                        listBox1.SelectedIndex = listBox1.Items.Count - 1;
                    } break;
                case FirmUpdateEventKind.FirmUpate_BinFileLoad:
                    {
                        listBox1.Items.Add("File Not Find");
                        listBox1.SelectedIndex = listBox1.Items.Count - 1;
                    } break;
                case FirmUpdateEventKind.FirmUpate_Success:
                    {
                        listBox1.Items.Add("Update Success");
                        listBox1.SelectedIndex = listBox1.Items.Count - 1;
                    } break;
                 case FirmUpdateEventKind.FirmUpate_UpdateComplet:
                    {
                        listBox1.Items.Add("Update Complet");
                        listBox1.SelectedIndex = listBox1.Items.Count - 1;
                        //펌웨어 업데이트 후 NFC를 Reset 초기화 한다
                       AQErrorCode errcheck = ModeReset_init();
                        switch(errcheck)
                        {
                            case AQErrorCode.Any_Ok:
                                {
                                    listBox1.Items.Add("Nfc ok");
                                    listBox1.SelectedIndex = listBox1.Items.Count - 1;
                                } break;
                        }
                    } break;
            }
        }
        #region Windows Form 디자이너에서 생성한 코드

        /// <summary>
        /// 디자이너 지원에 필요한 메서드입니다.
        /// 이 메서드의 내용을 코드 편집기로 수정하지 마십시오.
        /// </summary>
        private void InitializeComponent()
        {
            this.CardMode = new System.Windows.Forms.Button();
            this.initNfc = new System.Windows.Forms.Button();
            this.NfcDestroy = new System.Windows.Forms.Button();
            this.listBox1 = new System.Windows.Forms.ListBox();
            this.firmupdate = new System.Windows.Forms.Button();
            this.SuspendLayout();
            // 
            // CardMode
            // 
            this.CardMode.Location = new System.Drawing.Point(156, 12);
            this.CardMode.Name = "CardMode";
            this.CardMode.Size = new System.Drawing.Size(105, 43);
            this.CardMode.TabIndex = 0;
            this.CardMode.Text = "CardMode";
            this.CardMode.UseVisualStyleBackColor = true;
            this.CardMode.Click += new System.EventHandler(this.CardMode_Click);
            // 
            // initNfc
            // 
            this.initNfc.Location = new System.Drawing.Point(12, 12);
            this.initNfc.Name = "initNfc";
            this.initNfc.Size = new System.Drawing.Size(110, 43);
            this.initNfc.TabIndex = 1;
            this.initNfc.Text = "initNfc";
            this.initNfc.UseVisualStyleBackColor = true;
            this.initNfc.Click += new System.EventHandler(this.initNfc_Click);
            // 
            // NfcDestroy
            // 
            this.NfcDestroy.Location = new System.Drawing.Point(12, 61);
            this.NfcDestroy.Name = "NfcDestroy";
            this.NfcDestroy.Size = new System.Drawing.Size(110, 41);
            this.NfcDestroy.TabIndex = 2;
            this.NfcDestroy.Text = "NfcDestroy";
            this.NfcDestroy.UseVisualStyleBackColor = true;
            this.NfcDestroy.Click += new System.EventHandler(this.NfcDestroy_Click);
            // 
            // listBox1
            // 
            this.listBox1.FormattingEnabled = true;
            this.listBox1.ItemHeight = 12;
            this.listBox1.Location = new System.Drawing.Point(12, 118);
            this.listBox1.Name = "listBox1";
            this.listBox1.Size = new System.Drawing.Size(268, 148);
            this.listBox1.TabIndex = 3;
            // 
            // firmupdate
            // 
            this.firmupdate.Location = new System.Drawing.Point(156, 61);
            this.firmupdate.Name = "firmupdate";
            this.firmupdate.Size = new System.Drawing.Size(105, 41);
            this.firmupdate.TabIndex = 4;
            this.firmupdate.Text = "firmwareupdate";
            this.firmupdate.UseVisualStyleBackColor = true;
            this.firmupdate.Click += new System.EventHandler(this.firmupdate_Click);
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(292, 266);
            this.Controls.Add(this.firmupdate);
            this.Controls.Add(this.listBox1);
            this.Controls.Add(this.NfcDestroy);
            this.Controls.Add(this.initNfc);
            this.Controls.Add(this.CardMode);
            this.Name = "Form1";
            this.Text = "Form1";
            this.ResumeLayout(false);

        }

        #endregion
        private System.Windows.Forms.Button CardMode;
        private System.Windows.Forms.Button initNfc;
        private System.Windows.Forms.Button NfcDestroy;
        private System.Windows.Forms.ListBox listBox1;
        private System.Windows.Forms.Button firmupdate;
    }
}

