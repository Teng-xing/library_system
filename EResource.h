#pragma once
#include "Resource.h"
class EResource : public Resource {
private:
    string url, format;
public:
    EResource();
    EResource(string id, string title, string pub, double price, int stock,
        string url, string format);
    void setUrl(string u); void setFormat(string f);
    string getUrl(); string getFormat();
	// 重写 Resource 的虚函数，实现电子资源的借还、库存和显示规则，电子资源无库存限制和借阅期限，也不计入个人借阅上限
    bool borrowOne() override;
    void giveBackOne() override;
    bool restoreBorrowedStock(int n) override;
    bool hasLimitedStock() const override;
    bool hasLoanPeriod() const override;
    bool countsTowardBorrowLimit() const override;
    void show() const override;
};