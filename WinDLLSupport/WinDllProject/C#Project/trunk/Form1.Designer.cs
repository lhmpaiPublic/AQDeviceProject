using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Runtime.InteropServices;

namespace WindowsFormsApplication1
{
      
   public enum NfcModeType
   {
           NfcModeType_Card = 0x00,
           NfcModeType_P2PWrite = 0x01,
           NfcModeType_P2PServer = 0x02,
           NfcModeType_ReaderA = 0x03,
           NfcModeType_ReaderB = 0x04,
           NfcModeType_None = 0xFF
   };
   public enum NfcJusticeEventMsg
   {
       //NFC Mode 타입
           nfc_open = 0x1001,
           nfc_close = 0x1002,
           nfc_stop = 0x1003,
           nfc_openfail = 0x1004,
           card_mode = 0x2001,
           card_transfer = 0x2002,
           p2p_modeclient = 0x3001,
           firm_start = 0xF001,
           firm_run = 0xF002,
           firm_stop = 0xF003,
           firm_ready = 0xF004
   };
    partial class Form1
    {
        [DllImport("WinDlgDll.dll")]
        public static extern int initAQModule(IntPtr obj, [MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String infofile);

        [DllImport("WinDlgDll.dll")]
        public static extern void AQModuleDestroy();

        [DllImport("WinDlgDll.dll")]
        public static extern void DllWindowPos(int _left, int _top, int cx, int cy, int flag);

        [DllImport("WinDlgDll.dll")]
        public static extern int NFCTagWrite(byte mode, [MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String TagData, int redirect);

        [DllImport("WinDlgDll.dll")]
        public static extern void CallWebPage([MarshalAs(UnmanagedType.LPStr, SizeConst = 128)] String urlpage);

        [DllImport("WinDlgDll.dll")]
        public static extern int PollingStop(int tm);

        [DllImport("user32.dll")]
        public static extern int SendMessage(IntPtr hWnd, uint Msg, int wParam, int lParam);
        public const int U_MSG_AQCOMPONENTEVENT = 0x8014;
        public const int U_MSG_FIRMEVENT = 0x0402;

        /// <summary>
        /// 필수 디자이너 변수입니다.
        /// </summary>
        private System.ComponentModel.IContainer components = null;
        //http://www.google.co.kr 을 쓰고자 하는 Tag로 변경하면 됨
        String Tagstr = "URLBASE,http://www.google.co.kr";

        /// <summary>
        /// 사용 중인 모든 리소스를 정리합니다.
        /// </summary>
        /// <param name="disposing">관리되는 리소스를 삭제해야 하면 true이고, 그렇지 않으면 false입니다.</param>
        protected override void Dispose(bool disposing)
        {
            AQModuleDestroy();
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }
        //NFC 초기화
        //AQ NFC Module를 사용하기 위한 모든 작업을 진행한다
        //모듈 연결에서 부터 내부 프로세서 동작 NFC 동작까지 진행
        public void initNFCAQComponent()
        {
            initAQModule(this.Handle, "");
        }
        //NFC를 끈다
        //시리얼 통신 및 내부 프로세서들이 모두 종료 상태이다
        public void Destroy()
        {
            AQModuleDestroy();
        }
        //카드 모드 세팅 및 Tag를 Write
        //Tagstr 클래스 변수로 선언되어 있으며 뒤 URL 부분만 바꾸어 주면 다른 Tag 처리됨
        public void CardModeWrite()
        {
            int max = 1024;
            int len = Tagstr.Length;
            int ret = NFCTagWrite(0, "FFFFFFFFFFFFFF", 1);
            switch (ret)
            {
                case 1:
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
           
        }
    void NfcEventMessage(IntPtr wParam, IntPtr lParam)
    {
        switch ((NfcJusticeEventMsg)wParam)
	    {
	    case NfcJusticeEventMsg.nfc_open:
		    {
                listBox1.Items.Add("nfc_open");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.nfc_close:
		    {
                listBox1.Items.Add("nfc_close");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.nfc_stop:
		    {
                listBox1.Items.Add("nfc_stop");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.nfc_openfail:
		    {
                listBox1.Items.Add("nfc_openfail");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.card_mode:
		    {
                listBox1.Items.Add("card_mode");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.card_transfer:
		    {
                listBox1.Items.Add("card_transfer");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.p2p_modeclient:
		    {
                listBox1.Items.Add("p2p_modeclient");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.firm_start:
		    {
                listBox1.Items.Add("firm_start");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.firm_run:
		    {
                listBox1.Items.Add("firm_run");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
	    case NfcJusticeEventMsg.firm_stop:
		    {
                listBox1.Items.Add("firm_stop");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
        case NfcJusticeEventMsg.firm_ready:
		    {
                listBox1.Items.Add("firm_ready");
                listBox1.SelectedIndex = listBox1.Items.Count - 1;
		    }break;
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
            this.listBox1 = new System.Windows.Forms.ListBox();
            this.ModeStop = new System.Windows.Forms.Button();
            this.WINHIDE = new System.Windows.Forms.Button();
            this.WINSHOW = new System.Windows.Forms.Button();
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
            // listBox1
            // 
            this.listBox1.FormattingEnabled = true;
            this.listBox1.ItemHeight = 12;
            this.listBox1.Location = new System.Drawing.Point(12, 118);
            this.listBox1.Name = "listBox1";
            this.listBox1.Size = new System.Drawing.Size(520, 148);
            this.listBox1.TabIndex = 3;
            // 
            // ModeStop
            // 
            this.ModeStop.Location = new System.Drawing.Point(282, 14);
            this.ModeStop.Name = "ModeStop";
            this.ModeStop.Size = new System.Drawing.Size(105, 41);
            this.ModeStop.TabIndex = 4;
            this.ModeStop.Text = "ModeStop";
            this.ModeStop.UseVisualStyleBackColor = true;
            this.ModeStop.Click += new System.EventHandler(this.ModeStop_Click);
            // 
            // WINHIDE
            // 
            this.WINHIDE.Location = new System.Drawing.Point(12, 61);
            this.WINHIDE.Name = "WINHIDE";
            this.WINHIDE.Size = new System.Drawing.Size(110, 41);
            this.WINHIDE.TabIndex = 5;
            this.WINHIDE.Text = "WinHide";
            this.WINHIDE.UseVisualStyleBackColor = true;
            this.WINHIDE.Click += new System.EventHandler(this.WINHIDE_Click);
            // 
            // WINSHOW
            // 
            this.WINSHOW.Location = new System.Drawing.Point(156, 61);
            this.WINSHOW.Name = "WINSHOW";
            this.WINSHOW.Size = new System.Drawing.Size(105, 41);
            this.WINSHOW.TabIndex = 6;
            this.WINSHOW.Text = "WinShow";
            this.WINSHOW.UseVisualStyleBackColor = true;
            this.WINSHOW.Click += new System.EventHandler(this.WINSHOW_Click);
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(544, 288);
            this.Controls.Add(this.WINSHOW);
            this.Controls.Add(this.WINHIDE);
            this.Controls.Add(this.ModeStop);
            this.Controls.Add(this.listBox1);
            this.Controls.Add(this.initNfc);
            this.Controls.Add(this.CardMode);
            this.Name = "Form1";
            this.Text = "Form1";
            this.ResumeLayout(false);

        }

        #endregion
        private System.Windows.Forms.Button CardMode;
        private System.Windows.Forms.Button initNfc;
        private System.Windows.Forms.ListBox listBox1;
        private System.Windows.Forms.Button ModeStop;
        private System.Windows.Forms.Button WINHIDE;
        private System.Windows.Forms.Button WINSHOW;
    }
}

