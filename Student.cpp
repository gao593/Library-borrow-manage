#include "Student.h"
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

Student::Student()
    : User("", "", 0), m_enrollmentYear(0)
{
}

Student::Student(string name, string id, int age,
    string department, string major, string className,
    string phone, int enrollmentYear)
    : User(name, id, age),
      m_department(department),
      m_major(major),
      m_className(className),
      m_phone(phone),
      m_enrollmentYear(enrollmentYear)
{
}

string Student::getRole() { return "学生"; }
int Student::getBorrowLimit() { return 30; }
string Student::getDepartment() { return m_department; }
string Student::getMajor() { return m_major; }
string Student::getClassName() { return m_className; }
string Student::getPhone() { return m_phone; }
int Student::getEnrollmentYear() { return m_enrollmentYear; }
void Student::setDepartment(string department) { m_department = department; }
void Student::setMajor(string major) { m_major = major; }
void Student::setClassName(string className) { m_className = className; }
void Student::setPhone(string phone) { m_phone = phone; }
void Student::setEnrollmentYear(int enrollmentYear) { m_enrollmentYear = enrollmentYear; }

bool Student::validateUser(string& message)
{
    if (!User::validateUser(message)) {
        return false;
    }
    if (m_department.empty() || m_major.empty() || m_className.empty()) {
        message = "学生的院系、专业和班级不能为空。";
        return false;
    }
    if (!isValidPhone(m_phone)) {
        message = "学生手机号必须为 11 位数字。";
        return false;
    }
    if (m_enrollmentYear < 2000 || m_enrollmentYear > 2100) {
        message = "入学年份应在 2000~2100 之间。";
        return false;
    }
    message.clear();
    return true;
}

void Student::display()
{
    cout << "----- 【学生】 -----\n";
    User::display();
    cout << "学生借阅规则: 最多 30 本\n";
    cout << "院系: " << m_department << '\n'
         << "专业: " << m_major << '\n'
         << "班级: " << m_className << '\n'
         << "手机号: " << m_phone << '\n'
         << "入学年份: " << m_enrollmentYear << '\n';
}

void Student::saveToFile(ostream& os)
{
    writeField(os, 2);
    writeField(os, m_name);
    writeField(os, m_id);
    writeField(os, m_age);
    writeField(os, getBorrowLimit());
    writeField(os, m_department);
    writeField(os, m_major);
    writeField(os, m_className);
    writeField(os, m_phone);
    writeField(os, m_enrollmentYear);
    writeField(os, static_cast<int>(m_borrowList.size()));
    for (BorrowRecord& record : m_borrowList) {
        writeField(os, record.resource->getId());
        writeField(os, record.borrowDate);
        writeField(os, record.dueDate);
    }
    os << '\n';
}

void Student::loadFromFile(istream& is, vector<Resource*>& allResources)
{
    string line;
    getline(is, line);
    istringstream fields(line);
    m_name = readStrField(fields);
    m_id = readStrField(fields);
    m_age = readIntField(fields);
    readIntField(fields, 30);
    m_department = readStrField(fields);
    m_major = readStrField(fields);
    m_className = readStrField(fields);
    m_phone = readStrField(fields);
    m_enrollmentYear = readIntField(fields);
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
