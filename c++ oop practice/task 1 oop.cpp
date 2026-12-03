#include <iostream>
#include <string>
using namespace std;
struct Employee{
	string name;
	double basicSalary;
	double allowance;
	double bonusPercentage;
	double tax;
	double netSalary;
};
void calculateNetSalary(Employee &emp){
	double grossSalary;
	double bonus;
	grossSalary=emp.basicSalary+emp.allowance;
	emp.tax=grossSalary* 8/100;
	bonus = grossSalary*emp.bonusPercentage/100;
	emp.netSalary = grossSalary-emp.tax+bonus;
}

int main(){
	int numemployees;
	cout<<"Enter the no of Employees:";
	cin>>numemployees;
	Employee*employees = new Employee [numemployees];
	for(int i=0;i<numemployees;i++){
		cout<<"=====Enter details for the Employee====: "<<i+1<<endl;
		cout<<"Enter name:";
		cin>>employees[i].name;
		cout<<"Enter Basic Salary:";
		cin>>employees[i].basicSalary;
		cout<<"Enter Allowance";
		cin>>employees[i].allowance;
		cout<<"Enter Bonus percentage:";
		cin>>employees[i].bonusPercentage;
		
		calculateNetSalary(employees[i]);
	}
	cout << "\n====Salary Summary =====\n";

    for (int i = 0; i < numemployees; i++)
    {
        cout << "Employee " << i + 1 << endl;
        cout << "Name: " << employees[i].name << endl;
        cout << "Basic Salary: " << employees[i].basicSalary << endl;
        cout << "Allowance: " << employees[i].allowance << endl;
        cout << "Bonus Percentage: " << employees[i].bonusPercentage << "%" << endl;
        cout << "Tax Deducted: " << employees[i].tax << endl;
        cout << "Net Salary: " << employees[i].netSalary << endl;
    }
	
		return 0;
}                                    
