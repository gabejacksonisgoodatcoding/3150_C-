#include "Payment.h"
#include <iostream>
#include "User.h"


void PaymentMethod::setOwner(User* user){
    owner = user;
}

CreditCard::CreditCard(double monies) : balance(monies){}

double CreditCard::getBalance() const{
    return balance;
}

bool CreditCard::processPayment(double amount){
    
    if(getBalance() - amount >= -50){
        owner->useLoyaltyPoints();
        balance -= amount;
        owner->updateLoyaltyPoints(amount + (amount * owner->calculateRentalDiscount()));
        return true;
    }else{
        return false;
    }
}


PayPal::PayPal(double monies) : balance(monies){}

double PayPal::getBalance() const{
    return balance;
}

bool PayPal::processPayment(double amount){

    if(getBalance() - amount >= 0){
        owner->useLoyaltyPoints();
        balance -= amount;
        owner->updateLoyaltyPoints(amount + (amount * owner->calculateRentalDiscount()));
        return true;
    }else{
        return false;
    }
}