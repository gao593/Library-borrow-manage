#pragma once

#include "User.h"

using namespace std;

class Student : public User {
private:
    string m_department;
    string m_major;
    string m_className;
    string m_phone;
    int m_enrollmentYear;

public:
    Student();
    Student(string name, string id, int age,
        string department = "", string major = "",
        string className = "", string phone = "", int enrollmentYear = 0);

    string getRole() override;
    int getBorrowLimit() override;
    string getDepartment();
    string getMajor();
    string getClassName();
    string getPhone();
    int getEnrollmentYear();
    void setDepartment(string department);
    void setMajor(string major);
    void setClassName(string className);
    void setPhone(string phone);
    void setEnrollmentYear(int enrollmentYear);
    bool validateUser(string& message) override;
    void display() override;
    void saveToFile(ostream& os) override;
    void loadFromFile(istream& is, vector<Resource*>& allResources) override;
};
