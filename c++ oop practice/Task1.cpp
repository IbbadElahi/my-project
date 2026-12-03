#include <iostream>
#include <string>
using namespace std;
class Employee{
	private:
	string employeename;
	int employeeid;
	int employeeage;
	double salary;
	public:
		void inputdata(){
			cout<<"Enter Employee Name:";
			cin>>employeename;
			cout<<"Enter Employee id:";
			cin>>employeeid;
			cout<<"Enter Employee age:";
			cin>>employeeage;
			cout<<"Enter Employee Salary:";
			cin>>salary;
		}
		double calculatebonus(){
			return salary*0.10;
		}
		void displaydetails(){
			double bonus = calculatebonus();
        double finalSalary = salary + bonus;
			double finalsalary = salary + bonus;
			cout<<"==Employee Information=="<<endl;
			cout<<"Name :"<<employeename<<endl;
			cout<<"Id :"<<employeeid<<endl;
			cout<<"Age :"<<employeeage<<endl;
			cout<<"Salary :"<<salary<<endl;
			cout<<"Bonus :"<<bonus<<endl;
			cout<<"Final salary :"<<finalsalary<<endl;
		}
		
};
int main(){
	Employee e;
	e.inputdata();
	e.calculatebonus();
	e.displaydetails();
	return 0;
}
