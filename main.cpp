#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <vector>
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

// 显示系统主菜单。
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
// 清理当前输入行剩余内容，避免影响后续输入。
void discardLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
// 显示读者列表并按编号查找读者。
Reader* chooseReader(ReaderManager& manager) {
    manager.showAll();
    cout << "请输入读者编号（学号/工号均可）：";
    string id;
    cin >> id;
    Reader* reader = manager.findById(id);
    if (!reader) cout << "未找到读者！" << endl;
    return reader;
}

// 收集读者信息并添加学生或教师档案。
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

// 查找并修改读者的基本信息和借阅上限。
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

// 处理管理员的读者管理菜单操作。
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
//定义一个结构体来保存账号信息，包括角色、用户名和密码    
struct Account {
    string role;
    string username;
    string password;
};

void editResource(Library& lib);//

// 将所有账号写入账号文件。.....
bool saveAccounts(const vector<Account>& accounts) {
    // 文件输出流：将账号写入 account_data.txt
    ofstream output("account_data.txt", ios::out | ios::trunc);
    if (!output) return false;
    output << "ACCOUNTS 1 " << accounts.size() << '\n';
    for (size_t i = 0; i < accounts.size(); ++i)
        output << quoted(accounts[i].role) << ' ' << quoted(accounts[i].username)
            << ' ' << quoted(accounts[i].password) << '\n';
    return static_cast<bool>(output);
}

// 从账号文件读取并校验账号数据。
bool loadAccounts(vector<Account>& accounts) {
    // 文件输入流：从 account_data.txt 读取账号
    ifstream input("account_data.txt");
    if (!input) return false;
    string token;
    int version = 0;
    size_t count = 0;
    if (!(input >> token >> version >> count) || token != "ACCOUNTS" || version != 1)
        return false;
    vector<Account> loaded;
    for (size_t i = 0; i < count; ++i) {
        Account account;
        if (!(input >> quoted(account.role) >> quoted(account.username)
            >> quoted(account.password)) || account.username.empty() || account.password.empty())
            return false;
        loaded.push_back(account);
    }
    accounts.swap(loaded);
    return true;
}

// 将资源、读者档案和当前借阅记录写入同一个数据文件。
bool saveLibraryData(const Library& library, const ReaderManager& readers) {
    // 文件输出流：通过 ostream 接口保存资源、读者和借阅记录
    ofstream output("library_data.txt", ios::out | ios::trunc);
    return output && library.save(output) && readers.save(output);
}

// 首次运行时创建并保存管理员账号。
bool createFirstAdmin(vector<Account>& accounts) {
    Account admin;
    admin.role = "ADMIN";
    cout << "首次运行，请创建管理员账号。\n管理员用户名：";
    getline(cin >> ws, admin.username);
    cout << "管理员密码：";
    getline(cin, admin.password);
    if (admin.username.empty() || admin.password.empty()) {
        cout << "用户名和密码不能为空。\n";
        return false;
    }
    accounts.push_back(admin);
    if (!saveAccounts(accounts)) {
        accounts.clear();
        cout << "账号文件 account_data.txt 保存失败。\n";
        return false;
    }
    cout << "管理员账号创建成功。\n";
    return true;
}

bool registerReader(Library& library, ReaderManager& readers, vector<Account>& accounts) {//这个函数用于注册新的读者账号，返回是否成功
    int type = 0;
    cout << "请选择注册身份：1.学生  2.教师：";
    if (!(cin >> type) || (type != 1 && type != 2)) {
        cin.clear(); discardLine(); cout << "选择无效。\n"; return false;
    }
    discardLine();
    Account account;
    account.role = type == 1 ? "STUDENT" : "TEACHER";
    cout << (type == 1 ? "学号：" : "工号：");
    getline(cin, account.username);
    string name, department;
    cout << "姓名："; getline(cin, name);
    cout << "院系："; getline(cin, department);
    cout << "设置密码："; getline(cin, account.password);
    if (!Reader::isValidReaderNumber(account.username) || name.empty()
        || department.empty() || account.password.empty()) {
        cout << "注册信息无效，请检查学号/工号、姓名、院系和密码。\n";
        return false;
    }
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i].role == account.role && accounts[i].username == account.username) {
            cout << "该账号已经注册。\n";
            return false;
        }
    }

    const string readerKey = (type == 1 ? "student:" : "teacher:") + account.username;
    Reader* existing = readers.findById(readerKey);
    bool addedReader = false;
    if (existing) {
        if (existing->getReaderType() != account.role || existing->getName() != name) {
            cout << "该编号的读者已存在，请核对编号和姓名。\n";
            return false;
        }
    } else if (type == 1) {
        if (!readers.addStudent(name, account.username, department)) return false;
        addedReader = true;
    } else if (!readers.addTeacher(name, account.username, department)) {
        return false;
    } else {
        addedReader = true;
    }

    accounts.push_back(account);
    if (!saveAccounts(accounts)) {
        accounts.pop_back();
        cout << "账号文件 account_data.txt 保存失败。\n";
        return false;
    }
    if (!saveLibraryData(library, readers)) {
        accounts.pop_back();
        saveAccounts(accounts);
        if (addedReader) {
            readers.removeById(readerKey);
            saveLibraryData(library, readers);
        }
        cout << "读者资料文件 library_data.txt 保存失败。\n";
        return false;
    }
    cout << "注册成功，现在可以登录了。\n";
    return true;
}

// 根据身份、用户名和密码验证登录账号。
bool authenticate(const vector<Account>& accounts, Account& signedIn) {
    int type = 0;
    cout << "请选择登录身份：1.管理员  2.学生  3.教师：";
    if (!(cin >> type) || type < 1 || type > 3) {
        cin.clear(); discardLine(); cout << "选择无效。\n"; return false;
    }
    discardLine();
    const string role = type == 1 ? "ADMIN" : type == 2 ? "STUDENT" : "TEACHER";
    while (true) {
        string username, password;
        cout << "用户名/学号/工号（输入 0 返回）：";
        getline(cin, username);
        if (username == "0") return false;
        cout << "密码：";
        getline(cin, password);
		for (size_t i = 0; i < accounts.size(); ++i) {//遍历所有账户，检查输入的用户名和密码是否匹配
            if (accounts[i].role == role && accounts[i].username == username
                && accounts[i].password == password) {
                signedIn = accounts[i];
				return true;//类型、用户名和密码都匹配，登录成功 
            }
        }
        cout << "登录失败，请重新输入；输入 0 可返回登录菜单。\n";
    }
}

// 运行读者菜单，提供查询、借阅、归还和查看借阅功能。
void readerSession(Library& library, Reader* reader) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n读者菜单：1.查看资源  2.搜索资源  3.借阅  4.归还"
            << "  5.我的借阅  0.退出登录\n请选择：";
        if (!(cin >> choice)) { cin.clear(); discardLine(); cout << "输入无效。\n"; continue; }
        string id, keyword;
        switch (choice) {
        case 1: library.showAll(); break;
        case 2: cout << "搜索关键词："; cin >> keyword; library.searchByKeyword(keyword); break;
        case 3:
            cout << "资源编号："; cin >> id;
            reader->borrow(library.findById(id));
            break;
        case 4:
            cout << "资源编号："; cin >> id;
            reader->giveBack(library.findById(id));
            break;
        case 5: reader->showBorrowed(); break;
        case 0: break;
        default: cout << "选择无效。\n";
        }
    }
}

// 运行管理员菜单，提供资源和读者管理功能。
void adminSession(Library& library, ReaderManager& readers) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n管理员菜单：1.查看资源  2.按编号查询  3.新增资源  4.修改资源"
            << "  5.增加库存  6.减少库存  7.删除资源  8.读者管理"
            << "  9.全部借阅记录  10.逾期记录  0.退出登录\n请选择：";
        if (!(cin >> choice)) { cin.clear(); discardLine(); cout << "输入无效。\n"; continue; }
        string id, keyword;
        int n;
        switch (choice) {
        case 1: library.showAll(); break;
        case 2: cout << "资源编号："; cin >> id; library.showOne(id); break;
        case 3: doAdd(library); break;
        case 4: editResource(library); break;
        case 5: cout << "资源编号和增加数量："; cin >> id >> n; library.increaseStock(id, n); break;
        case 6: cout << "资源编号和减少数量："; cin >> id >> n; library.decreaseStock(id, n); break;
        case 7: cout << "资源编号："; cin >> id; library.removeById(id); break;
        case 8: manageReaders(readers); break;
        case 9: readers.showAllBorrowed(); break;
        case 10: readers.showOverdue(); break;
        case 0: break;
        default: cout << "选择无效。\n";
        }
    }
}

// 按资源编号修改资源通用字段及对应类型的专有字段。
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

// 程序入口：加载数据、处理登录与注册，并在退出时保存数据。
int main() {
    Library lib;
    ReaderManager readers;
    ifstream input("library_data.txt");
    if (input && lib.load(input)) {
        if (!readers.load(input, lib))
            cout << "借阅记录读取失败，将从空读者记录开始。\n";
        else
            cout << "已从 library_data.txt 读取数据。\n";
    } else {
        lib.addDefaultResources();
    }

    vector<Account> accounts;
    ifstream accountFile("account_data.txt");
    if (accountFile) {
        accountFile.close();
        if (!loadAccounts(accounts)) {
            cout << "账号文件 account_data.txt 格式错误或无法读取。\n";
            return 1;
        }
    }
    if (accounts.empty() && !createFirstAdmin(accounts)) return 1;

    int choice = -1;
    while (choice != 0) {
        cout << "\n图书馆系统：1.登录  2.学生/教师注册  0.退出\n请选择：";
        if (!(cin >> choice)) { cin.clear(); discardLine(); cout << "输入无效。\n"; continue; }
        if (choice == 1) {
            Account signedIn;
            if (!authenticate(accounts, signedIn)) continue;
            if (signedIn.role == "ADMIN") {
                adminSession(lib, readers);
            } else {
                const string key = (signedIn.role == "STUDENT" ? "student:" : "teacher:")
                    + signedIn.username;
                Reader* reader = readers.findById(key);
                if (reader) readerSession(lib, reader);
                else cout << "未找到对应读者资料，请联系管理员。\n";
            }
        } else if (choice == 2) {
            registerReader(lib, readers, accounts);
        } else if (choice != 0) {
            cout << "选择无效。\n";
        }
    }

    ofstream output("library_data.txt", ios::out | ios::trunc);
    if (!output || !lib.save(output) || !readers.save(output))
        cout << "图书馆数据保存失败。\n";
    else
        cout << "数据已保存到 library_data.txt。\n";
    return 0;
}
