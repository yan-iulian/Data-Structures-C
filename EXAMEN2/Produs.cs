using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace EXAMEN2
{
    public class Produs : IComparable<Produs>
    {
        private int cod;
        private string denumire;
        private decimal pret;
        private int cantitate;
        public int Cod
        {
            get { return cod; }
            set { cod = value; }


        }
        public string Denumire
        {
            get { return denumire; }
            set { denumire = value; }
        }


        public decimal Pret
        {
            get { return pret; }
            set { pret = value; }
                                    
        }

        public int Cantitate
        {
            get { return cantitate; }
            set { cantitate = value; }
        }

        public int CompareTo(Produs other)
        {
            if(this == other) return 0;
            else return this.denumire.CompareTo(other.denumire);
        }

        public event EventHandler ModificareProdus;
        public Produs()
        {
            
        }
        public Produs(int cod, string denumire, decimal pret, int cantitate = 1)
        {
            this.cod = cod;
            this.denumire = denumire;
            this.pret = pret;
            this.cantitate = cantitate;
        }

        public override string ToString()
        {
            return $"{this.Denumire},{this.Pret} lei";
        }

    }
}
