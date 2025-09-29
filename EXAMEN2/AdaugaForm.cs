using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace EXAMEN2
{
    public partial class AdaugaForm : Form
    {
        private Produs _p;
        
        public AdaugaForm(Produs p)
        {
            InitializeComponent();

            
            comboBox1.DataSource = FakeDataBaseProduse.magazinProduse;
            _p = p;
            
        }

        private void comboBox1_SelectedIndexChanged(object sender, EventArgs e)
        {

        }

        private void AdaugaForm_Load(object sender, EventArgs e)
        {

        }

        private void saveButton_Click(object sender, EventArgs e)
        {
            Produs selectat = comboBox1.SelectedItem as Produs;
            _p.Cod=selectat.Cod;
            _p.Denumire = selectat.Denumire;
            _p.Pret=selectat.Pret;
            _p.Cantitate =(int) numericCantitate.Value;
            this.DialogResult= DialogResult.OK;
            this.Close();
        }
    }
}
