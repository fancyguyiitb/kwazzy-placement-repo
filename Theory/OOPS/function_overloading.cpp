//example of function overloading
#include <iostream>
using namespace std;

void print(int x) {
    cout << "Printing int: " << x << endl;
}
void print(double x) {
    cout << "Printing double: " << x << endl;
}
void print(string x) {
    cout << "Printing string: " << x << endl;
}