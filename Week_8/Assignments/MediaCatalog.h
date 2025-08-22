
#ifndef MEDIACATALOG_H
#define MEDIACATALOG_H

#include <string>
#include <map>
#include <memory>
using namespace std;

class Media {
public:
    Media(std::string title, double price);
    virtual ~Media() = default;
    std::string getTitle() const;
    double getPrice() const;

private:
    std::string title;
    double price;
};

class MediaCatalog {
public:
    static MediaCatalog& getInstance();// TODO: add methods
    void addMedia(string name, shared_ptr<Media> media);
    void removeMedia(string name);
    shared_ptr<Media> getMedia(string name);

private:
     // TODO: add private members
    map<string, shared_ptr<Media>> Catalog;
    MediaCatalog() {};


};

#endif
