#pragma once
#include "Resource.h"
class Book : public Resource {
private:
    string isbn, author; int pages;
public:
	Book();//这里是默认构造函数的声明，初始化Book类的成员变量isbn、author和pages    
    Book(string id, string title, string pub, double price, int stock,
		string isbn, string author, int pages);//这里是构造函数的声明，参数包括资源编号、标题、出版社、价格、库存数量、ISBN号、作者和页数
    void setIsbn(string isbn); void setAuthor(string a); void setPages(int p);
    string getIsbn(); string getAuthor(); int getPages();
    // 重写 Resource::show，显示图书专有信息
    void show() const override;
};