#pragma once

#include <iostream>
#include <string>

using namespace std;

class Resource {
protected:
    string m_title;
    string m_author;
    string m_publisher;
    string m_id;
    int m_year;
    int m_pages;
    double m_price;
    bool m_Isborrowed;

public:
    Resource();
    Resource(string title, string author, string publisher,string id, int year, int pages, double price);
    virtual ~Resource() = default;

    virtual string getCategory() = 0;
    string getTitle();
    string getAuthor();
    string getPublisher();
    string getId();
    int getYear();
    int getPages();
    double getPrice();
    bool getIsBorrowed();

    void setTitle(string title);
    void setAuthor(string author);
    void setPublisher(string publisher);
    void setId(string id);
    void setYear(int year);
    void setPages(int pages);
    void setPrice(double price);
    void setIsBorrowed(bool isBorrowed);

    virtual bool validate(string& message);
    virtual void display();
    virtual bool borrow() = 0;
    virtual bool returnRe() = 0;
    virtual void inputinfo();
    virtual void saveToFile(ostream& os) = 0;
    virtual void loadFromFile(istream& is) = 0;
};
