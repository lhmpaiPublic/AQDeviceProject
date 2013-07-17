using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Windows.Forms;

namespace WindowsFormsApplication1
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
            initform();
        }

        private void initNfc_Click(object sender, EventArgs e)
        {
            initNFCAQComponent();

        }

        private void CardMode_Click(object sender, EventArgs e)
        {
            CardModeWrite();
        }
        protected override void WndProc(ref Message m)
        {
            base.WndProc(ref m);
            if (m.Msg == U_MSG_AQCOMPONENTEVENT)
            {
                NfcEventMessage(m.WParam, m.LParam);
            }
            else if(m.Msg == U_MSG_FIRMEVENT)
            {
          
            }
        }

        private void ModeStop_Click(object sender, EventArgs e)
        {
            PollingStop(0);
        }

        private void WINHIDE_Click(object sender, EventArgs e)
        {
            DllWindowPos(0,0,0,0,0);
        }

        private void WINSHOW_Click(object sender, EventArgs e)
        {
            DllWindowPos(0, 300, 1070, 1010, 5);
        }
      }
}
