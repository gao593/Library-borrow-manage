#pragma once

#include "Resource.h"

using namespace std;

class Book : public Resource {
private:
    int m_availableCopies;
    string m_edition;
    string m_shelfLocation;
    int m_borrowCount;

public:
    Book();
    Book(string title, string author, string publisher,
        string isbn, int year, int pages, double price,
        int copies = 1, string edition = "", string shelfLocation = "");

    static bool isValidIsbn(string isbn);
    int getAvailableCopies();
    int getBorrowCount();
    string getEdition();
    string getShelfLocation();
    bool adjustCopies(int delta);
    void setEdition(string edition);
    void setShelfLocation(string shelfLocation);
    string getCategory() override;
    bool validate(string& message) override;
    void display() override;
    bool borrow() override;
    bool returnRe() override;
    void inputinfo() override;
    void saveToFile(ostream& os) override;
    void loadFromFile(istream& is) override;
};
