#include <iostream>
#include <string>
using namespace std;
class Bankaccount{
	private:
		int accountno;
		double balance;
		string owner;
		public:
			Bankaccount(){
				owner="Unknown";
				accountno=0;
				balance=0.0;
			}
			Bankaccount(string o, int a){
				owner=o;
				accountno=a;
				balance=0.0;//default initial balance;
			}
			Bankaccount(int accNum, string name, double initialBalance) {
                 accountno = accNum;
                 owner = name;
                balance = initialBalance;
            }
            void display() const{
            	cout<<"====Bank account Details===="<<endl;
            	cout<<"Account no:"<<accountno<<endl;
            	cout<<"Account Holder Name:"<<owner<<endl;
            	cout<<"Account balance:"<<balance<<endl;
            }
			~Bankaccount(){
			cout<<"Destructor runed successfully "<<endl; }
	
};
int main() {
	Bankaccount p1;
	Bankaccount p2("Alina",1241515);
	Bankaccount p3(12345, "Ibbad", 99.9);
	cout<<"Details of first object"<<endl;
	p1.display();
	p2.display();
	p3.display();
	return 0;
}
