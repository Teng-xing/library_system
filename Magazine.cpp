#include "Magazine.h"
Magazine::Magazine() :Resource() { issueNo = 0; period = "月刊"; }
Magazine::Magazine(string id, string title, string pub, double price, int stock,
    int issueNo, string period)
    :Resource(id, title, pub, price, stock) {
    this->issueNo = issueNo; this->period = period;
}
void Magazine::setIssueNo(int n) { issueNo = n; }
void Magazine::setPeriod(string p) { period = p; }
int Magazine::getIssueNo() { return issueNo; }
string Magazine::getPeriod() { return period; }
// 显示杂志通用资源信息以及期号和出版周期。
void Magazine::show() const {
    cout << "【杂志期刊】"; Resource::show();
    cout << "期号：第 " << issueNo << " 期  出版周期：" << period << endl;
    cout << "----------------------------" << endl;
}