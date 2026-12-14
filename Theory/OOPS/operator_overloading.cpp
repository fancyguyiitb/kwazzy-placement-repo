#include <bits/stdc++.h>
using namespace std;

class Complex {
    public:
        int real, imag;

        Complex(int r = 0, int i = 0) : real(r), imag(i) {

        }

        Complex operator + (Complex const &obj) { //overloading + operator to add two complex numbers
            Complex res;
            res.real = real + obj.real;
            res.imag = imag + obj.imag;
            return res;
        }

        Complex operator == (Complex const &obj) { //overloading == operator to compare two complex numbers
            return (this->real == obj.real && this->imag == obj.imag);
        }
};

int main() {
    Complex c1(10, 5), c2(2, 4);
    Complex c3 = c1 + c2; // An example call to "operator+"
    cout << "Sum: " << c3.real << " + i" << c3.imag << endl;
    cout << "Are c1 and c2 equal? " << (c1 == c2) << endl; // An example call to "operator=="
    return 0;
}