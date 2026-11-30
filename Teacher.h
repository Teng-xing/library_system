#ifndef TEACHER_H
#define TEACHER_H

#include "Reader.h"

class Teacher : public Reader {
private:
    string teacherId;
    string department;
public:
    // 教师默认最多借 8 本
    Teacher(string name, string teacherId, string department, int maxBorrow = 8);
    string getTeacherId() const;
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
