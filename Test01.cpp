#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "Book.h"
#include "ElecResource.h"
#include "Library.h"
#include "Student.h"
#include "Teacher.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

namespace {
void configureConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void title(string text)
{
    cout << "\n========== " << text << " ==========\n";
}

string readText(string prompt)
{
    while (true) {
        cout << prompt;
        string value;
        if (!getline(cin, value)) {
            throw runtime_error("输入流已结束。");
        }
        if (!value.empty() && value.find('|') == string::npos) {
            return value;
        }
        cout << "输入不能为空，也不能包含字符 |，请重新输入。\n";
    }
}

string readOptionalText(string prompt, string currentValue)
{
    while (true) {
        cout << prompt << "（当前: " << currentValue
             << "，直接回车保留）: ";
        string value;
        if (!getline(cin, value)) {
            throw runtime_error("输入流已结束。");
        }
        if (value.empty()) {
            return currentValue;
        }
        if (value.find('|') == string::npos) {
            return value;
        }
        cout << "输入不能包含字符 |，请重新输入。\n";
    }
}

int readInt(string prompt, int minimum, int maximum)
{
    while (true) {
        string text = readText(prompt);
        try {
            size_t used = 0;
            int value = stoi(text, &used);
            if (used == text.size() && value >= minimum && value <= maximum) {
                return value;
            }
        }
        catch (...) {
        }
        cout << "请输入 " << minimum << "~" << maximum
             << " 之间的整数。\n";
    }
}

int readOptionalInt(string prompt, int currentValue,
    int minimum, int maximum)
{
    while (true) {
        cout << prompt << "（当前: " << currentValue
             << "，直接回车保留）: ";
        string text;
        if (!getline(cin, text)) {
            throw runtime_error("输入流已结束。");
        }
        if (text.empty()) {
            return currentValue;
        }
        try {
            size_t used = 0;
            int value = stoi(text, &used);
            if (used == text.size() && value >= minimum && value <= maximum) {
                return value;
            }
        }
        catch (...) {
        }
        cout << "请输入 " << minimum << "~" << maximum
             << " 之间的整数。\n";
    }
}

double readDouble(string prompt, double minimum)
{
    while (true) {
        string text = readText(prompt);
        try {
            size_t used = 0;
            double value = stod(text, &used);
            if (used == text.size() && value >= minimum) {
                return value;
            }
        }
        catch (...) {
        }
        cout << "请输入不小于 " << minimum << " 的数字。\n";
    }
}

double readOptionalDouble(string prompt, double currentValue,
    double minimum)
{
    while (true) {
        cout << prompt << "（当前: " << currentValue
             << "，直接回车保留）: ";
        string text;
        if (!getline(cin, text)) {
            throw runtime_error("输入流已结束。");
        }
        if (text.empty()) {
            return currentValue;
        }
        try {
            size_t used = 0;
            double value = stod(text, &used);
            if (used == text.size() && value >= minimum) {
                return value;
            }
        }
        catch (...) {
        }
        cout << "请输入不小于 " << minimum << " 的数字。\n";
    }
}

bool validPhone(string phone)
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

string readPhone(string prompt)
{
    while (true) {
        string phone = readText(prompt);
        if (validPhone(phone)) {
            return phone;
        }
        cout << "手机号必须为 11 位数字。\n";
    }
}

string readOptionalPhone(string prompt, string currentValue)
{
    while (true) {
        string phone = readOptionalText(prompt, currentValue);
        if (validPhone(phone)) {
            return phone;
        }
        cout << "手机号必须为 11 位数字。\n";
    }
}

void addStudent(Library& library)
{
    title("新增学生");
    string name = readText("姓名: ");
    string id = readText("学号: ");
    int age = readInt("年龄: ", 1, 150);
    string department = readText("院系: ");
    string major = readText("专业: ");
    string className = readText("班级: ");
    string phone = readPhone("手机号: ");
    int year = readInt("入学年份: ", 2000, 2100);
    library.addUser(new Student(name, id, age, department, major,
        className, phone, year));
}

void addTeacher(Library& library)
{
    title("新增教师");
    string name = readText("姓名: ");
    string id = readText("工号: ");
    int age = readInt("年龄: ", 1, 150);
    string department = readText("院系: ");
    string titleText = readText("职称: ");
    string office = readText("办公室: ");
    string phone = readPhone("手机号: ");
    string direction = readText("研究方向: ");
    library.addUser(new Teacher(name, id, age, department, titleText,
        office, phone, direction));
}

void modifyUser(Library& library)
{
    title("修改用户");
    string id = readText("用户编号: ");
    User* user = library.findUserById(id);
    if (user == nullptr) {
        cout << "用户不存在。\n";
        return;
    }
    user->display();
    user->setName(readOptionalText("姓名", user->getName()));
    user->setAge(readOptionalInt("年龄", user->getAge(), 1, 150));

    if (auto* student = dynamic_cast<Student*>(user)) {
        student->setDepartment(
            readOptionalText("院系", student->getDepartment()));
        student->setMajor(readOptionalText("专业", student->getMajor()));
        student->setClassName(
            readOptionalText("班级", student->getClassName()));
        student->setPhone(
            readOptionalPhone("手机号", student->getPhone()));
        student->setEnrollmentYear(
            readOptionalInt("入学年份", student->getEnrollmentYear(),
                2000, 2100));
    }
    else if (auto* teacher = dynamic_cast<Teacher*>(user)) {
        teacher->setDepartment(
            readOptionalText("院系", teacher->getDepartment()));
        teacher->setTitle(
            readOptionalText("职称", teacher->getTitle()));
        teacher->setOffice(
            readOptionalText("办公室", teacher->getOffice()));
        teacher->setPhone(
            readOptionalPhone("手机号", teacher->getPhone()));
        teacher->setResearchDirection(
            readOptionalText("研究方向", teacher->getResearchDirection()));
    }
    cout << "用户信息修改完成。\n";
}

void userMenu(Library& library)
{
    while (true) {
        title("用户管理");
        cout << "1. 新增学生\n"
             << "2. 新增教师\n"
             << "3. 修改用户\n"
             << "4. 删除用户\n"
             << "5. 查看全部用户\n"
             << "0. 返回\n";
        int choice = readInt("请选择: ", 0, 5);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            addStudent(library);
        }
        else if (choice == 2) {
            addTeacher(library);
        }
        else if (choice == 3) {
            modifyUser(library);
        }
        else if (choice == 4) {
            library.deleteUser(readText("用户编号: "));
        }
        else if (choice == 5) {
            library.showAllUsers();
        }
    }
}

string readValidIsbn()
{
    while (true) {
        string isbn = readText("ISBN: ");
        if (Book::isValidIsbn(isbn)) {
            return isbn;
        }
        cout << "ISBN 校验失败，请输入合法的 ISBN-10 或 ISBN-13。\n";
    }
}

void addBook(Library& library)
{
    title("新增纸质图书");
    string titleText = readText("书名: ");
    string author = readText("作者: ");
    string publisher = readText("出版社: ");
    string isbn = readValidIsbn();
    int year = readInt("出版年份: ", 1, 2100);
    int pages = readInt("页数: ", 1, 100000);
    double price = readDouble("价格: ", 0.0);
    int copies = readInt("馆藏册数: ", 1, 999);
    string edition = readText("版次: ");
    string shelf = readText("馆藏位置: ");
    library.addResource(new Book(titleText, author, publisher, isbn,
        year, pages, price, copies, edition, shelf));
}

void addElectronicResource(Library& library)
{
    title("新增电子资源");
    string titleText = readText("资源名称: ");
    string author = readText("作者/制作者: ");
    string publisher = readText("出版单位: ");
    string id = readText("资源编号: ");
    int year = readInt("出版年份: ", 1, 2100);
    int pages = readInt("页数: ", 1, 100000);
    double price = readDouble("价格: ", 0.0);
    string format = readText("文件格式: ");
    string size = readText("文件大小: ");
    string platform = readText("访问平台: ");
    string language = readText("资源语言: ");
    library.addResource(new ElecResource(titleText, author, publisher, id,
        year, pages, price, format, size, platform, language));
}

void modifyResource(Library& library)
{
    title("修改资源");
    string id = readText("资源编号: ");
    Resource* resource = library.findResourceById(id);
    if (resource == nullptr) {
        cout << "资源不存在。\n";
        return;
    }
    resource->display();
    resource->setTitle(
        readOptionalText("书名/资源名", resource->getTitle()));
    resource->setAuthor(
        readOptionalText("作者/制作者", resource->getAuthor()));
    resource->setPublisher(
        readOptionalText("出版社/出版单位", resource->getPublisher()));
    resource->setYear(
        readOptionalInt("出版年份", resource->getYear(), 1, 2100));
    resource->setPages(
        readOptionalInt("页数", resource->getPages(), 1, 100000));
    resource->setPrice(
        readOptionalDouble("价格", resource->getPrice(), 0.0));

    if (auto* book = dynamic_cast<Book*>(resource)) {
        book->setEdition(
            readOptionalText("版次", book->getEdition()));
        book->setShelfLocation(
            readOptionalText("馆藏位置", book->getShelfLocation()));
    }
    else if (auto* electronic = dynamic_cast<ElecResource*>(resource)) {
        electronic->setFormat(
            readOptionalText("文件格式", electronic->getFormat()));
        electronic->setSize(
            readOptionalText("文件大小", electronic->getSize()));
        electronic->setPlatform(
            readOptionalText("访问平台", electronic->getPlatform()));
        electronic->setLanguage(
            readOptionalText("资源语言", electronic->getLanguage()));
    }
    cout << "资源信息修改完成。\n";
}

void adjustBookCopies(Library& library)
{
    title("调整纸质图书库存");
    string id = readText("ISBN: ");
    Book* book = dynamic_cast<Book*>(library.findResourceById(id));
    if (book == nullptr) {
        cout << "未找到该纸质图书。\n";
        return;
    }
    cout << "当前可借册数: " << book->getAvailableCopies() << '\n'
         << "1. 增加库存\n"
         << "2. 减少库存\n";
    int action = readInt("请选择: ", 1, 2);
    int amount = readInt("调整册数: ", 1, 999);
    int delta = action == 1 ? amount : -amount;
    if (!book->adjustCopies(delta)) {
        cout << "调整失败：可借库存不能小于 0。\n";
        return;
    }
    cout << "库存调整成功，当前可借 "
         << book->getAvailableCopies() << " 册。\n";
}

void resourceMenu(Library& library)
{
    while (true) {
        title("资源管理");
        cout << "1. 新增纸质图书\n"
             << "2. 新增电子资源\n"
             << "3. 修改资源\n"
             << "4. 删除资源\n"
             << "5. 增加/减少纸质图书库存\n"
             << "6. 查看全部资源\n"
             << "0. 返回\n";
        int choice = readInt("请选择: ", 0, 6);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            addBook(library);
        }
        else if (choice == 2) {
            addElectronicResource(library);
        }
        else if (choice == 3) {
            modifyResource(library);
        }
        else if (choice == 4) {
            library.deleteResource(readText("资源编号: "));
        }
        else if (choice == 5) {
            adjustBookCopies(library);
        }
        else if (choice == 6) {
            library.showAllResources();
        }
    }
}

void queryMenu(Library& library)
{
    while (true) {
        title("查询信息");
        cout << "1. 按资源编号查询\n"
             << "2. 按书名/作者/出版社关键字查询\n"
             << "3. 按用户编号查询\n"
             << "4. 查询用户借阅记录\n"
             << "0. 返回\n";
        int choice = readInt("请选择: ", 0, 4);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            Resource* resource =
                library.findResourceById(readText("资源编号: "));
            if (resource != nullptr) {
                resource->display();
            }
            else {
                cout << "资源不存在。\n";
            }
        }
        else if (choice == 2) {
            auto matches =
                library.searchResources(readText("查询关键字: "));
            if (matches.empty()) {
                cout << "没有匹配的资源。\n";
            }
            for (Resource* resource : matches) {
                resource->display();
                cout << '\n';
            }
        }
        else if (choice == 3) {
            User* user = library.findUserById(readText("用户编号: "));
            if (user != nullptr) {
                user->display();
            }
            else {
                cout << "用户不存在。\n";
            }
        }
        else if (choice == 4) {
            User* user = library.findUserById(readText("用户编号: "));
            if (user != nullptr) {
                user->displayRecords();
            }
            else {
                cout << "用户不存在。\n";
            }
        }
    }
}

void borrowMenu(Library& library)
{
    while (true) {
        title("借阅/归还管理");
        cout << "1. 借书或下载电子资源\n"
             << "2. 归还资源\n"
             << "3. 查看用户借阅记录\n"
             << "0. 返回\n";
        int choice = readInt("请选择: ", 0, 3);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            string userId = readText("用户编号: ");
            string resourceId = readText("资源编号: ");
            library.lendById(userId, resourceId);
        }
        else if (choice == 2) {
            string userId = readText("用户编号: ");
            string resourceId = readText("资源编号: ");
            library.returnById(userId, resourceId);
        }
        else if (choice == 3) {
            User* user =
                library.findUserById(readText("用户编号: "));
            if (user != nullptr) {
                user->displayRecords();
            }
            else {
                cout << "用户不存在。\n";
            }
        }
    }
}
}

int main()
{
    configureConsole();
    try{
        Library library;
        library.loadAll();
        if (!library.hasData()) {
            library.seedSampleData();
        }

        while (true) {
            title("图书借阅管理系统");
            cout << "1. 用户管理\n"
                 << "2. 资源管理\n"
                 << "3. 借阅/归还管理\n"
                 << "4. 查询信息\n"
                 << "5. 显示全部数据\n"
                 << "6. 保存数据\n"
                 << "0. 保存并退出\n";
            int choice = readInt("请选择: ", 0, 6);
            if (choice == 0) {
                library.saveAll();
                break;
            }
            if (choice == 1) {
                userMenu(library);
            }
            else if (choice == 2) {
                resourceMenu(library);
            }
            else if (choice == 3) {
                borrowMenu(library);
            }
            else if (choice == 4) {
                queryMenu(library);
            }
            else if (choice == 5) {
                library.showAllUsers();
                library.showAllResources();
            }
            else if (choice == 6) {
                library.saveAll();
            }
        }
    }
    catch (exception& error) {
        cerr << "程序结束：" << error.what() << '\n';
        return 1;
    }
    return 0;
}
