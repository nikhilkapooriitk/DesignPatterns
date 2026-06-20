// this file contains the implementation of the PaymentInterface and its derived classes

#include "PaymentInterface.h"

void UpiPayment::pay(float amount) {
    std::cout << "Paid " << amount << " using UPI with ID: " << upiId << std::endl;
    return;
}

void CardPayment::pay(float amount) {
    std::cout << "Paid " << amount << " using Card with number: " << cardNumber << std::endl;
    return;
}

void PaypalPayment::pay(float amount) {
    std::cout << "Paid " << amount << " using PayPal with email: " << email << std::endl;
    return;
}
