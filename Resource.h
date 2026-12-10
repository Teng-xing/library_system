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
	virtual bool restoreBorrowedStock(int n);//这个虚函数用于恢复已借出的库存数量，子类可以根据需要重写它

    string getId() const;
    string getTitle() const;
    string getPublisher() const;
    double getPrice() const;
    int getTotalStock() const;
    int getBorrowedStock() const;
    int getAvailableStock() const;
    int getLoanDays() const;
	//这下面是几个虚函数，用于判断资源是否有库存限制、是否有借阅期限、借阅和归还资源的行为，以及是否计入个人借阅上限
	virtual bool hasLimitedStock() const;//用于判断资源是否有库存限制，
	virtual bool hasLoanPeriod() const;//用于判断资源是否有借阅期限，
	virtual bool borrowOne();//借阅资源 
    virtual void giveBackOne();//不同资源借还逻辑不同，借还行为，virtual实现多态，多个子类多个状态
    virtual bool countsTowardBorrowLimit() const;
 // 虚函数：通过 Resource 指针调用时，会执行实际资源子类重写的 show()
    virtual void show() const;
private:
    static bool checkCodeValid(const string& code);
};