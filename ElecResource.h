#pragma once

#include "Resource.h"

using namespace std;

class ElecResource : public Resource {
protected:
    string m_format;
    string m_size;
    string m_platform;
    string m_language;
    int m_downloadnum;
    int m_viewCount;

public:
    ElecResource();
    ElecResource(string title, string author, string publisher,
        string id, int year, int pages, double price,
        string format, string size,
        string platform = "", string language = "");

    string getCategory() override;
    bool validate(string& message) override;
    void display() override;
    bool borrow() override;
    bool returnRe() override;
    void inputinfo() override;
    void saveToFile(ostream& os) override;
    void loadFromFile(istream& is) override;

    int getDownloadNum();
    int getViewCount();
    string getFormat();
    string getSize();
    string getPlatform();
    string getLanguage();
    void setFormat(string format);
    void setSize(string size);
    void setPlatform(string platform);
    void setLanguage(string language);
};
