using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace seminar5
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
            labelRezultat.Visible = false;
        }

        private void label1_Click(object sender, EventArgs e)
        {

        }

        private void btnAduna_Click(object sender, EventArgs e)
        {
            string input1 = Nr1.Text;
            string input2 = nr2.Text;

            if (double.TryParse(input1, out double numar1) && double.TryParse(input2, out double numar2))
            {
                double suma = numar1 + numar2;
                labelRezultat.Text= suma.ToString();
                labelRezultat.Visible = true;
               // MessageBox.Show("Rezultatul este: " + suma, "Succes", MessageBoxButtons.OK, MessageBoxIcon.Information);
                Nr1.Clear();
                nr2.Clear();
                Nr1.Focus(); 
               // labelRezultat.Visible = false;




            }
            else
            {
                MessageBox.Show("Eroare!","Actiune nepermisa!", MessageBoxButtons.OK, MessageBoxIcon.Error);
                
            }

                
        }

        private void Nr1_TextChanged(object sender, EventArgs e)
        {

        }
    }
}
