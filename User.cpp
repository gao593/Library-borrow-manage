#include "User.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

namespace {
string formatDate(tm value)
{
    ostringstream out;
    out << put_time(&value, "%Y-%m-%d");
    return out.str();
}

tm localNow()
{
    time_t now = time(nullptr);
    tm value{};
#ifdef _WIN32
    localtime_s(&value, &now);
#else
    localtime_r(&now, &value);
#endif
    return value;
}
}

User::User()
    : m_age(0), m_borrownum(0)
{
}

User::User(string name, string id, int age)
    : m_name(name),
      m_id(id),
      m_age(age),
      m_borrownum(0)
{
}

string User::currentDate(int offsetDays)
{
    tm value = localNow();
    value.tm_mday += offsetDays;
    value.tm_hour = 12;
    value.tm_min = 0;
    value.tm_sec = 0;
    mktime(&value);
    return formatDate(value);
}

int User::overdueDays(BorrowRecord& record)
{
    tm due{};
    tm today = localNow();
    istringstream input(record.dueDate);
    input >> get_time(&due, "%Y-%m-%d");
    if (input.fail()) {
        return 0;
    }

    due.tm_hour = 0;
    due.tm_min = 0;
    due.tm_sec = 0;
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;
    time_t dueTime = mktime(&due);
    time_t todayTime = mktime(&today);
    if (dueTime == time_t(-1) || todayTime == time_t(-1) ||
        todayTime <= dueTime) {
        return 0;
    }
    return static_cast<int>((todayTime - dueTime) / (60 * 60 * 24));
}

string User::getName() { return m_name; }
string User::getId() { return m_id; }
int User::getBorrowNum() { return m_borrownum; }
int User::getRemainingBorrowNum() { return getBorrowLimit() - m_borrownum; }
int User::getAge() { return m_age; }
vector<User::BorrowRecord>& User::getBorrowRecords() { return m_borrowList; }

void User::setName(string name) { m_name = name; }
void User::setId(string id) { m_id = id; }
void User::setAge(int age) { m_age = age; }
void User::setBorrowNum(int borrownum) { m_borrownum = borrownum; }

bool User::hasBorrowedResource(Resource* resource)
{
    for (BorrowRecord& record : m_borrowList) {
        if (record.resource == resource) {
            return true;
        }
    }
    return false;
}

bool User::validateUser(string& message)
{
    if (m_name.empty() || m_id.empty()) {
        message = "姓名和用户编号不能为空。";
        return false;
    }
    if (m_age <= 0 || m_age > 150) {
        message = "年龄应在 1~150 之间。";
        return false;
    }
    message.clear();
    return true;
}

void User::display()
{
    cout << "用户类型: " << getRole() << '\n'
         << "姓名: " << m_name << '\n'
         << "编号: " << m_id << '\n'
         << "年龄: " << m_age << '\n'
         << "借阅额度: 最多 " << getBorrowLimit() << " 本\n"
         << "当前借阅: " << m_borrownum << '/' << getBorrowLimit()
         << "，剩余 " << getRemainingBorrowNum() << " 本\n";
}

bool User::borrowBook(Resource& resource)
{
    int limit = getBorrowLimit();
    if (m_borrownum >= limit) {
        cout << "借阅失败：" << getRole() << "最多可借 " << limit
             << " 本，当前已达到借阅上限。\n";
        return false;
    }
    if (!resource.borrow()) {
        cout << "借阅失败：该资源当前不可借。\n";
        return false;
    }

    BorrowRecord record;
    record.resource = &resource;
    record.borrowDate = currentDate();
    record.dueDate = currentDate(30);
    m_borrowList.push_back(record);
    ++m_borrownum;
    cout << getRole() << "借阅成功：" << resource.getTitle()
         << "，借期至 " << record.dueDate
         << "，剩余额度 " << getRemainingBorrowNum() << " 本。\n";
    return true;
}

bool User::returnBook(Resource& resource)
{
    for (auto it = m_borrowList.begin(); it != m_borrowList.end(); ++it) {
        if (it->resource != &resource) {
            continue;
        }
        if (!resource.returnRe()) {
            cout << "归还失败：资源状态异常。\n";
            return false;
        }

        int lateDays = overdueDays(*it);
        cout << "归还成功：" << resource.getTitle() << "。\n";
        if (resource.getCategory() != "纸质图书") {
            cout << "电子资源使用记录已移除，不产生逾期罚款。\n";
        }
        else if (lateDays > 0) {
            double fine = lateDays * 0.5;
            cout << "已逾期 " << lateDays << " 天，罚款 "
                 << fixed << setprecision(2) << fine
                 << " 元（按 0.50 元/天）。\n";
        }
        else {
            cout << "按期归还，无罚款。\n";
        }

        m_borrowList.erase(it);
        --m_borrownum;
        return true;
    }
    cout << "归还失败：该用户没有此资源的借阅记录。\n";
    return false;
}

void User::displayRecords()
{
    cout << "\n------ " << m_name << " 的借阅记录 ------\n";
    if (m_borrowList.empty()) {
        cout << "暂无借阅记录。\n";
        return;
    }

    int index = 1;
    for (BorrowRecord& record : m_borrowList) {
        int lateDays = overdueDays(record);
        cout << index++ << ". [" << record.resource->getCategory()
             << "] " << record.resource->getTitle() << '\n'
             << "   资源编号: " << record.resource->getId() << '\n'
             << "   借阅日期: " << record.borrowDate
             << "，应还日期: " << record.dueDate << '\n';
        if (record.resource->getCategory() == "纸质图书") {
            if (lateDays > 0) {
                cout << "   状态: 已逾期 " << lateDays
                     << " 天，预计罚款 " << fixed
                     << setprecision(2) << lateDays * 0.5 << " 元\n";
            }
            else {
                cout << "   状态: 借阅中，未逾期\n";
            }
        }
        else {
            cout << "   状态: 电子资源使用记录\n";
        }
    }
    cout << "--------------------------------\n";
}
