#include "Payment.h"
#include "RentalCart.h"
#include "User.h"
#include <memory>

using namespace std;


User::User(std::string id, std::string name, int loyaltyPoints, PaymentMethod* paymentMethod) : userID(id), name(name), loyaltyPoints(loyaltyPoints), paymentMethod(paymentMethod), cart(unique_ptr<RentalCart>(new RentalCart())){paymentMethod->setOwner(this);}

RentalCart* User::getRentalCart()const{
    return cart.get();
}

int User::getLoyaltyPoints()const{
    return loyaltyPoints;
}

void User::updateLoyaltyPoints(double total){
    loyaltyPoints += total / 10;
}

double User::getDiscount() const{
    return discount;
}

double User::useLoyaltyPoints(){
    if( getLoyaltyPoints()>= 100){
        loyaltyPoints -=100;
    }
    return discount;
    
}

StudentUser::StudentUser(std::string id, std::string name, int loyaltyPoints, PaymentMethod* paymentMethod) :User(id, name, loyaltyPoints, paymentMethod){}

FacultyUser::FacultyUser(std::string id, std::string name, int loyaltyPoints, PaymentMethod* paymentMethod) : User(id, name, loyaltyPoints, paymentMethod){}


double StudentUser::calculateRentalDiscount()const{
    if(getLoyaltyPoints() >= 100){
        return .15;
    }else{
        return 0;
    }
    
}

double FacultyUser::calculateRentalDiscount()const{
    if(getLoyaltyPoints() >= 100){
        return .25;
    }else{
        return 0;
    }
}


