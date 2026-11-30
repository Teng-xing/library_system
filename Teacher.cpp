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

bool Teacher::saveProfileFields(ostream& out) const {
    out << quoted(name) << ' ' << quoted(teacherId) << ' ' << quoted(department)
        << ' ' << maxBorrow;
    return static_cast<bool>(out);
}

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

int Teacher::getLoanDays(const Resource* r) const {
    if (!r) return 60;
    if (dynamic_cast<const EResource*>(r)) return 0;
    return 60;    // 教师借纸质资源 60 天
}
