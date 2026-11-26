#pragma once

#include "User.h"

using namespace std;

class Teacher : public User {
private:
    string m_department;
    string m_title;
    string m_office;
    string m_phone;
    string m_researchDirection;

public:
    Teacher();
    Teacher(string name, string id, int age,
        string department = "", string title = "", string office = "",
        string phone = "", string researchDirection = "");

    string getRole() override;
    int getBorrowLimit() override;
    string getDepartment();
    string getTitle();
    string getOffice();
    string getPhone();
    string getResearchDirection();
    void setDepartment(string department);
    void setTitle(string title);
    void setOffice(string office);
    void setPhone(string phone);
    void setResearchDirection(string researchDirection);
    bool validateUser(string& message) override;
    void display() override;
    void saveToFile(ostream& os) override;
    void loadFromFile(istream& is, vector<Resource*>& allResources) override;
};
