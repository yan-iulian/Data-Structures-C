using System;
using System.Collections.Generic;
using System.Drawing.Design;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace EXAMEN1
{
    public class Main
    {
        

        [STAThread]
        static void main()
        {
            CosDeProduse cosDeProduse = new CosDeProduse();
            cosDeProduse.AdaugaUnNouProdus(FakeDataBaseProduse.listaProduse[0]);
            cosDeProduse.AdaugaUnNouProdus(FakeDataBaseProduse.listaProduse[1]);
            cosDeProduse.AdaugaUnNouProdus(FakeDataBaseProduse.listaProduse[2]);

           Application.Run(new Form1(cosDeProduse));
        }
    }
}
