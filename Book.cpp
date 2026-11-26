#include "Book.h"
#include "FileIO.h"

#include <cctype>
#include <iostream>
#include <sstream>

using namespace std;

Book::Book()
    : Resource(), m_availableCopies(0), m_borrowCount(0)
{
}

Book::Book(string title, string author, string publisher,
    string isbn, int year, int pages, double price,
    int copies, string edition, string shelfLocation)
    : Resource(title, author, publisher, isbn, year, pages, price),
      m_availableCopies(copies),
      m_edition(edition),
      m_shelfLocation(shelfLocation),
      m_borrowCount(0)
{
}

bool Book::isValidIsbn(string isbn)
{
    string digits;
    for (char ch : isbn) {
        if (ch == '-' || isspace(static_cast<unsigned char>(ch))) {
            continue;
        }
        if (isdigit(static_cast<unsigned char>(ch)) ||
            ch == 'X' || ch == 'x') {
            digits.push_back(static_cast<char>(
                toupper(static_cast<unsigned char>(ch))));
        }
        else {
            return false;
        }
    }

    if (digits.size() == 10) {
        int sum = 0;
        for (int i = 0; i < 10; ++i) {
            int value = digits[i] == 'X' ? 10 : digits[i] - '0';
            if (value == 10 && i != 9) {
                return false;
            }
            sum += (10 - i) * value;
        }
        return sum % 11 == 0;
    }

    if (digits.size() == 13) {
        int sum = 0;
        for (int i = 0; i < 13; ++i) {
            if (!isdigit(static_cast<unsigned char>(digits[i]))) {
                return false;
            }
            sum += (digits[i] - '0') * (i % 2 == 0 ? 1 : 3);
        }
        return sum % 10 == 0;
    }
    return false;
}

string Book::getCategory() { return "纸质图书"; }
int Book::getAvailableCopies() { return m_availableCopies; }
int Book::getBorrowCount() { return m_borrowCount; }
string Book::getEdition() { return m_edition; }
string Book::getShelfLocation() { return m_shelfLocation; }
void Book::setEdition(string edition) { m_edition = edition; }
void Book::setShelfLocation(string shelfLocation) { m_shelfLocation = shelfLocation; }

bool Book::adjustCopies(int delta)
{
    if (m_availableCopies + delta < 0) {
        return false;
    }
    m_availableCopies += delta;
    m_Isborrowed = m_availableCopies == 0;
    return true;
}

bool Book::validate(string& message)
{
    if (!Resource::validate(message)) {
        return false;
    }
    if (!isValidIsbn(m_id)) {
        message = "ISBN 校验失败，请输入合法的 ISBN-10 或 ISBN-13。";
        return false;
    }
    if (m_edition.empty() || m_shelfLocation.empty()) {
        message = "图书版次和馆藏位置不能为空。";
        return false;
    }
    message.clear();
    return true;
}

void Book::display()
{
    cout << "----- 【纸质图书】 -----\n";
    Resource::display();
    cout << "ISBN: " << m_id << '\n'
         << "当前可借册数: " << m_availableCopies << '\n'
         << "版次: " << m_edition << '\n'
         << "馆藏位置: " << m_shelfLocation << '\n'
         << "累计借阅次数: " << m_borrowCount << '\n';
}

bool Book::borrow()
{
    if (m_availableCopies <= 0) {
        return false;
    }
    --m_availableCopies;
    ++m_borrowCount;
    m_Isborrowed = m_availableCopies == 0;
    return true;
}

bool Book::returnRe()
{
    ++m_availableCopies;
    m_Isborrowed = false;
    return true;
}

void Book::inputinfo()
{
    Resource::inputinfo();
    getline(cin >> ws, m_edition);
    getline(cin, m_shelfLocation);
}

void Book::saveToFile(ostream& os)
{
    writeField(os, 0);
    writeField(os, m_title);
    writeField(os, m_author);
    writeField(os, m_publisher);
    writeField(os, m_id);
    writeField(os, m_year);
    writeField(os, m_pages);
    writeField(os, m_price);
    writeField(os, m_Isborrowed);
    writeField(os, m_availableCopies);
    writeField(os, m_edition);
    writeField(os, m_shelfLocation);
    writeField(os, m_borrowCount);
    os << '\n';
}

void Book::loadFromFile(istream& is)
{
    string line;
    getline(is, line);
    istringstream fields(line);
    m_title = readStrField(fields);
    m_author = readStrField(fields);
    m_publisher = readStrField(fields);
    m_id = readStrField(fields);
    m_year = readIntField(fields);
    m_pages = readIntField(fields);
    m_price = readDoubleField(fields);
    m_Isborrowed = readBoolField(fields);
    m_availableCopies = readIntField(fields, m_Isborrowed ? 0 : 1);
    m_edition = readStrField(fields);
    m_shelfLocation = readStrField(fields);
    m_borrowCount = readIntField(fields);
    if (m_edition.empty()) m_edition = "未填写版次";
    if (m_shelfLocation.empty()) m_shelfLocation = "未分配馆藏位置";
    m_Isborrowed = m_availableCopies == 0;
}
