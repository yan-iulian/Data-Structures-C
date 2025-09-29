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
    public partial class AddNewDoctorForm : Form
    {
        public AddNewDoctorForm()
        {
            InitializeComponent();
        }

        private void closeButton_Click(object sender, EventArgs e)
        {
            Close();
        }

        private void saveButton_Click(object sender, EventArgs e)
        {
            var doctor = new Doctor();
            doctor.Id = (int)idNumeric.Value;
            doctor.Name=nameTextBox.Text;
            doctor.salary=(float)salaryNumeric.Value;
            
            FakeDataBaseDoctors.doctors.Add(doctor);
            MessageBox.Show("S-a adaugat cu succces un nou doctor!","MESAJ",MessageBoxButtons.OK, MessageBoxIcon.Information);
            Close();
        }

        private void AddNewDoctorForm_Load(object sender, EventArgs e)
        {

        }
    }
}
