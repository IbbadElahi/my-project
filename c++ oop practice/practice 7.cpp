#include <iostream>
#include <string>

using namespace std;

class Laptop {
private:
    int modelID;
    string brandName;
    double price;

    // 1. Static variable declaration (shared among ALL Laptop objects)
    static int laptopCount;

public:
    // Default constructor
    Laptop() {
        modelID = 0;
        brandName = "Generic";
        price = 0.0;
        laptopCount++; // Increment count when an object is created
    }

    // Parameterized constructor
    Laptop(int id, string brand, double p) {
        modelID = id;
        brandName = brand;
        price = p;
        laptopCount++; // Increment count
    }

    void display() const {
        cout << "Model ID: " << modelID 
             << " | Brand: " << brandName 
             << " | Price: $" << price << endl;
    }

    // Static member function (can be called even without an object)
    static void displayLaptopCount() {
        cout << "Total Laptops Created So Far: " << laptopCount << endl;
    }

    ~Laptop() {
        cout << "Laptop [" << brandName << " - ID: " << modelID << "] destroyed." << endl;
    }
};

// 2. Static variable definition and initialization OUTSIDE the class
int Laptop::laptopCount = 0;

int main() {
    cout << "Initial state: ";
    Laptop::displayLaptopCount();

    Laptop lap1;                              // Default constructor
    Laptop lap2(1001, "Lenovo", 750.00);      // Parameterized
    Laptop lap3(1002, "Dell", 899.99);        // Parameterized
    cout << "\n--- Laptop Details ---" << endl;
    lap1.display();
    lap2.display();
    lap3.display();

    cout << "\n--- Count Check ---" << endl;
    Laptop::displayLaptopCount();

    cout << "\nProgram ending..." << endl;
    return 0;
}
