
#ifndef PAYMENT_H
#define PAYMENT_H

class User;

class PaymentMethod {
public:
    virtual bool processPayment(double amount) = 0;
    virtual ~PaymentMethod() = default;
    virtual double getBalance() const = 0;
    void setOwner(User* user);
    User* owner = nullptr;

};

class CreditCard : public PaymentMethod {
public:
    // TODO: add methods
    CreditCard(double monies);
    bool processPayment(double amount)override;
    double getBalance() const override;

private:
    double balance;// TODO: add private members
};

class PayPal : public PaymentMethod {
public:
    // TODO: add methods
    PayPal(double monies);
    bool processPayment(double amount)override;
    double getBalance() const override;

private:
    double balance;// TODO: add private members
};

#endif
