#include <bits/stdc++.h>
#include "payment_method.h"
using namespace std;

// Two concrete payment methods. Each one fills in the interface's two functions with its
// OWN private details — the interface never mentions a card number or a cash drawer; those
// details are hidden inside the class that actually needs them.
class CreditCard : public PaymentMethod {
    string cardNumber; // hidden detail: callers never see or touch this directly

  public:
    CreditCard(string cardNumber) : cardNumber(cardNumber) {}

    void pay(double amount) override {
        cout << "Charging $" << amount << " to card ending in "
             << cardNumber.substr(cardNumber.size() - 4) << endl;
    }

    string name() const override { return "Credit Card"; }
};

class CashPayment : public PaymentMethod {
  public:
    void pay(double amount) override {
        cout << "Paying $" << amount << " in cash" << endl;
    }

    string name() const override { return "Cash"; }
};

// This function only knows about the INTERFACE, PaymentMethod — it has no idea whether it's
// actually handed a CreditCard or CashPayment, and doesn't need to: that's the whole point of
// abstraction. Add a new payment method later (e.g. Paypal) and this function needs no changes.
void checkout(PaymentMethod& method, double amount) {
    cout << "Paying via " << method.name() << ": ";
    method.pay(amount);
}

int main() {
    CreditCard card("4111111111111234");
    CashPayment cash;

    checkout(card, 49.99);
    checkout(cash, 12.50);

    return 0;
}
