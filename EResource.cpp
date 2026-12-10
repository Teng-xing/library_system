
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
// 电子资源不受馆藏总量限制，仅防止已借计数溢出。
bool EResource::borrowOne() {
    if (borrowedStock == numeric_limits<int>::max()) return false;
    borrowedStock++;
    return true;
}
// 归还电子资源时安全地减少已借计数。
void EResource::giveBackOne() {
    if (borrowedStock > 0) borrowedStock--;
}
// 恢复文件中保存的电子资源已借数量。
bool EResource::restoreBorrowedStock(int n) {
    if (n < 0) return false;
    borrowedStock = n;
    return true;
}
bool EResource::hasLimitedStock() const { return false; }//电子资源不受馆藏总量限制 
bool EResource::hasLoanPeriod() const { return false; }//电子资源没有借阅期限 
bool EResource::countsTowardBorrowLimit() const { return false; }//电子资源不计入个人借阅上限
// 显示电子资源信息、格式和访问链接。
void EResource::show() const {//虚函数重写，显示电子资源的详细信息，包括格式和链接   
    cout << "【电子资源】"; Resource::show();
    cout << "格式：" << format << "  链接：" << url << endl;
    cout << "不计入个人借阅上限，且不受馆藏库存数量限制。" << endl;
    cout << "----------------------------" << endl;
}
