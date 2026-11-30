#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include "Resource.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"
#include "Library.h"
#include "Reader.h"
#include "Student.h"
#include "Teacher.h"
#include "ReaderManager.h"
#include "ReaderManager.h"
using namespace std;

void showMenu() {
    cout << endl;
    cout << "===== 图书馆借阅管理系统 =====" << endl;
    cout << " 1. 显示所有资源    2. 按编号查看" << endl;
    cout << " 3. 新增资源        4. 修改资源" << endl;
    cout << " 5. 增加馆藏        6. 减少馆藏" << endl;
    cout << " 7. 删除资源        8. 借阅" << endl;
    cout << " 9. 归还           10. 我的借阅" << endl;
    cout << "11. 读者管理        0. 退出" << endl;
    cout << "========================================" << endl;
    cout << "请输入选项：";
}

void doAdd(Library& lib) {//新增资源
    cout << "类型：1=图书 2=杂志 3=电子 请选择：";
	int t; cin >> t; cin.ignore();// t是资源类型，1表示图书，2表示杂志，3表示电子资源
    string id, title, pub; double price; int stock = 0;
    cout << "编号(13位数字)："; cin >> id; cin.ignore();
    cout << "名称："; getline(cin, title);
    cout << "出版社："; getline(cin, pub);
    cout << "价格："; cin >> price;
    if (t != 3) {
        cout << "馆藏数量："; cin >> stock; cin.ignore();
    } else {
        cin.ignore();
        cout << "电子资源为无限馆藏，无需输入数量。" << endl;
    }
    if (t == 1) {
        string isbn, author; int pages;
        cout << "ISBN："; getline(cin, isbn);
        cout << "作者："; getline(cin, author);
        cout << "页数："; cin >> pages; cin.ignore();
        lib.addResource(new Book(id, title, pub, price, stock, isbn, author, pages));
    }
    else if (t == 2) {
        int issueNo; string period;
        cout << "期号："; cin >> issueNo; cin.ignore();
        cout << "周期："; getline(cin, period);
        lib.addResource(new Magazine(id, title, pub, price, stock, issueNo, period));
    }
    else if (t == 3) {
        string url, format;
        cout << "格式："; getline(cin, format);
        cout << "链接："; getline(cin, url);
        lib.addResource(new EResource(id, title, pub, price, stock, url, format));
    }
    else cout << "无效类型！" << endl;
}
void discardLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
Reader* chooseReader(ReaderManager& manager) {
    manager.showAll();
    cout << "请输入读者编号（学号/工号均可）：";
    string id;
    cin >> id;
    Reader* reader = manager.findById(id);
    if (!reader) cout << "未找到读者！" << endl;
    return reader;
}

void addReader(ReaderManager& manager) {
    int type, maxBorrow;
    string id, name, department;
    cout << "类型：1=学生 2=教师：";
    if (!(cin >> type) || (type != 1 && type != 2)) {
        cin.clear(); discardLine(); cout << "类型无效！" << endl; return;
    }
    discardLine();
    cout << (type == 1 ? "学号：" : "工号："); getline(cin, id);
    cout << "姓名："; getline(cin, name);
    cout << "院系："; getline(cin, department);
    cout << "最大借阅数量：";
    if (!(cin >> maxBorrow)) { cin.clear(); discardLine(); cout << "数量无效！" << endl; return; }
    discardLine();
    if (type == 1) manager.addStudent(name, id, department, maxBorrow);
    else manager.addTeacher(name, id, department, maxBorrow);
}

void editReader(ReaderManager& manager) {
    Reader* reader = chooseReader(manager);
    if (!reader) return;
    string id, name, department;
    int maxBorrow;
    cout << "新姓名："; getline(cin >> ws, name);
    cout << "新院系："; getline(cin, department);
    cout << "新最大借阅数量：";
    if (!(cin >> maxBorrow) || maxBorrow < 1 || maxBorrow > 50) {
        cin.clear(); discardLine(); cout << "数量应为 1~50，未修改。" << endl; return;
    }
    discardLine();
    cout << (reader->getReaderType() == "STUDENT" ? "新学号：" : "新工号：");
    getline(cin, id);
    string key = reader->getReaderType() == "STUDENT" ? "student:" + id : "teacher:" + id;
    if (name.empty() || department.empty() || !Reader::isValidReaderNumber(id) || manager.hasId(key, reader)) {
        cout << "信息无效或编号已存在，未修改。" << endl; return;
    }
    reader->setName(name);
    reader->setDepartment(department);
    reader->setNumber(id);
    reader->setMaxBorrow(maxBorrow);
    cout << "读者信息已修改。" << endl;
}

void manageReaders(ReaderManager& manager) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n1. 添加  2. 修改  3. 删除  4. 查看全部  5. 按编号查看  0. 返回：";
        if (!(cin >> choice)) { cin.clear(); discardLine(); cout << "请输入数字！" << endl; continue; }
        switch (choice) {
        case 1: addReader(manager); break;
        case 2: editReader(manager); break;
        case 3: {
            cout << "请输入要删除的读者编号：";
            string id; cin >> id; manager.removeById(id); break;
        }
        case 4: manager.showAll(); break;
        case 5: {
            cout << "请输入读者编号：";
            string id; cin >> id; manager.showOne(id); break;
        }
        case 0: break;
        default: cout << "无效选项！" << endl;
        }
    }
}

void editResource(Library& lib) {
    string oldId;
    cout << "要修改的资源编号："; cin >> oldId; discardLine();
    Resource* resource = lib.findById(oldId);
    if (!resource) { cout << "未找到资源！" << endl; return; }
    string id, title, publisher;
    double price;
    cout << "新编号(13位数字)："; cin >> id; discardLine();
    cout << "新名称："; getline(cin, title);
    cout << "新出版社："; getline(cin, publisher);
    cout << "新价格：";
    if (!(cin >> price) || price < 0) { cin.clear(); discardLine(); cout << "价格无效，未修改。" << endl; return; }
    discardLine();
    int stock = resource->getTotalStock();
    if (resource->hasLimitedStock()) {
        cout << "新馆藏数量（至少为已借数量 " << resource->getBorrowedStock() << "）：";
        if (!(cin >> stock) || stock < resource->getBorrowedStock()) {
            cin.clear(); discardLine(); cout << "馆藏数量无效，未修改。" << endl; return;
        }
        discardLine();
    }
    Book* book = dynamic_cast<Book*>(resource);
    Magazine* magazine = dynamic_cast<Magazine*>(resource);
    EResource* electronic = dynamic_cast<EResource*>(resource);
    string isbn, author, period, url, format;
    int pages = 0, issueNo = 0;
    if (book) {
        cout << "新ISBN："; getline(cin, isbn);
        cout << "新作者："; getline(cin, author);
        cout << "新页数：";
        if (!(cin >> pages) || pages < 0) { cin.clear(); discardLine(); cout << "页数无效，未修改。" << endl; return; }
        discardLine();
    } else if (magazine) {
        cout << "新期号：";
        if (!(cin >> issueNo)) { cin.clear(); discardLine(); cout << "期号无效，未修改。" << endl; return; }
        discardLine(); cout << "新周期："; getline(cin, period);
    } else if (electronic) {
        cout << "新格式："; getline(cin, format);
        cout << "新链接："; getline(cin, url);
    }
    if (lib.hasId(id, resource)) { cout << "编号已存在，未修改。" << endl; return; }
    if (!resource->setId(id) || !resource->setPrice(price) || !resource->setTotalStock(stock)) {
        cout << "资源信息无效，未修改。" << endl; return;
    }
    resource->setTitle(title); resource->setPublisher(publisher);
    if (book) { book->setIsbn(isbn); book->setAuthor(author); book->setPages(pages); }
    else if (magazine) { magazine->setIssueNo(issueNo); magazine->setPeriod(period); }
    else if (electronic) { electronic->setFormat(format); electronic->setUrl(url); }
    cout << "资源信息已修改。" << endl;
}

int main() {
    Library lib;
    ReaderManager readers;
    bool loaded = false;
    ifstream input("library_data.txt");
	if (input && lib.load(input)) {//ifstream是输入文件流，input是ifstream类的对象，表示从文件中读取数据。lib.load(input)是Library类的成员函数，表示从输入流中加载图书馆资源数据    
        loaded = true;
        if (!readers.load(input, lib)) {
            cout << "借阅记录读取失败，将从空借阅记录开始。" << endl;
            if (readers.size() == 0) {
                readers.addStudent("小王", "20240101", "计算机学院", 3);
                readers.addTeacher("李老师", "T1001", "数学学院", 8);
            }
        } else
            cout << "已从 library_data.txt 读取数据。" << endl;
    }
    if (!loaded) {
        lib.addDefaultResources();
        readers.addStudent("小王", "20240101", "计算机学院", 3);
        readers.addTeacher("李老师", "T1001", "数学学院", 8);
    }
    readers.showAll();
    int op = -1;
    while (op != 0) {
        showMenu();
        cin >> op;
        if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "请输入数字！" << endl; continue; }
        string id; int n;
        switch (op) {
        case 1:lib.showAll(); break;
        case 2:cout << "编号："; cin >> id; lib.showOne(id); break;
        case 3:doAdd(lib); break;
        case 4:editResource(lib); break;
        case 5:cout << "编号："; cin >> id; cout << "增加："; cin >> n; lib.increaseStock(id, n); break;
        case 6:cout << "编号："; cin >> id; cout << "减少："; cin >> n; lib.decreaseStock(id, n); break;
        case 7:cout << "编号："; cin >> id; lib.removeById(id); break;
        case 8: {
            Reader* reader = chooseReader(readers);
            if (reader) { cout << "编号："; cin >> id; reader->borrow(lib.findById(id)); }
            break;
        }
        case 9: {
            Reader* reader = chooseReader(readers);
            if (reader) { cout << "编号："; cin >> id; reader->giveBack(lib.findById(id)); }
            break;
        }
        case 10: {
            Reader* reader = chooseReader(readers);
            if (reader) reader->showBorrowed();
            break;
        }
        case 11:manageReaders(readers); break;
        case 0:cout << "谢谢！" << endl; break;
        default:cout << "无效选项！" << endl;
        }
    }
    ofstream output("library_data.txt", ios::out | ios::trunc);
    if (!output || !lib.save(output) || !readers.save(output))
        cout << "数据保存失败！" << endl;
    else
        cout << "数据已保存到 library_data.txt。" << endl;
    return 0;
}
