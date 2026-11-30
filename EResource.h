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
    bool borrowOne() override;
    void giveBackOne() override;
    bool restoreBorrowedStock(int n) override;
    bool hasLimitedStock() const override;
    bool hasLoanPeriod() const override;
    bool countsTowardBorrowLimit() const override;
    void show() const override;
};