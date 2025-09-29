using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Security.Claims;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Xml.Serialization;

namespace EXAMEN2
{
    public partial class FormPrincipal : Form
    {
        CodDeProduse cp = new CodDeProduse();
        public FormPrincipal()
        {
            InitializeComponent();
            ProduseGridView.KeyDown += ProduseGridView_KeyDown;
            cp.AdaugaUnProdusNou(new Produs
            {
                Cod = 1,
                Denumire="Lapte",
                Pret=10,
                Cantitate=2
            });
            cp.AdaugaUnProdusNou(new Produs
            {
                Cod = 2,
                Denumire = "Oua",
                Pret = 1.2m,
                Cantitate = 20
            });
            cp.AdaugaUnProdusNou(new Produs
            {
                Cod = 3,
                Denumire = "Cola",
                Pret = 13.5m,
                Cantitate = 2
            });
            cp.AdaugaUnProdusNou(new Produs
            {
                Cod = 4,
                Denumire = "Piep de pui",
                Pret = 20m,
                Cantitate = 3
            });

            ProduseGridView.DataSource = cp.Produse;
            AdaugaColoanaButon("sterge", "Sterge", "Ok", 100);
            
            ActualizeazaStatusBar();
            
        }

        private void statusStrip1_ItemClicked(object sender, ToolStripItemClickedEventArgs e)
        {

        }

        private void ActualizeazaStatusBar()
        {
            int nr = cp.CosDeProduseCount();
            decimal valoare = cp.CalculValoareTotala();
           
            toolStripStatusLabelNumarProduse.Text = $"Numar de produse: {nr}";
            toolStripStatusLabelValoareTotala.Text = $"Valoarea totala este de : {valoare} lei";
        }

        private void adaugaButton_Click(object sender, EventArgs e)
        {
            var produsNou= new Produs();
            var adaugaForm=new AdaugaForm(produsNou);
            adaugaForm.ShowDialog();
            if(adaugaForm.DialogResult==DialogResult.OK)
            {
                cp.AdaugaUnProdusNou(produsNou);
                ActualizeazaStatusBar();
                ProduseGridView.DataSource = null;
                ProduseGridView.DataSource = cp.Produse;
            }
        }

        private void AdaugaColoanaButon(string name,string header, string text, int width=100)
        {
            var column = new DataGridViewButtonColumn();
            column.UseColumnTextForButtonValue = true;
            column.HeaderText= header;
            column.Text= text;
            column.Name = name;
            ProduseGridView.Columns.Add(column);
        }

        private void ProduseGridView_CellContentClick(object sender, DataGridViewCellEventArgs e)
        {
            if (ProduseGridView.Columns[e.ColumnIndex].Name=="sterge")
            {
                Produs p = ProduseGridView.Rows[e.RowIndex].DataBoundItem as Produs;
                var confirmare=MessageBox.Show("Stergeti produsul din cos?", "Avertisment", MessageBoxButtons.YesNo, MessageBoxIcon.Exclamation, MessageBoxDefaultButton.Button2);
                if(confirmare==DialogResult.Yes) {
                    cp.StergeUnProdus(p);
                    ProduseGridView.DataSource = null;
                    ProduseGridView.DataSource = cp.Produse;
                }
               

            }
        }

        private void ProduseGridView_KeyDown(object sender, KeyEventArgs e)
        {
            if (e.KeyCode == Keys.Delete)
            {
                Produs p = ProduseGridView.CurrentRow.DataBoundItem as Produs;
                var confirmare = MessageBox.Show("Stergeti produsul din cos?", "Avertisment", MessageBoxButtons.YesNo, MessageBoxIcon.Exclamation, MessageBoxDefaultButton.Button2);
                if (confirmare == DialogResult.Yes)
                {
                    cp.StergeUnProdus(p);
                    ProduseGridView.DataSource = null;
                    ProduseGridView.DataSource = cp.Produse;
                }
            }
        }
    }
}
