#pragma once
#include <iostream>
#include <string>
using namespace std;

// 资源基类
class Resource {
protected:
    string id, title, publisher;
    double price;
    int totalStock, borrowedStock;
    int loanDays;
public:
    Resource();//构造函数，初始化资源的基本信息
    Resource(string i, string t, string pub, double pr, int stock);
    virtual ~Resource() {}

    bool setId(string value);
    void setTitle(string t);
    void setPublisher(string p);
    bool setPrice(double p);
    bool setTotalStock(int stock);
    void addStock(int n);
    bool reduceStock(int n);
    bool setLoanDays(int days);
    virtual bool restoreBorrowedStock(int n);

    string getId() const;
    string getTitle() const;
    string getPublisher() const;
    double getPrice() const;
    int getTotalStock() const;
    int getBorrowedStock() const;
    int getAvailableStock() const;
    int getLoanDays() const;
    virtual bool hasLimitedStock() const;
    virtual bool hasLoanPeriod() const;

    virtual bool borrowOne();
    virtual void giveBackOne();//不同资源借还逻辑不同，借还行为，virtual实现多态，多个子类多个状态
    virtual bool countsTowardBorrowLimit() const;

	virtual void show() const;//这里是虚函数，子类可以重写show()方法，实现不同资源类型的显示效果
private:
    static bool checkCodeValid(const string& code);
};