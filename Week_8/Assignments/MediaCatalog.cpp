#include "MediaCatalog.h"
#include <stdexcept>
using namespace std;


Media::Media(string title, double price) : title(title), price(price){}


string Media::getTitle()const {
    return title;
}

double Media::getPrice()const{
    return price;
}

MediaCatalog& MediaCatalog::getInstance(){
    static MediaCatalog instance;
    return instance;
}

void MediaCatalog::addMedia(string name, shared_ptr<Media> media){
    Catalog.insert({name, media});
}

void MediaCatalog::removeMedia(string name){
    Catalog.erase(name);
}

shared_ptr<Media> MediaCatalog::getMedia(string name){
    return Catalog[name];
}

