#ifndef STUDENT_H
#define STUDENT_H

#include "Reader.h"

class Student : public Reader {
private:
    string studentId;
    string department;
public:
    // 学生默认最多借 3 本
    Student(string name, string studentId, string department, int maxBorrow = 3);
    string getStudentId() const;
    string getNumber() const override;
    bool setNumber(const string& value) override;
    string getDepartment() const override;
    void setDepartment(const string& value) override;
    string getReaderId() const override;
    string getReaderType() const override;
    string getTypeName() const override;
    bool saveProfileFields(ostream& out) const override;
    bool loadProfileFields(istream& in) override;
    int getMaxBorrow() const override;
    int getLoanDays(const Resource* r) const override;
};

#endif
