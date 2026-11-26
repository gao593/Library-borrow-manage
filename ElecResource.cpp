#include "ElecResource.h"
#include "FileIO.h"

#include <iostream>
#include <sstream>

using namespace std;

ElecResource::ElecResource()
    : Resource(), m_downloadnum(0), m_viewCount(0)
{
}

ElecResource::ElecResource(string title, string author,
    string publisher, string id, int year, int pages, double price,
    string format, string size, string platform, string language)
    : Resource(title, author, publisher, id, year, pages, price),
      m_format(format),
      m_size(size),
      m_platform(platform),
      m_language(language),
      m_downloadnum(0),
      m_viewCount(0)
{
}

string ElecResource::getCategory() { return "电子资源"; }
int ElecResource::getDownloadNum() { return m_downloadnum; }
int ElecResource::getViewCount() { return m_viewCount; }
string ElecResource::getFormat() { return m_format; }
string ElecResource::getSize() { return m_size; }
string ElecResource::getPlatform() { return m_platform; }
string ElecResource::getLanguage() { return m_language; }
void ElecResource::setFormat(string format) { m_format = format; }
void ElecResource::setSize(string size) { m_size = size; }
void ElecResource::setPlatform(string platform) { m_platform = platform; }
void ElecResource::setLanguage(string language) { m_language = language; }

bool ElecResource::validate(string& message)
{
    if (!Resource::validate(message)) {
        return false;
    }
    if (m_format.empty() || m_size.empty() ||
        m_platform.empty() || m_language.empty()) {
        message = "电子资源的格式、大小、平台和语言不能为空。";
        return false;
    }
    message.clear();
    return true;
}

void ElecResource::display()
{
    cout << "----- 【电子资源】 -----\n";
    Resource::display();
    cout << "格式: " << m_format << '\n'
         << "大小: " << m_size << '\n'
         << "访问平台: " << m_platform << '\n'
         << "资源语言: " << m_language << '\n'
         << "累计下载次数: " << m_downloadnum << '\n'
         << "累计查看次数: " << m_viewCount << '\n';
}

bool ElecResource::borrow()
{
    ++m_downloadnum;
    ++m_viewCount;
    return true;
}

bool ElecResource::returnRe()
{
    return true;
}

void ElecResource::inputinfo()
{
    Resource::inputinfo();
    getline(cin >> ws, m_format);
    getline(cin, m_size);
    getline(cin, m_platform);
    getline(cin, m_language);
    m_downloadnum = 0;
    m_viewCount = 0;
    m_Isborrowed = false;
}

void ElecResource::saveToFile(ostream& os)
{
    writeField(os, 1);
    writeField(os, m_title);
    writeField(os, m_author);
    writeField(os, m_publisher);
    writeField(os, m_id);
    writeField(os, m_year);
    writeField(os, m_pages);
    writeField(os, m_price);
    writeField(os, m_Isborrowed);
    writeField(os, m_format);
    writeField(os, m_size);
    writeField(os, m_platform);
    writeField(os, m_language);
    writeField(os, m_downloadnum);
    writeField(os, m_viewCount);
    os << '\n';
}

void ElecResource::loadFromFile(istream& is)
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
    m_format = readStrField(fields);
    m_size = readStrField(fields);
    m_platform = readStrField(fields);
    m_language = readStrField(fields);
    m_downloadnum = readIntField(fields);
    m_viewCount = readIntField(fields);
    if (m_platform.empty()) m_platform = "未填写平台";
    if (m_language.empty()) m_language = "未填写语言";
}
