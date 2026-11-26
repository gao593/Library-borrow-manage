#include "Library.h"

#include "Book.h"
#include "ElecResource.h"
#include "FileIO.h"
#include "Student.h"
#include "Teacher.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

namespace {
template <typename T>
T* findByIdIn(vector<T*>& items, string id)
{
    for (T* item : items) {
        if (item != nullptr && item->getId() == id) {
            return item;
        }
    }
    return nullptr;
}

string toLowerCopy(string value)
{
    transform(value.begin(), value.end(), value.begin(),
        [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return value;
}
}

Library::Library()
{
}

Library::~Library()
{
    clear();
}

void Library::clear()
{
    for (Resource* resource : m_resources) {
        delete resource;
    }
    m_resources.clear();
    for (User* user : m_users) {
        delete user;
    }
    m_users.clear();
}

bool Library::addResource(Resource* resource)
{
    if (resource == nullptr) {
        return false;
    }
    string message;
    if (!resource->validate(message)) {
        cout << "添加失败：" << message << '\n';
        delete resource;
        return false;
    }
    if (findResourceById(resource->getId()) != nullptr) {
        cout << "添加失败：资源编号已存在。\n";
        delete resource;
        return false;
    }
    m_resources.push_back(resource);
    cout << "资源添加成功。\n";
    return true;
}

bool Library::addUser(User* user)
{
    if (user == nullptr) {
        return false;
    }
    string message;
    if (!user->validateUser(message)) {
        cout << "添加失败：" << message << '\n';
        delete user;
        return false;
    }
    if (findUserById(user->getId()) != nullptr) {
        cout << "添加失败：用户编号已存在。\n";
        delete user;
        return false;
    }
    m_users.push_back(user);
    cout << "用户添加成功。\n";
    return true;
}

Resource* Library::findResourceById(string id)
{
    return findByIdIn(m_resources, id);
}

User* Library::findUserById(string id)
{
    return findByIdIn(m_users, id);
}

vector<Resource*> Library::searchResources(string keyword)
{
    string target = toLowerCopy(keyword);
    vector<Resource*> result;
    for (Resource* resource : m_resources) {
        if (toLowerCopy(resource->getTitle()).find(target) != string::npos ||
            toLowerCopy(resource->getAuthor()).find(target) != string::npos ||
            toLowerCopy(resource->getPublisher()).find(target) != string::npos ||
            toLowerCopy(resource->getId()).find(target) != string::npos) {
            result.push_back(resource);
        }
    }
    return result;
}

bool Library::deleteResource(string id)
{
    Resource* target = findResourceById(id);
    if (target == nullptr) {
        cout << "删除失败：资源不存在。\n";
        return false;
    }
    for (User* user : m_users) {
        if (user->hasBorrowedResource(target)) {
            cout << "删除失败：资源仍有借阅/使用记录，请先归还。\n";
            return false;
        }
    }
    auto it = find(m_resources.begin(), m_resources.end(), target);
    delete target;
    m_resources.erase(it);
    cout << "资源已删除。\n";
    return true;
}

bool Library::deleteUser(string id)
{
    User* target = findUserById(id);
    if (target == nullptr) {
        cout << "删除失败：用户不存在。\n";
        return false;
    }
    if (!target->getBorrowRecords().empty()) {
        cout << "删除失败：该用户仍有未归还资源，请先办理归还。\n";
        return false;
    }
    auto it = find(m_users.begin(), m_users.end(), target);
    delete target;
    m_users.erase(it);
    cout << "用户已删除。\n";
    return true;
}

bool Library::lendById(string userId, string resourceId)
{
    User* user = findUserById(userId);
    if (user == nullptr) {
        cout << "借阅失败：用户不存在。\n";
        return false;
    }
    Resource* resource = findResourceById(resourceId);
    if (resource == nullptr) {
        cout << "借阅失败：资源不存在。\n";
        return false;
    }
    return user->borrowBook(*resource);
}

bool Library::returnById(string userId, string resourceId)
{
    User* user = findUserById(userId);
    if (user == nullptr) {
        cout << "归还失败：用户不存在。\n";
        return false;
    }
    Resource* resource = findResourceById(resourceId);
    if (resource == nullptr) {
        cout << "归还失败：资源不存在。\n";
        return false;
    }
    return user->returnBook(*resource);
}

vector<Resource*>& Library::getResources() { return m_resources; }
vector<User*>& Library::getUsers() { return m_users; }
bool Library::hasData() { return !m_resources.empty() || !m_users.empty(); }

void Library::showAllResources()
{
    if (m_resources.empty()) {
        cout << "馆内暂无资源。\n";
        return;
    }
    cout << "\n========== 全部资源 ==========\n";
    int index = 1;
    for (Resource* resource : m_resources) {
        cout << "\n资源 " << index++ << '\n';
        resource->display();
    }
    cout << "==============================\n";
}

void Library::showAllUsers()
{
    if (m_users.empty()) {
        cout << "系统中暂无用户。\n";
        return;
    }
    cout << "\n========== 全部用户 ==========\n";
    int index = 1;
    for (User* user : m_users) {
        cout << "\n用户 " << index++ << '\n';
        user->display();
    }
    cout << "==============================\n";
}

bool Library::saveAll()
{
    ofstream resourceFile("resource.txt", ios::trunc);
    if (!resourceFile) {
        cout << "保存失败：无法打开 resource.txt。\n";
        return false;
    }
    resourceFile << m_resources.size() << '\n';
    for (Resource* resource : m_resources) {
        resource->saveToFile(resourceFile);
    }
    if (!resourceFile) {
        cout << "保存失败：写入资源文件时发生错误。\n";
        return false;
    }

    ofstream userFile("user.txt", ios::trunc);
    if (!userFile) {
        cout << "保存失败：无法打开 user.txt。\n";
        return false;
    }
    userFile << m_users.size() << '\n';
    for (User* user : m_users) {
        user->saveToFile(userFile);
    }
    if (!userFile) {
        cout << "保存失败：写入用户文件时发生错误。\n";
        return false;
    }
    cout << "全部数据保存成功。\n";
    return true;
}

bool Library::loadAll()
{
    clear();
    bool loadedAny = false;

    ifstream resourceFile("resource.txt");
    if (resourceFile) {
        loadedAny = true;
        string countLine;
        getline(resourceFile, countLine);
        int count = 0;
        try {
            count = countLine.empty() ? 0 : stoi(countLine);
        }
        catch (...) {
            count = 0;
        }

        for (int i = 0; i < count && resourceFile; ++i) {
            int type = readIntField(resourceFile, -1);
            Resource* resource = nullptr;
            if (type == 0) {
                resource = new Book();
            }
            else if (type == 1) {
                resource = new ElecResource();
            }
            if (resource == nullptr) {
                string ignored;
                getline(resourceFile, ignored);
                continue;
            }
            resource->loadFromFile(resourceFile);
            if (!resourceFile || findResourceById(resource->getId()) != nullptr) {
                delete resource;
                continue;
            }
            m_resources.push_back(resource);
        }
        resourceFile.close();
    }

    ifstream userFile("user.txt");
    if (userFile) {
        loadedAny = true;
        string countLine;
        getline(userFile, countLine);
        int count = 0;
        try {
            count = countLine.empty() ? 0 : stoi(countLine);
        }
        catch (...) {
            count = 0;
        }

        for (int i = 0; i < count && userFile; ++i) {
            int type = readIntField(userFile, -1);
            User* user = nullptr;
            if (type == 2) {
                user = new Student();
            }
            else if (type == 3) {
                user = new Teacher();
            }
            if (user == nullptr) {
                string ignored;
                getline(userFile, ignored);
                continue;
            }
            user->loadFromFile(userFile, m_resources);
            if (!userFile || user->getId().empty() ||
                findUserById(user->getId()) != nullptr) {
                delete user;
                continue;
            }
            m_users.push_back(user);
        }
        userFile.close();
    }

    if (loadedAny) {
        cout << "已读取资源 " << m_resources.size()
             << " 条，用户 " << m_users.size() << " 条。\n";
    }
    else {
        cout << "未找到存档文件，将从空图书馆开始。\n";
    }
    return loadedAny;
}

void Library::seedSampleData()
{
    addUser(new Student("张三", "5120257430", 19, "计算机学院",
        "软件工程", "软工2501", "13800000001", 2025));
    addUser(new Teacher("李四", "T20260001", 40, "计算机学院",
        "教授", "东区实验楼301", "13800000002", "软件工程"));
    addResource(new Book("C++ Primer Plus", "Stephen Prata",
        "人民邮电出版社", "978-7-121-15535-2", 2013, 1024, 99.0,
        3, "第6版", "A区-01-03"));
    addResource(new Book("深入理解计算机系统", "布莱恩特",
        "机械工业出版社", "978-7-111-64124-7", 2016, 737, 139.0,
        2, "第3版", "A区-02-01"));
    addResource(new ElecResource("算法导论", "托马斯",
        "机械工业出版社", "E-978-7-111-79136-2", 2013, 780, 118.0,
        "PDF", "15MB", "校园数字图书馆", "中文"));
    saveAll();
    cout << "已建立演示数据，可直接测试借书、还书和借阅记录。\n";
}
