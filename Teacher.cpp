#include "Teacher.h"

#include "EResource.h"

Teacher::Teacher(string name, string teacherId, string department, int maxBorrow)
    : Reader(name, maxBorrow), teacherId(teacherId), department(department) {
}

string Teacher::getTeacherId() const { return teacherId; }

string Teacher::getNumber() const { return teacherId; }
bool Teacher::setNumber(const string& value) {
    if (!isValidReaderNumber(value)) return false;
    teacherId = value;
    return true;
}

string Teacher::getDepartment() const { return department; }
void Teacher::setDepartment(const string& value) { department = value; }

string Teacher::getReaderId() const { return "teacher:" + teacherId; }
string Teacher::getReaderType() const { return "TEACHER"; }
string Teacher::getTypeName() const { return "教师"; }

// 保存教师姓名、工号、院系和借阅上限。
bool Teacher::saveProfileFields(ostream& out) const {
    out << quoted(name) << ' ' << quoted(teacherId) << ' ' << quoted(department)
        << ' ' << maxBorrow;
    return static_cast<bool>(out);
}

// 读取并校验教师档案字段。
bool Teacher::loadProfileFields(istream& in) {
    string loadedName, loadedId, loadedDepartment;
    int loadedMaxBorrow;
    if (!(in >> quoted(loadedName) >> quoted(loadedId) >> quoted(loadedDepartment)
        >> loadedMaxBorrow) || loadedId.empty() || loadedMaxBorrow <= 0)
        return false;
    name = loadedName;
    teacherId = loadedId;
    department = loadedDepartment;
    maxBorrow = loadedMaxBorrow;
    return true;
}

int Teacher::getMaxBorrow() const { return maxBorrow > 0 ? maxBorrow : 8; }

// 设置教师纸质资源借期；电子资源没有借期。
int Teacher::getLoanDays(const Resource* r) const {
    if (!r) return 60;
    if (dynamic_cast<const EResource*>(r)) return 0;
    return 60;    // 教师借纸质资源 60 天
}
