#include "Student.h"

#include "EResource.h"

Student::Student(string name, string studentId, string department, int maxBorrow)
    : Reader(name, maxBorrow), studentId(studentId), department(department) {
}

string Student::getStudentId() const { return studentId; }

// 多态：学生返回学号，教师返回工号
string Student::getNumber() const { return studentId; }
bool Student::setNumber(const string& value) {
    if (!isValidReaderNumber(value)) return false;
    studentId = value;
    return true;
}

string Student::getDepartment() const { return department; }
void Student::setDepartment(const string& value) { department = value; }

string Student::getReaderId() const { return "student:" + studentId; }
string Student::getReaderType() const { return "STUDENT"; }
string Student::getTypeName() const { return "学生"; }

// 保存学生姓名、学号、院系和借阅上限。
bool Student::saveProfileFields(ostream& out) const {
    out << quoted(name) << ' ' << quoted(studentId) << ' ' << quoted(department)
        << ' ' << maxBorrow;
    return static_cast<bool>(out);
}

// 读取并校验学生档案字段。
bool Student::loadProfileFields(istream& in) {
    string loadedName, loadedId, loadedDepartment;
    int loadedMaxBorrow;
    if (!(in >> quoted(loadedName) >> quoted(loadedId) >> quoted(loadedDepartment)
        >> loadedMaxBorrow) || loadedId.empty() || loadedMaxBorrow <= 0)
        return false;
    name = loadedName;
    studentId = loadedId;
    department = loadedDepartment;
    maxBorrow = loadedMaxBorrow;
    return true;
}

int Student::getMaxBorrow() const { return maxBorrow > 0 ? maxBorrow : 3; }

// 设置学生纸质资源借期；电子资源没有借期。
int Student::getLoanDays(const Resource* r) const {
    if (!r) return 30;
    if (dynamic_cast<const EResource*>(r)) return 0;
    return 30;    // 学生借纸质资源 30 天
}
