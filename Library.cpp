//多态
#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"
#include <iomanip>
#include <istream>
#include <ostream>

// 析构时释放图书馆持有的资源对象。
Library::~Library() {
    clear();
}
// 删除所有资源并清空资源列表。
void Library::clear() {
    for (size_t i = 0; i < resources.size(); i++)delete resources[i];
    resources.clear();
}
// 添加资源，并拒绝空指针或重复编号。
bool Library::addResource(Resource* r) {
    if (!r) return false;
    if (findById(r->getId())) {
        cout << "编号已存在，不能重复添加：" << r->getId() << endl;
        delete r;
        return false;
    }
    resources.push_back(r);
    cout << "新增资源：《" << r->getTitle() << "》" << endl;
    return true;
}
// 添加首次运行时使用的示例资源。
void Library::addDefaultResources() {
    addResource(new Book("9787115568060", "C++程序设计教程", "人民邮电出版社",
        49.5, 3, "9787115568060", "谭浩强", 380));
    addResource(new Book("9787040528706", "数据结构(C++版)", "高等教育出版社",
        38.0, 2, "9787040528706", "严蔚敏", 320));
    addResource(new Magazine("9771002411001", "计算机学报", "中国计算机学会",
        60.0, 5, 10, "月刊"));
    addResource(new EResource("9787894871234", "C++在线慕课", "清华大学出版社",
        0.0, 10, "https://example.com/cpp", "MP4"));
}
// 按资源编号查找资源，未找到时返回空指针。
Resource* Library::findById(string id) {
    for (size_t i = 0; i < resources.size(); i++)
        if (resources[i]->getId() == id)return resources[i];
    return nullptr;
}
// 检查编号是否已被其他资源使用。
bool Library::hasId(string id, const Resource* except) const {
    for (size_t i = 0; i < resources.size(); i++)
        if (resources[i] != except && resources[i]->getId() == id) return true;
    return false;
}
// 增加有限库存资源的总馆藏数量。
void Library::increaseStock(string id, int n) {
    Resource* r = findById(id); if (!r) { cout << "未找到 " << id << endl; return; }
    if (!r->hasLimitedStock()) { cout << "电子资源馆藏不限，不能调整库存。" << endl; return; }
    r->addStock(n); cout << "《" << r->getTitle() << "》增加 " << n << " 册。" << endl;
}
// 减少库存，但不能减少到低于已借数量。
void Library::decreaseStock(string id, int n) {
    Resource* r = findById(id); if (!r) { cout << "未找到 " << id << endl; return; }
    if (!r->hasLimitedStock()) { cout << "电子资源馆藏不限，不能调整库存。" << endl; return; }
    if (!r->reduceStock(n))cout << "在馆可借不足 " << n << " 册！" << endl;
    else cout << "《" << r->getTitle() << "》减少 " << n << " 册。" << endl;
}
// 删除资源；仍有借出数量时不允许删除。
void Library::removeById(string id) {
    for (size_t i = 0; i < resources.size(); i++)
        if (resources[i]->getId() == id) {
            if (resources[i]->getBorrowedStock() > 0) { cout << "尚有借出，不能删除！" << endl; return; }
            cout << "已删除：《" << resources[i]->getTitle() << "》" << endl;
            delete resources[i]; resources.erase(resources.begin() + i); return;
        }
    cout << "未找到 " << id << endl;
}
void Library::showAll() {
    cout << "====== 全部资源（共 " << resources.size() << " 种）======" << endl;
    // 虚函数调用：根据每个资源对象的实际类型显示图书、杂志或电子资源信息
    for (size_t i = 0; i < resources.size(); i++)resources[i]->show();
}
// 按编号显示单条资源信息。
void Library::showOne(string id) {
    Resource* r = findById(id);
    if (!r) { cout << "未找到 " << id << endl; return; }
    r->show();
}
namespace {
// 只转换英文字母，便于实现不区分大小写的搜索；中文按原样比较
string lowerAscii(const string& value) {
    string result = value;
    for (size_t i = 0; i < result.size(); i++)
        if (result[i] >= 'A' && result[i] <= 'Z')
            result[i] = static_cast<char>(result[i] - 'A' + 'a');
    return result;
}
}
// 按标题、出版社或图书作者搜索资源。
void Library::searchByKeyword(string keyword) {
    string key = lowerAscii(keyword);
    int found = 0;
    for (size_t i = 0; i < resources.size(); i++) {
        Resource* r = resources[i];
        if (!r) continue; // 修复：防止空指针引用
        bool match = lowerAscii(r->getTitle()).find(key) != string::npos
            || lowerAscii(r->getPublisher()).find(key) != string::npos;
        Book* book = dynamic_cast<Book*>(r);
        if (book && lowerAscii(book->getAuthor()).find(key) != string::npos)
            match = true;
        if (match) {
			r->show();//显示匹配的资源信息
			found++;//计数匹配的资源
        }
    }
    cout << "共找到 " << found << " 条匹配资源。" << endl;
}
bool Library::save(ostream& out) const {//这个函数将图书馆的资源数据保存到输出流中，返回是否成功
    out << "LIBRARY_DATA 1 " << resources.size() << '\n';
    for (size_t i = 0; i < resources.size(); i++) {
        Resource* r = resources[i];
        char type = dynamic_cast<Book*>(r) ? 'B' :
            dynamic_cast<Magazine*>(r) ? 'M' :
            dynamic_cast<EResource*>(r) ? 'E' : '?';
        if (type == '?')return false;
        out << type << ' ' << quoted(r->getId()) << ' ' << quoted(r->getTitle()) << ' '
            << quoted(r->getPublisher()) << ' ' << r->getPrice() << ' '
            << r->getTotalStock() << ' ' << r->getBorrowedStock() << ' '
            << r->getLoanDays();
        if (type == 'B') {
            Book* book = static_cast<Book*>(r);
            out << ' ' << quoted(book->getIsbn()) << ' ' << quoted(book->getAuthor())
                << ' ' << book->getPages();
        } else if (type == 'M') {
            Magazine* magazine = static_cast<Magazine*>(r);
            out << ' ' << magazine->getIssueNo() << ' ' << quoted(magazine->getPeriod());
        } else {
            EResource* electronic = static_cast<EResource*>(r);
            out << ' ' << quoted(electronic->getUrl()) << ' ' << quoted(electronic->getFormat());
        }
        out << '\n';
    }
    return static_cast<bool>(out);
}
bool Library::load(istream& in) {//这个函数从输入流中加载图书馆的资源数据，返回是否成功
    string label;
    int version;
    size_t count;
    if (!(in >> label >> version >> count) || label != "LIBRARY_DATA" || version != 1)
        return false;

    vector<Resource*> loaded;//
    for (size_t i = 0; i < count; i++) {
        char type;
        string id, title, publisher;
        double price;
        int totalStock, borrowedStock, loanDays;
		if (!(in >> type >> quoted(id) >> quoted(title) >> quoted(publisher)//这是从输入流中读取资源的基本信息，包括类型、编号、标题、出版社、价格、馆藏数量、已借数量和借阅天数
            >> price >> totalStock >> borrowedStock >> loanDays)) {
            for (size_t j = 0; j < loaded.size(); j++)delete loaded[j];
            return false;
        }

        Resource* resource = nullptr;
        if (type == 'B') {
            string isbn, author;
            int pages;
            if (!(in >> quoted(isbn) >> quoted(author) >> pages)) {
                for (size_t j = 0; j < loaded.size(); j++)delete loaded[j];
                return false;
            }
			resource = new Book(id, title, publisher, price, totalStock, isbn, author, pages);//new开辟内存，创建Book对象    
        } else if (type == 'M') {
            int issueNo;
            string period;
            if (!(in >> issueNo >> quoted(period))) {
                for (size_t j = 0; j < loaded.size(); j++)delete loaded[j];
                return false;
            }
            resource = new Magazine(id, title, publisher, price, totalStock, issueNo, period);
        } else if (type == 'E') {
            string url, format;
            if (!(in >> quoted(url) >> quoted(format))) {
                for (size_t j = 0; j < loaded.size(); j++)delete loaded[j];
                return false;
            }
            resource = new EResource(id, title, publisher, price, totalStock, url, format);
        } else {
            for (size_t j = 0; j < loaded.size(); j++)delete loaded[j];
            return false;
        }
        for (size_t j = 0; j < loaded.size(); j++) {
            if (loaded[j]->getId() == resource->getId()) {
                delete resource;
                for (size_t k = 0; k < loaded.size(); k++)delete loaded[k];
                return false;
            }
        }
        if (!resource->setLoanDays(loanDays) || !resource->restoreBorrowedStock(borrowedStock)) {
            delete resource;
            for (size_t j = 0; j < loaded.size(); j++)delete loaded[j];
            return false;
        }
        loaded.push_back(resource);
    }
	for (size_t i = 0; i < resources.size(); i++)delete resources[i];//删除原有资源，释放内存  
	resources.swap(loaded);//swap交换两个容器的内容，避免逐个删除和添加，提高效率   
    return true;
}