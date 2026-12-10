#ifndef READER_MANAGER_H
#define READER_MANAGER_H

#include "Reader.h"
#include <vector>
#include <iosfwd>
using namespace std;

class Library;

// 借阅人（用户）管理类：负责学生/教师对象的创建、查询、修改、删除和持久化
class ReaderManager {
private:
    // vector 容器：保存所有读者的基类指针。。。。。
	vector<Reader*> readers;//存放所有读者对象的指针
    ReaderManager(const ReaderManager&);
    ReaderManager& operator=(const ReaderManager&) = delete;
public:
    ReaderManager();
    ~ReaderManager();

    bool add(Reader* reader);
    bool addStudent(const string& name, const string& studentId,
        const string& department, int maxBorrow = 3);
    bool addTeacher(const string& name, const string& teacherId,
        const string& department, int maxBorrow = 8);

    Reader* findById(const string& id) const;
    bool hasId(const string& id, const Reader* except = nullptr) const;
    bool removeById(const string& id);
    void clear();

    void showAll() const;
    void showOne(const string& id) const;
    void showAllBorrowed() const;
    void showOverdue() const;//逾期检查
    size_t size() const;

    bool save(ostream& out) const;
    bool load(istream& in, Library& library);
};

#endif
