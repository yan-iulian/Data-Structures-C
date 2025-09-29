using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace EXAMEN1
{
    public  class Produs :  IComparable<Produs>  , INotifyPropertyChanged           
    {
        public int Cod
        {
            get { return this.Cod; }

            set
            {
                if(Cod!= value)
                {
                        this.Cod = value;
                    OnPropertyChanged(nameof(Cod));
                }
            }
        }
        public string Denumire
        {
            get { return this.Denumire; }
            set
            {

                if (this.Denumire != value)
                {
                    this.Denumire = value;
                    OnPropertyChanged(nameof(Denumire));
                };
            }
        }
        public decimal Pret { get
            { return this.Pret; }
            set
            {
                if (this.Pret != value)
                {
                    this.Pret = value;
                    OnPropertyChanged(nameof(Pret));
                };
            }
        }
        public int Cantitate
        {
            get
            {
                return this.Cantitate;
            }
            set
            {
                this.Cantitate = value;
                OnPropertyChanged(nameof(Cantitate));
            }
        }

        public Produs()
        {
            
        }
        public Produs(int cod,string denumire, decimal pret, int cantitate)
        {
            Cod = cod;
            Denumire = denumire;
            Pret = pret;
            Cantitate=cantitate;
        }

        public event PropertyChangedEventHandler PropertyChanged;

        public int CompareTo(Produs other)
        {
            if(this==null) return -1;
            else return this.Denumire.CompareTo(other.Denumire);
        }

        protected void OnPropertyChanged(string propertyName)
        {
            PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(propertyName));
        }

    }
}
