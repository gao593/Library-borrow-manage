#include "Resource.h"

#include <iostream>

using namespace std;

Resource::Resource()
    : m_year(0), m_pages(0), m_price(0.0), m_Isborrowed(false)
{
}

Resource::Resource(string title, string author, string publisher,
    string id, int year, int pages, double price)
    : m_title(title),
      m_author(author),
      m_publisher(publisher),
      m_id(id),
      m_year(year),
      m_pages(pages),
      m_price(price),
      m_Isborrowed(false)
{
}

string Resource::getTitle() { return m_title; }
string Resource::getAuthor() { return m_author; }
string Resource::getPublisher() { return m_publisher; }
string Resource::getId() { return m_id; }
int Resource::getYear() { return m_year; }
int Resource::getPages() { return m_pages; }
double Resource::getPrice() { return m_price; }
bool Resource::getIsBorrowed() { return m_Isborrowed; }

void Resource::setTitle(string title) { m_title = title; }
void Resource::setAuthor(string author) { m_author = author; }
void Resource::setPublisher(string publisher) { m_publisher = publisher; }
void Resource::setId(string id) { m_id = id; }
void Resource::setYear(int year) { m_year = year; }
void Resource::setPages(int pages) { m_pages = pages; }
void Resource::setPrice(double price) { m_price = price; }
void Resource::setIsBorrowed(bool isBorrowed) { m_Isborrowed = isBorrowed; }

bool Resource::validate(string& message)
{
    if (m_title.empty() || m_author.empty() || m_publisher.empty()) {
        message = "书名、作者和出版社不能为空。";
        return false;
    }
    if (m_id.empty()) {
        message = "资源编号不能为空。";
        return false;
    }
    if (m_year <= 0 || m_pages <= 0 || m_price < 0.0) {
        message = "出版年份和页数必须为正数，价格不能为负数。";
        return false;
    }
    message.clear();
    return true;
}

void Resource::display()
{
    cout << "资源类型: " << getCategory() << '\n'
         << "书名/资源名: " << m_title << '\n'
         << "作者: " << m_author << '\n'
         << "出版社: " << m_publisher << '\n'
         << "资源编号: " << m_id << '\n'
         << "出版年份: " << m_year << '\n'
         << "页数: " << m_pages << '\n'
         << "价格: " << m_price << " 元\n"
         << "状态: " << (m_Isborrowed ? "已借出" : "可借/可下载") << '\n';
}

void Resource::inputinfo()
{
    getline(cin >> ws, m_title);
    getline(cin, m_author);
    getline(cin, m_publisher);
    getline(cin, m_id);
    cin >> m_year >> m_pages >> m_price;
    m_Isborrowed = false;
}
