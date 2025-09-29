using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace subiect_test_PAW
{
    [Serializable]
    public  class Doctor : IComparable<Doctor>
    {
        public int Id { get; set; }

        public string Name { get; set; }

        public float salary { get; set; }

        public Doctor() { }
        
        public Doctor (int id, string name, float salary)
        {
            this.Id = id;
            this.Name = name;
            this.salary = salary;
        }

        public int CompareTo(Doctor other)
        {
            if (this.salary > other.salary)
                return 1;
            else return -1;
        }

    }


}
