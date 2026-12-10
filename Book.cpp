#include "Book.h"
Book::Book() :Resource() { isbn = "0000000000000"; author = "未知作者"; pages = 0; }//:是在构造函数初始化列表中调用父类Resource的默认构造函数，并初始化Book类的成员变量isbn、author和pages。 
Book::Book(string id, string title, string pub, double price, int stock,
    string isbn, string author, int pages)
    :Resource(id, title, pub, price, stock) {
    this->isbn = isbn; this->author = author;
    this->pages = (pages > 0) ? pages : 0;
}
void Book::setIsbn(string isbn) { this->isbn = isbn; }
void Book::setAuthor(string a) { author = a; }
void Book::setPages(int p) { if (p > 0)pages = p; }
string Book::getIsbn() { return isbn; }
string Book::getAuthor() { return author; }
int Book::getPages() { return pages; }
// 显示图书通用资源信息以及 ISBN、作者和页数。
void Book::show() const {
    cout << "【一般图书】"; Resource::show();
    cout << "ISBN：" << isbn << "  作者：" << author << "  页数：" << pages << endl;
    cout << "----------------------------" << endl;
}
