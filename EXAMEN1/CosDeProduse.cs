using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace EXAMEN1
{
    public class CosDeProduse
    {
        public List<Produs> cosDeProduse {  get; set; }

        
        public int sizeOfLista() {
            return cosDeProduse.Count;
        }

        public Produs this[int index]
        {
            get { return this.cosDeProduse[index]; }
            set
            {
                this.cosDeProduse[index]= value;
            }
        }

        public decimal ValoareTotala()
        {
            return cosDeProduse.Sum(p=>p.Cantitate*p.Pret);
        }

        public List<Produs> AdaugaUnNouProdus(Produs produs)
        {
             this.cosDeProduse.Add(produs);
            return this.cosDeProduse;
        }

        public List<Produs> StergeUnProdus(Produs p)
        {
            for (int i = 0; i < cosDeProduse.Count; i++)
            {
                if (cosDeProduse[i] == p)
                {
                    cosDeProduse.RemoveAt(i);
                    return this.cosDeProduse;

                }
            }
            return this.cosDeProduse;

        }

        public CosDeProduse()
        {
            
        }



    }
}
