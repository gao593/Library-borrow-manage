#pragma once

#include "Resource.h"
#include "User.h"

#include <string>
#include <vector>

using namespace std;

class Library {
private:
    vector<Resource*> m_resources;
    vector<User*> m_users;
    void clear();

public:
    Library();
    ~Library();

    bool addResource(Resource* resource);
    bool addUser(User* user);
    Resource* findResourceById(string id);
    User* findUserById(string id);
    vector<Resource*> searchResources(string keyword);

    bool deleteResource(string id);
    bool deleteUser(string id);
    bool lendById(string userId, string resourceId);
    bool returnById(string userId, string resourceId);

    vector<Resource*>& getResources();
    vector<User*>& getUsers();
    bool hasData();
    void showAllResources();
    void showAllUsers();
    bool saveAll();
    bool loadAll();
    void seedSampleData();
};
