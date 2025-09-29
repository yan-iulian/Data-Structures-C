using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace subiect_test_PAW
{
    public static class FakeDataBaseDoctors
    {

        public static BindingList<Doctor> doctors = new BindingList<Doctor>()
        {
            new Doctor()
            {
                Id=1,
                Name="Costel",
                salary=2000
            },
            new Doctor()
            {
                Id=2,
                Name="Ionel",
                salary=2500
            },
            new Doctor()
            {
                Id=3,
                Name="Marin",
                salary=3000
            }
        };
    }
}
