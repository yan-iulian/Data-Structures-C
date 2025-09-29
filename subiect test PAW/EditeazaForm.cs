using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace subiect_test_PAW
{
    public partial class EditeazaForm : Form
    {
        private Doctor _doctor;

        public EditeazaForm(Doctor doctor)
        {
            InitializeComponent();
            _doctor = doctor;

            idNumeric.Value = doctor.Id;
            nameTextBox.Text = doctor.Name;
            salaryNumeric.Value =(decimal) doctor.salary;

        }


        private void closeButton_Click(object sender, EventArgs e)
        {
            Close();
        }

        private void saveButton_Click(object sender, EventArgs e)
        {
            var doctor = new Doctor();
            _doctor.Id = (int)idNumeric.Value;
            _doctor.Name = nameTextBox.Text;
            _doctor.salary = (float)salaryNumeric.Value;

            this.DialogResult = DialogResult.OK;
            MessageBox.Show("S-a editat cu succes!","Mesaj",MessageBoxButtons.OK, MessageBoxIcon.Information);
            Close();
        }

    }
}
