#pragma once
#include "Resource.h"
#include <vector>
#include <iosfwd>
class Library {
private:
    vector<Resource*> resources;
public:
    ~Library();
    void clear();
    bool addResource(Resource* r);
    void addDefaultResources();
    Resource* findById(string id);
    bool hasId(string id, const Resource* except = nullptr) const;
    void increaseStock(string id, int n);
    void decreaseStock(string id, int n);
    void removeById(string id);
    void showAll();
    void showOne(string id);
    void searchByKeyword(string keyword);
    bool save(std::ostream& out) const;
    bool load(std::istream& in);
};