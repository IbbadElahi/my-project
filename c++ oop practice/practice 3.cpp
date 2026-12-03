#include <iostream>
using namespace std;
class book{
	private:
		string title;
		double price;
		int bookid;
		public:
			book() {
				title="unknown";
				price=0.0;
				bookid=0;
			}
			book(string n,int id,double p){
				title=n;
				bookid=id;
				price=p;
			}
			void display() {
				cout<<"==Book information=="<<endl;
				cout<<"Book name is "<<title<<endl;
				cout<<"Book od is "<<bookid<<endl;
				cout<<"Book price is "<<price<<endl;
			}
			book selectExpensivebook(const book &other) const{
				if(this->price>=other.price){
					return *this; 
				}else{
					return other;
				}
			}
			~book(){cout<<"Object destroyed"<<endl;}
};
int main(){
	book b1;
    book b2( "Object-Oriented Programming in C++",201, 49.99);

    cout << "--- Initial Books ---" << endl;
    b1.display();
    b2.display();

    cout << "\n--- Comparing Prices ---" << endl;
    book expensive = b1.selectExpensivebook(b2);
    cout << "Most expensive book:" << endl;
    expensive.display();

    cout << "\nExiting main..." << endl;
    return 0;
}
