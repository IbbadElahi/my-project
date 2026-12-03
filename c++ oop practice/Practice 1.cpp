#include <iostream>
using namespace std;
class Mobilephone{
	private:
	string modelname;
	double price;
	int storage;
	public:
		Mobilephone(){
			modelname="Unknown";
			price=0.0;
			storage=0;
		}
		Mobilephone(string n,double p,int s){
			modelname=n;
			price=p;
			storage=s;
		}
		void display() const{
			cout<<"====Mobile Phone Details===="<<endl;
			cout<<"Model Name :"<<modelname<<endl;
			cout<<"Storage Capacity :"<<storage<<"gb"<<endl;
			cout<<"Price :"<<price<<endl;
		}
		~Mobilephone(){
			cout<<"Mobile phone object for "<<modelname<<" has been destroyed"<<endl;
		}
};
int main(){
	Mobilephone p1;
	Mobilephone p2("pixel 7",59999.9,128);
	//phone 1 details 
	cout<<"Phone 1 display:"<<endl;
	p1.display();
	//phone 2 parameterized display:
	cout<<"Phone 2 display:"<<endl;
	p2.display();
	cout<<"Exiting main destructor willl run now:"<<endl;
	return 0;
}
