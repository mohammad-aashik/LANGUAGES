#include <iostream>
using namespace std;

// Engine class
class Engine {
public:
    void start() {
        cout << "Engine started" << endl;
    }
};

// Car HAS-A Engine
class Car {
public:
    Engine e;  // Engine object inside Car

    void startCar() {
        e.start();  // Calling Engine class function
        cout << "Car started" << endl;
    }
};

int main() {
    Car c;  // Creating Car object

    c.startCar();

    return 0;
}