#include "RentalCart.h"
#include "User.h"

void RentalCart::addMedia(std::shared_ptr<Media> media){
    items.push_back(media);
}

void RentalCart::clearCart(){
    items.clear();
}

double RentalCart::calculateTotal(const User* user) const{
    
    double total = 0;
    for(auto i: items){
        total += i.get()->getPrice();
    }
    return total = total - (total * user->calculateRentalDiscount());
}

