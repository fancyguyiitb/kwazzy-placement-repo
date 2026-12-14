#ifndef PAYMENT_METHOD_H
#define PAYMENT_METHOD_H

#include <string>

// ABSTRACTION: this interface exposes only WHAT a payment method can do (pay, and show its
// name) — not HOW it does it. Code that uses a PaymentMethod* never needs to know whether
// it's actually a credit card, cash, or anything else; that detail is hidden inside each
// implementation (see payment_method.cpp).
//
// Every function here is "= 0" (pure virtual), so PaymentMethod has no bodies of its own —
// it's just a contract. A class with any pure virtual function is abstract: it can't be
// instantiated directly (`PaymentMethod p;` would be a compile error), only used through a
// pointer/reference to a concrete subclass that fills in every function.
class PaymentMethod {
  public:
    virtual void pay(double amount) = 0;
    virtual std::string name() const = 0;

    // A base class used polymorphically (through a pointer/reference) needs a virtual
    // destructor, so deleting a derived object through a PaymentMethod* cleans it up correctly.
    virtual ~PaymentMethod() = default;
};

#endif // PAYMENT_METHOD_H
