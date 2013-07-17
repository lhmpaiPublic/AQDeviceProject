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
            initNFC();

        }

        private void NfcDestroy_Click(object sender, EventArgs e)
        {
            Destroy();
        }

        private void CardMode_Click(object sender, EventArgs e)
        {
            CardModeWrite();
        }
        protected override void WndProc(ref Message m)
        {
            base.WndProc(ref m);
            if (m.Msg == U_MSG_CARDEVENT)
            {
                CardEventFunc((int)m.WParam);
            }
            else if(m.Msg == U_MSG_FIRMEVENT)
            {
                FirmwareEventFunc((int)m.WParam);
            }
        }

        private void firmupdate_Click(object sender, EventArgs e)
        {
            FimwareUpdate();
        }
    }
}
