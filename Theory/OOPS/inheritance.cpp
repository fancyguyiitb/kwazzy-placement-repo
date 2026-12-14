#include <bits/stdc++.h>
using namespace std;

//base class
class Vehicle {
    //no specified access modifier, so private by default
    protected: //accessible to derived classes, but not to other classes, and not main() function
        string name;
        string model;
        int numberOfWheels;
    public:
        //constructor should always be public, otherwise it will not be accessible to the derived class
        Vehicle(string _name, string _model, int _numberOfWheels) {
            this->name = _name;
            this->model = _model;
            this->numberOfWheels = _numberOfWheels;
        }
    
        void start_engine() {
            cout << "Engine started" << endl;
        }

        void stop_engine() {
            cout << "Engine stopped" << endl;
        }

        ~Vehicle() {
            cout << "Vehicle destroyed" << endl;
        }
};

class Car : public Vehicle { //all public members of Vehicle are public in Car
    protected:
        int numberOfDoors;
        string transmissionType;
    public:

        //always the constructor of the base class is called first, then the constructor of the derived class is called
        Car(string _name, string _model, int _numberOfWheels, int d, string t) : Vehicle(_name, _model, _numberOfWheels) {
            this->numberOfDoors = d;
            this->transmissionType = t;
        }

        void start_ac() {
            cout << "AC started for" << name << " " << model << endl;
        }

        ~Car() {
            cout << "Car destroyed" << endl;
        }
};

class Motorcycle : public Vehicle { //all public members of Vehicle are public in Motorcycle
    protected:
        bool hasSelfStart;
        string suspensionType;
    public:
        Motorcycle(string _name, string _model, int _numberOfWheels, bool _hasSelfStart, string _suspensionType) : Vehicle(_name, _model, _numberOfWheels) {
            this->hasSelfStart = _hasSelfStart;
            this->suspensionType = _suspensionType;
        }

        void start_helmet() {
            cout << "Helmet started for" << name << " " << model << endl;
        }

        ~Motorcycle() { //destructor of the derived class is called first, then the destructor of the base class is called
            cout << "Motorcycle destroyed" << endl;
        }
};

class Truck : public Vehicle { //all public members of Vehicle are public in Truck
    protected:
        int loadCapacity;
        string fuelType;
    public:
        Truck(string _name, string _model, int _numberOfWheels, int _loadCapacity, string _fuelType) : Vehicle(_name, _model, _numberOfWheels) {
            this->loadCapacity = _loadCapacity;
            this->fuelType = _fuelType;
        }

        void start_trailer() {
            cout << "Trailer started for" << name << " " << model << endl;
        }

        ~Truck() {
            cout << "Truck destroyed" << endl;
        }
};

//multiple inheritance
class ElectricCar : public Car, public Vehicle { //all public members of Car and Vehicle are public in ElectricCar
    protected:
        int batteryCapacity;
        int chargingTime;
    public:
        ElectricCar(string _name, string _model, int _numberOfWheels, int d, string t, int _batteryCapacity, int _chargingTime) : Car(_name, _model, _numberOfWheels, d, t), Vehicle(_name, _model, _numberOfWheels) { //calling the constructor of the base class Vehicle
            this->batteryCapacity = _batteryCapacity;
            this->chargingTime = _chargingTime;
        }

        void start_charging() {
            cout << "Charging started for" << name << " " << model << endl;
        }

        ~ElectricCar() {
            cout << "ElectricCar destroyed" << endl;
        }
};

class Complex {
    public:
        int real;
        int imag;
        // Complex(int r, int i) : real(r), imag(i) {}

        // //operator overloading for + operator
        // Complex operator +(Complex const &obj) {
        //     return Complex(real + obj.real, imag + obj.imag);
        // }

        Complex(int r, int i) {
            real = r;
            imag = i;
        }

        Complex operator +(Complex const &obj) {
            Complex res(0, 0);
            res.real = real + obj.real;
            res.imag = imag + obj.imag;
            return res;
        }

        
};