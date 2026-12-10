#pragma once
#include "Resource.h"
class Magazine : public Resource {
private:
    int issueNo; string period;
public:
    Magazine();
    Magazine(string id, string title, string pub, double price, int stock,
        int issueNo, string period);
    void setIssueNo(int n); void setPeriod(string p);
    int getIssueNo(); string getPeriod();
    // 重写 Resource::show，显示杂志专有信息
    void show() const override;
}; 

