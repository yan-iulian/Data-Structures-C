using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Runtime.Serialization.Formatters.Binary;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace subiect_test_PAW
{
    public partial class paginaPrincipalaForm : Form
    {
        public paginaPrincipalaForm()
        {
            InitializeComponent();
            doctorsGridView.AutoGenerateColumns = true;

            List<Doctor> tempList = FakeDataBaseDoctors.doctors.ToList();
            tempList.Sort(); // folosește IComparable<Doctor> implementat în Doctor
            FakeDataBaseDoctors.doctors = new BindingList<Doctor>(tempList);

            doctorsGridView.DataSource = FakeDataBaseDoctors.doctors;
            addButtonColumn("Editeaza", "->", "editare");
            addButtonColumn("Sterge", "##", "sterge");
        }

        private void dataGridView1_CellContentClick(object sender, DataGridViewCellEventArgs e)
        {
            if (doctorsGridView.Columns[e.ColumnIndex].Name=="editare")
            {
                var doctor =(Doctor) doctorsGridView.Rows[e.RowIndex].DataBoundItem;
                var editeazaForm=new EditeazaForm(doctor);
                editeazaForm.ShowDialog();
                List<Doctor> tempList = FakeDataBaseDoctors.doctors.ToList();
                tempList.Sort(); // folosește IComparable<Doctor> implementat în Doctor
                FakeDataBaseDoctors.doctors = new BindingList<Doctor>(tempList);
                doctorsGridView.DataSource = null;
                doctorsGridView.DataSource = FakeDataBaseDoctors.doctors;
            }
            if (doctorsGridView.Columns[e.ColumnIndex].Name=="sterge")
            {
                var result=MessageBox.Show("Sunteti sigur ca vreti sa stergeti doctorul?", "Atentie!", MessageBoxButtons.YesNo, MessageBoxIcon.Warning);
                if (result==DialogResult.Yes)
                {
                    var doctor = doctorsGridView.Rows[e.RowIndex].DataBoundItem as Doctor;
                    FakeDataBaseDoctors.doctors.Remove(doctor);
                    List<Doctor> tempList = FakeDataBaseDoctors.doctors.ToList();
                    tempList.Sort(); // folosește IComparable<Doctor> implementat în Doctor
                    FakeDataBaseDoctors.doctors = new BindingList<Doctor>(tempList);
                    doctorsGridView.DataSource = null;
                    doctorsGridView.DataSource = FakeDataBaseDoctors.doctors;

                }
                else
                {
                    MessageBox.Show("Nu s a sters nimic!", "Mesaj!");
                }
            }

        }

        private void closeButton_Click(object sender, EventArgs e)
        {
            Application.Exit();
        }

        private void addButton_Click(object sender, EventArgs e)
        {
            var addForm=new AddNewDoctorForm();
            addForm.ShowDialog();
            List<Doctor> tempList = FakeDataBaseDoctors.doctors.ToList();
            tempList.Sort();
            FakeDataBaseDoctors.doctors = new BindingList<Doctor>(tempList);
            doctorsGridView.DataSource = null;
            doctorsGridView.DataSource = FakeDataBaseDoctors.doctors;
        }


        private void addButtonColumn(string header,string text, string name, int width = 100)
        {
            var column = new DataGridViewButtonColumn();
            column.HeaderText = header;
            column.Text = text;
            column.Name = name;
            column.UseColumnTextForButtonValue = true;
            doctorsGridView.Columns.Add(column);
        }

        private void deserializareToolStripMenuItem_Click(object sender, EventArgs e)
        {
            var bf = new BinaryFormatter();
            using (var text = new FileStream("Doctori.dat", FileMode.Open))
            {
                FakeDataBaseDoctors.doctors = (BindingList<Doctor>)bf.Deserialize(text);
            }
        }

        private void serializzareToolStripMenuItem_Click(object sender, EventArgs e)
        {
            var bf = new BinaryFormatter();
            using (var text = new FileStream("Doctori.dat", FileMode.OpenOrCreate))
            {
                bf.Serialize(text, FakeDataBaseDoctors.doctors);
            }
        }
    }
}
