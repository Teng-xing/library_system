#ifndef READER_H
#define READER_H

#include "Resource.h"
#include <vector>
#include <string>
#include <ctime>
#include <iostream>
#include <iomanip>
#include <iosfwd>
using namespace std;

class Library;

// 一条借阅记录：借了哪个资源、何时借、何时到期
struct BorrowRecord {
    Resource* res;
    time_t borrowTime, dueTime;
};

// 借阅人基类：学生、教师的共同父类
class Reader {
protected:
    string name;
    int maxBorrow;
    // vector 容器：保存该读者当前未归还的借阅记录
	vector<BorrowRecord> myBorrow;//存放当前借阅的资源记录 
    // 逾期罚款标准（元/天），所有借阅人共用
    static const double DAILY_FINE;
public:
    Reader(string name, int maxBorrow = 5);
    virtual ~Reader() {}    // 虚析构，保证通过基类指针释放子类对象

    string getName() const;
    void setName(string value);
    bool setMaxBorrow(int value);
    virtual int getMaxBorrow() const;

    // 学号/工号：不同子类含义不同，由子类重写
    virtual string getNumber() const;
    virtual bool setNumber(const string& value);
    virtual string getDepartment() const;
    virtual void setDepartment(const string& value);

    virtual string getReaderId() const;
    virtual string getReaderType() const;
    virtual string getTypeName() const;
    virtual int getLoanDays(const Resource* r) const;
	//借阅归还
	virtual bool borrow(Resource* r);//借阅资源
    virtual bool giveBack(Resource* r);
    void showBorrowed() const;
    void showInfo() const;
	double calcFine(const BorrowRecord& rec) const;//计算逾期天数 。。。。

	bool hasBorrowed() const;//判断是否有借阅记录
    int getBorrowCount() const;
	const vector<BorrowRecord>& getBorrowRecords() const;//获取借阅记录
	bool setBorrowRecords(const vector<BorrowRecord>& records);//设置借阅记录 

    static bool isValidReaderNumber(const string& value);
    static double getDailyFine();

    // 读写读者档案（由 ReaderManager 统一调用）
	virtual bool saveProfileFields(ostream& out) const;//读者的输入输出流保存和读取
    virtual bool loadProfileFields(istream& in);
};

#endif
