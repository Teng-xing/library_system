#include "Resource.h"

// 使用默认值初始化资源基类字段。
Resource::Resource() {
    id = "0000000000000"; title = "未知资源"; publisher = "未知出版社";
    price = 0.0; totalStock = 0; borrowedStock = 0; loanDays = 30;
}
// 使用传入信息初始化资源，并校验编号、价格和库存。
Resource::Resource(string i, string t, string pub, double pr, int stock) {
    id = checkCodeValid(i) ? i : "0000000000000";
    title = t; publisher = pub;
    price = (pr >= 0) ? pr : 0.0; totalStock = (stock > 0) ? stock : 0; borrowedStock = 0;
    loanDays = 30;
}
// 检查资源编号是否为 13 位数字。
bool Resource::checkCodeValid(const string& code) {
    if (code.empty() || code.length() != 13) return false;
    for (size_t k = 0; k < code.size(); k++)
        if (code[k] < '0' || code[k]>'9') return false;
    return true;
}
bool Resource::setId(string value) {
    if (!checkCodeValid(value)) return false;
    id = value;
    return true;
}
void Resource::setTitle(string t) { title = t; }
void Resource::setPublisher(string p) { publisher = p; }
bool Resource::setPrice(double p) { if (p >= 0) { price = p; return true; }return false; }
// 设置总库存，不能低于当前已借数量。
bool Resource::setTotalStock(int stock) {
    if (stock < borrowedStock || stock < 0) return false;
    totalStock = stock;
    return true;
}
bool Resource::setLoanDays(int days) { if (days > 0) { loanDays = days; return true; }return false; }
bool Resource::restoreBorrowedStock(int n) {
    if (n < 0 || n > totalStock)return false;
    borrowedStock = n;
    return true;
}
// 增加正数数量的馆藏。
void Resource::addStock(int n) { if (n > 0)totalStock += n; }
// 减少库存前检查数量和当前可借库存。
bool Resource::reduceStock(int n) {
    if (n <= 0 || n > getAvailableStock())return false;
    totalStock -= n; return true;
}
string Resource::getId() const { return id; }
string Resource::getTitle() const { return title; }
string Resource::getPublisher() const { return publisher; }
double Resource::getPrice() const { return price; }
int Resource::getTotalStock() const { return totalStock; }//返回资源的总库存数量，电子资源的总库存数量为0，表示无限库存。
int Resource::getBorrowedStock() const { return borrowedStock; }//返回资源的已借数量，电子资源的已借数量为实际借出的数量。
int Resource::getAvailableStock() const { return totalStock - borrowedStock; }
int Resource::getLoanDays() const { return loanDays; }
bool Resource::hasLimitedStock() const { return true; }
bool Resource::hasLoanPeriod() const { return true; }
// 有可借库存时增加已借数量。
bool Resource::borrowOne() {
    if (getAvailableStock() <= 0)return false;
	borrowedStock++; //库存减少，已借数量增加
    return true;
}
// 归还一份资源并减少已借数量。
void Resource::giveBackOne() { if (borrowedStock > 0)borrowedStock--; }
bool Resource::countsTowardBorrowLimit() const { return true; }//默认资源类型计入借阅限制，电子资源不计入借阅限制，子类重写此方法   
// 显示资源通用信息；子类可重写以补充专有字段。
void Resource::show() const {
    cout << "---------- 资源信息 ----------" << endl;
    cout << "编号：" << id << "  名称：" << title << endl;
    cout << "出版社：" << publisher << "  价格：" << price << " 元" << endl;
    if (hasLimitedStock())
        cout << "馆藏：" << totalStock << " 册，已借 " << borrowedStock
            << " 册，在馆可借 " << getAvailableStock() << " 册" << endl;
    else
        cout << "馆藏：不限，当前借出 " << borrowedStock << " 份" << endl;
    if (hasLoanPeriod())
        cout << "默认借阅期限：" << loanDays << " 天" << endl;
    else
        cout << "借阅期限：无" << endl;
}