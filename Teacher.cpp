#include "Teacher.h"
#include "FileIO.h"

#include <cctype>
#include <iostream>
#include <sstream>

using namespace std;

namespace {
bool isValidPhone(string phone)
{
    if (phone.size() != 11) {
        return false;
    }
    for (char ch : phone) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}
}

Teacher::Teacher()
    : User("", "", 0)
{
}

Teacher::Teacher(string name, string id, int age,
    string department, string title, string office,
    string phone, string researchDirection)
    : User(name, id, age),
      m_department(department),
      m_title(title),
      m_office(office),
      m_phone(phone),
      m_researchDirection(researchDirection)
{
}

string Teacher::getRole() { return "教师"; }
int Teacher::getBorrowLimit() { return 60; }
string Teacher::getDepartment() { return m_department; }
string Teacher::getTitle() { return m_title; }
string Teacher::getOffice() { return m_office; }
string Teacher::getPhone() { return m_phone; }
string Teacher::getResearchDirection() { return m_researchDirection; }
void Teacher::setDepartment(string department) { m_department = department; }
void Teacher::setTitle(string title) { m_title = title; }
void Teacher::setOffice(string office) { m_office = office; }
void Teacher::setPhone(string phone) { m_phone = phone; }
void Teacher::setResearchDirection(string researchDirection) {
    m_researchDirection = researchDirection;
}

bool Teacher::validateUser(string& message)
{
    if (!User::validateUser(message)) {
        return false;
    }
    if (m_department.empty() || m_title.empty() ||
        m_office.empty() || m_researchDirection.empty()) {
        message = "教师的院系、职称、办公室和研究方向不能为空。";
        return false;
    }
    if (!isValidPhone(m_phone)) {
        message = "教师手机号必须为 11 位数字。";
        return false;
    }
    message.clear();
    return true;
}

void Teacher::display()
{
    cout << "----- 【教师】 -----\n";
    User::display();
    cout << "教师借阅规则: 最多 60 本\n";
    cout << "院系: " << m_department << '\n'
         << "职称: " << m_title << '\n'
         << "办公室: " << m_office << '\n'
         << "手机号: " << m_phone << '\n'
         << "研究方向: " << m_researchDirection << '\n';
}

void Teacher::saveToFile(ostream& os)
{
    writeField(os, 3);
    writeField(os, m_name);
    writeField(os, m_id);
    writeField(os, m_age);
    writeField(os, getBorrowLimit());
    writeField(os, m_department);
    writeField(os, m_title);
    writeField(os, m_office);
    writeField(os, m_phone);
    writeField(os, m_researchDirection);
    writeField(os, static_cast<int>(m_borrowList.size()));
    for (BorrowRecord& record : m_borrowList) {
        writeField(os, record.resource->getId());
        writeField(os, record.borrowDate);
        writeField(os, record.dueDate);
    }
    os << '\n';
}

void Teacher::loadFromFile(istream& is, vector<Resource*>& allResources)
{
    string line;
    getline(is, line);
    istringstream fields(line);
    m_name = readStrField(fields);
    m_id = readStrField(fields);
    m_age = readIntField(fields);
    readIntField(fields, 60);
    m_department = readStrField(fields);
    m_title = readStrField(fields);
    m_office = readStrField(fields);
    m_phone = readStrField(fields);
    m_researchDirection = readStrField(fields);
    int count = readIntField(fields);

    m_borrowList.clear();
    for (int i = 0; i < count; ++i) {
        string resourceId = readStrField(fields);
        string borrowDate = readStrField(fields);
        string dueDate = readStrField(fields);
        for (Resource* resource : allResources) {
            if (resource->getId() == resourceId) {
                BorrowRecord record;
                record.resource = resource;
                record.borrowDate = borrowDate;
                record.dueDate = dueDate;
                m_borrowList.push_back(record);
                break;
            }
        }
    }
    m_borrownum = static_cast<int>(m_borrowList.size());
}
