#include "Reader.h"
#include "EResource.h"
#include <istream>
#include <ostream>

const double Reader::DAILY_FINE = 0.1;

// 初始化读者姓名和最大借阅数量。
Reader::Reader(string name, int maxBorrow)
    : name(name), maxBorrow(maxBorrow) {
}

double Reader::getDailyFine() { return DAILY_FINE; }

// 学号/工号只允许字母和数字，长度 1~20
bool Reader::isValidReaderNumber(const string& value) {
    if (value.empty() || value.size() > 20) return false;
    for (size_t i = 0; i < value.size(); i++) {
        char c = value[i];
        bool digit = (c >= '0' && c <= '9');
        bool lower = (c >= 'a' && c <= 'z');
        bool upper = (c >= 'A' && c <= 'Z');
        if (!digit && !lower && !upper) return false;
    }
    return true;
}

string Reader::getName() const { return name; }
void Reader::setName(string value) { name = value; }
bool Reader::setMaxBorrow(int value) {
    if (value <= 0) return false;
    maxBorrow = value;
    return true;
}
int Reader::getMaxBorrow() const { return maxBorrow; }

string Reader::getNumber() const { return ""; }
bool Reader::setNumber(const string&) { return false; }
string Reader::getDepartment() const { return ""; }
void Reader::setDepartment(const string&) {}

string Reader::getReaderId() const { return name; }
string Reader::getReaderType() const { return "READER"; }
string Reader::getTypeName() const { return "读者"; }

int Reader::getLoanDays(const Resource* r) const {
    if (!r) return 30;
    if (dynamic_cast<const EResource*>(r)) return 0;
    return r->getLoanDays();
}

bool Reader::borrow(Resource* r) {//借阅资源
    if (!r) { cout << "资源不存在！" << endl; return false; }
    int countedBorrow = 0;
    for (size_t i = 0; i < myBorrow.size(); i++) {
        if (myBorrow[i].res && myBorrow[i].res->countsTowardBorrowLimit())
            countedBorrow++;
    }
    if (r->countsTowardBorrowLimit() && countedBorrow >= getMaxBorrow()) {
        cout << "已达最大借阅数（" << getMaxBorrow() << " 本）！" << endl;
        return false;
    }
    if (!r->borrowOne()) {
        cout << "《" << r->getTitle() << "》已全部借出！" << endl;
        return false;
    }
    BorrowRecord rec;
    rec.res = r;
    rec.borrowTime = time(nullptr);
    int loanDays = getLoanDays(r);
    rec.dueTime = loanDays > 0 ? rec.borrowTime + (time_t)loanDays * 24 * 3600 : 0;
    myBorrow.push_back(rec);
    cout << name << " 借阅成功：《" << r->getTitle() << "》";
    if (loanDays > 0) cout << "，" << loanDays << " 天内归还。" << endl;
    else cout << "，无借阅期限。" << endl;
    return true;
}

// 返回逾期天数（向上取整），未逾期返回 0
double Reader::calcFine(const BorrowRecord& rec) const {
    time_t now = time(nullptr);
    if (rec.dueTime == 0 || now <= rec.dueTime) return 0.0;
    long seconds = (long)(now - rec.dueTime);//
    return (double)((int)(seconds / (24 * 3600)) + 1);
}

// 归还当前借阅资源、计算逾期罚款并移除活动借阅记录。
bool Reader::giveBack(Resource* r) {
    if (!r) { cout << "资源不存在！" << endl; return false; }
    for (size_t i = 0; i < myBorrow.size(); i++) {
        if (myBorrow[i].res == r) {
			r->giveBackOne();//这是资源的归还操作，恢复库存   
			double fine = calcFine(myBorrow[i]) * DAILY_FINE;//这里计算罚款金额 
            if (myBorrow[i].dueTime == 0)
                cout << name << " 归还成功：《" << r->getTitle() << "》" << endl;
            else if (fine > 0)
                cout << "提醒：《" << r->getTitle() << "》已逾期，罚款 "
                << fixed << setprecision(2) << fine << " 元。" << defaultfloat << endl;
            else
                cout << name << " 按时归还成功：《" << r->getTitle() << "》" << endl;
            myBorrow.erase(myBorrow.begin() + i);
            return true;
        }
    }
    cout << "《" << r->getTitle() << "》不在 " << name << " 的借阅列表中！" << endl;
    return false;
}

// 显示该读者当前借阅的资源及到期状态。
void Reader::showBorrowed() const {
    time_t now = time(nullptr);
    int countedBorrow = 0;
    for (size_t i = 0; i < myBorrow.size(); i++) {
        if (myBorrow[i].res && myBorrow[i].res->countsTowardBorrowLimit())
            countedBorrow++;
    }
    cout << name << " 当前借阅（" << countedBorrow << "/" << getMaxBorrow()
        << " 本数限制内，另有电子资源不计入）：" << endl;
    if (myBorrow.empty()) { cout << "  （无）" << endl; return; }
    for (size_t i = 0; i < myBorrow.size(); i++) {
        const BorrowRecord& rec = myBorrow[i];
        if (!rec.res) continue;
        double fine = calcFine(rec) * DAILY_FINE;
        cout << "  《" << rec.res->getTitle() << "》 编号：" << rec.res->getId();
        if (rec.dueTime == 0)
            cout << "  [无借阅期限]";
        else if (fine > 0)
            cout << "  [已逾期，罚款 " << fixed << setprecision(2) << fine
            << " 元]" << defaultfloat;
        else
            cout << "  [还剩 " << (long)((rec.dueTime - now) / (24 * 3600)) << " 天到期]";
        cout << endl;
    }
}

// 显示读者基本资料和借阅数量。
void Reader::showInfo() const {
    cout << "[" << getTypeName() << "] 姓名：" << name
        << "  编号：" << getReaderId()
        << "  学号/工号：" << getNumber() << endl;
    cout << "          院系：" << getDepartment()
        << "  最大借阅：" << getMaxBorrow() << " 本"
        << "  当前借阅：" << myBorrow.size() << " 项" << endl;
}

bool Reader::hasBorrowed() const { return !myBorrow.empty(); }
int Reader::getBorrowCount() const { return (int)myBorrow.size(); }

const vector<BorrowRecord>& Reader::getBorrowRecords() const { return myBorrow; }

// 设置从文件恢复的当前借阅记录，并检查资源指针。
bool Reader::setBorrowRecords(const vector<BorrowRecord>& records) {
    for (size_t i = 0; i < records.size(); i++)
        if (!records[i].res) return false;
    myBorrow = records;
    return true;
}

// 将读者基类档案字段写入输出流。
bool Reader::saveProfileFields(ostream& out) const {
    out << quoted(name) << ' ' << maxBorrow;
    return static_cast<bool>(out);
}

// 从输入流读取并校验读者基类档案字段。
bool Reader::loadProfileFields(istream& in) {
    string loadedName;
    int loadedMaxBorrow;
    if (!(in >> quoted(loadedName) >> loadedMaxBorrow) || loadedMaxBorrow <= 0)
        return false;
    name = loadedName;
    maxBorrow = loadedMaxBorrow;
    return true;
}
