using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace EXAMEN1
{
    public static class FakeDataBaseProduse
    {
        public static List<Produs> listaProduse = new List<Produs>
        {
            new Produs(1, "Lapte", 7.5m, 10),
            new Produs(2, "Paine", 3.2m, 20),
            new Produs(3, "Unt", 9.8m, 5),
            new Produs(4, "Oua", 12.0m, 30),
            new Produs(5, "Zahar", 6.0m, 8),
            new Produs(6, "Cafea", 25.5m, 15),
            new Produs(7, "Ciocolata", 4.5m, 12),
            new Produs(8, "Apa plata", 2.0m, 50),
            new Produs(9, "Suc portocale", 8.0m, 6),
            new Produs(10, "Branza", 15.0m, 4)
        };
    }
}
