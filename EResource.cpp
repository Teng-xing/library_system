
#include "EResource.h"
#include <limits>

EResource::EResource() : Resource() { url = ""; format = ""; }
EResource::EResource(string id, string title, string pub, double price, int stock,
    string url, string format)
    : Resource(id, title, pub, price, stock) {
    this->url = url; this->format = format;
}
void EResource::setUrl(string u) { url = u; }
void EResource::setFormat(string f) { format = f; }
string EResource::getUrl() { return url; }
string EResource::getFormat() { return format; }
bool EResource::borrowOne() {
    if (borrowedStock == numeric_limits<int>::max()) return false;
    borrowedStock++;
    return true;
}
void EResource::giveBackOne() {
    if (borrowedStock > 0) borrowedStock--;
}
bool EResource::restoreBorrowedStock(int n) {
    if (n < 0) return false;
    borrowedStock = n;
    return true;
}
bool EResource::hasLimitedStock() const { return false; }
bool EResource::hasLoanPeriod() const { return false; }
bool EResource::countsTowardBorrowLimit() const { return false; }
void EResource::show() const {
    cout << "【电子资源】"; Resource::show();
    cout << "格式：" << format << "  链接：" << url << endl;
    cout << "不计入个人借阅上限，且不受馆藏库存数量限制。" << endl;
    cout << "----------------------------" << endl;
}
