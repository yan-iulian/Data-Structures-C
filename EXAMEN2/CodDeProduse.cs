using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace EXAMEN2
{
    public class CodDeProduse
    {
        private List<Produs> produse=new List<Produs>();

        public List<Produs> Produse
        {
            get { return produse; }
            set { produse = value; }
        }

        public CodDeProduse()
        {
            
        }

        public int CosDeProduseCount()
        {
            int count = 0;
            foreach (var produs in produse)
                count += produs.Cantitate;
            return count;
           
        }

        public void AdaugaUnProdusNou(Produs nou)
        {
            produse.Add(nou);
        }

        public void StergeUnProdus(Produs sters)
        {
            produse.Remove(sters);
        }

        public Produs this[int index]
        {
            get {return produse[index]; }
            set { produse[index] = value; }
        }

        public decimal CalculValoareTotala()
        {
            return produse.Sum(p => p.Cantitate * p.Pret);
        }

        

    }
}
