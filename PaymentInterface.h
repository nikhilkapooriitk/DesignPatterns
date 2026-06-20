// abstract class PaymentInterface with one pure virtual function pay

#pragma once
#include <iostream>
#include <string>

class PaymentInterface {
public:
    virtual void pay(float amount) = 0; // pure virtual function
};

class UpiPayment : public PaymentInterface {
    private:
        std::string upiId;
    public:
        UpiPayment(const std::string& id) : upiId(id) {}
        // move the implementation from here to cpp file
        void pay(float amount) override;
};

class CardPayment : public PaymentInterface {
    private:
        std::string cardNumber;
    public:
        CardPayment(const std::string& number) : cardNumber(number) {}
        void pay(float amount) override;
};

class PaypalPayment : public PaymentInterface {
    private:
        std::string email;
    public:
        PaypalPayment(const std::string& email) : email(email) {}
        void pay(float amount) override;
};
