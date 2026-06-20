#include <iostream>
#include "PaymentInterface.h"

int main() {

    std::cout << std::endl << "Inside Payment System" << std::endl;
    UpiPayment upi("user@upi");
    CardPayment card("1234-5678-9876-5432");
    PaypalPayment paypal("user@example.com");

    upi.pay(100.0);
    card.pay(200.0);
    paypal.pay(300.0);

    return 0;
}