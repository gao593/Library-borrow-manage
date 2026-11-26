#pragma once

#include "Resource.h"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class User {
public:
    struct BorrowRecord {
        Resource* resource;
        string borrowDate;
        string dueDate;
    };

protected:
    string m_name;
    string m_id;
    int m_age;
    int m_borrownum;
    vector<BorrowRecord> m_borrowList;
    static string currentDate(int offsetDays = 0);
    int overdueDays(BorrowRecord& record);

public:
    User();
    User(string name, string id, int age);
    virtual ~User() = default;

    virtual string getRole() = 0;
    virtual int getBorrowLimit() = 0;
    string getName();
    string getId();
    int getBorrowNum();
    int getRemainingBorrowNum();
    int getAge();
    vector<BorrowRecord>& getBorrowRecords();

    void setName(string name);
    void setId(string id);
    void setAge(int age);
    void setBorrowNum(int borrownum);

    bool hasBorrowedResource(Resource* resource);
    virtual bool validateUser(string& message);
    virtual void display();
    virtual bool borrowBook(Resource& resource);
    virtual bool returnBook(Resource& resource);
    void displayRecords();
    virtual void saveToFile(ostream& os) = 0;
    virtual void loadFromFile(istream& is, vector<Resource*>& allResources) = 0;
};
