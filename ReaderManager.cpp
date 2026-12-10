#include "ReaderManager.h"
#include "Student.h"
#include "Teacher.h"
#include "Library.h"
#include "EResource.h"
#include <iomanip>
#include <istream>
#include <ostream>
#include <ctime>

namespace {
void deleteReaders(vector<Reader*>& readers) {
    for (size_t i = 0; i < readers.size(); i++) delete readers[i];
    readers.clear();
}
}

// 初始化读者管理器。
ReaderManager::ReaderManager() {
}

// 析构时释放管理器持有的读者对象。
ReaderManager::~ReaderManager() {
    deleteReaders(readers);
}

// 添加读者并检查读者编号是否重复。
bool ReaderManager::add(Reader* reader) {
    if (!reader) return false;
    if (hasId(reader->getReaderId())) {
        cout << "读者编号已存在，添加失败：" << reader->getReaderId() << endl;
        delete reader;
        return false;
    }
    readers.push_back(reader);
    cout << "已添加" << reader->getTypeName() << "：" << reader->getName()
        << "（编号：" << reader->getReaderId() << "）" << endl;
    return true;
}

// 校验学生资料后创建学生读者对象。
bool ReaderManager::addStudent(const string& name, const string& studentId,
    const string& department, int maxBorrow) {
    if (name.empty()) { cout << "姓名不能为空！" << endl; return false; }
    if (!Reader::isValidReaderNumber(studentId)) {
        cout << "学号格式不正确（只能包含字母和数字，1~20 位）！" << endl;
        return false;
    }
    if (department.empty()) { cout << "院系不能为空！" << endl; return false; }
    if (maxBorrow < 1 || maxBorrow > 50) {
        cout << "最大借阅数应在 1~50 之间！" << endl;
        return false;
    }
    return add(new Student(name, studentId, department, maxBorrow));
}

// 校验教师资料后创建教师读者对象。
bool ReaderManager::addTeacher(const string& name, const string& teacherId,
    const string& department, int maxBorrow) {
    if (name.empty()) { cout << "姓名不能为空！" << endl; return false; }
    if (!Reader::isValidReaderNumber(teacherId)) {
        cout << "工号格式不正确（只能包含字母和数字，1~20 位）！" << endl;
        return false;
    }
    if (department.empty()) { cout << "院系不能为空！" << endl; return false; }
    if (maxBorrow < 1 || maxBorrow > 50) {
        cout << "最大借阅数应在 1~50 之间！" << endl;
        return false;
    }
    return add(new Teacher(name, teacherId, department, maxBorrow));
}

// 支持两种输入：完整编号（student:20240101）或学号/工号（20240101）
Reader* ReaderManager::findById(const string& id) const {
    if (id.empty()) return nullptr;
    for (size_t i = 0; i < readers.size(); i++)
        if (readers[i]->getReaderId() == id) return readers[i];

    Reader* found = nullptr;
    for (size_t i = 0; i < readers.size(); i++) {
        if (readers[i]->getNumber() == id) {
            if (found) return nullptr;    // 学号/工号重名，无法确定
            found = readers[i];
        }
    }
    return found;
}

// 检查读者编号是否已存在，可排除正在修改的读者。
bool ReaderManager::hasId(const string& id, const Reader* except) const {
    for (size_t i = 0; i < readers.size(); i++)
        if (readers[i] != except && readers[i]->getReaderId() == id) return true;
    return false;
}

// 删除读者；存在未归还资源时拒绝删除。
bool ReaderManager::removeById(const string& id) {
    for (size_t i = 0; i < readers.size(); i++) {
        if (readers[i]->getReaderId() == id || readers[i]->getNumber() == id) {
            if (readers[i]->hasBorrowed()) {
                cout << "该读者还有 " << readers[i]->getBorrowCount()
                    << " 项借阅未归还，不能删除！" << endl;
                return false;
            }
            cout << "已删除" << readers[i]->getTypeName() << "：" << readers[i]->getName()
                << "（编号：" << readers[i]->getReaderId() << "）" << endl;
            delete readers[i];
            readers.erase(readers.begin() + i);
            return true;
        }
    }
    cout << "未找到读者：" << id << endl;
    return false;
}

// 删除所有读者并清空管理列表。
void ReaderManager::clear() {
    deleteReaders(readers);
}

// 显示全部读者档案。
void ReaderManager::showAll() const {
    cout << "====== 全部借阅人（共 " << readers.size() << " 人）======" << endl;
    if (readers.empty()) {
        cout << "  （暂无借阅人，请先添加学生或教师）" << endl;
        return;
    }
    for (size_t i = 0; i < readers.size(); i++)
        readers[i]->showInfo();
}

// 按编号查找并显示单个读者档案。
void ReaderManager::showOne(const string& id) const {
    Reader* reader = findById(id);
    if (!reader) { cout << "未找到读者：" << id << endl; return; }
    reader->showInfo();
}

// 汇总显示所有读者当前未归还的借阅记录。
void ReaderManager::showAllBorrowed() const {
    cout << "====== 全部借阅记录 ======" << endl;
    int count = 0;
    for (size_t i = 0; i < readers.size(); i++) {
        if (readers[i]->hasBorrowed()) {
            readers[i]->showBorrowed();
            count++;
        }
    }
    if (count == 0) cout << "  （当前没有任何借阅记录）" << endl;
}

// 检查并显示所有已逾期的借阅记录及罚款金额。
void ReaderManager::showOverdue() const {
    time_t now = time(nullptr);
    int count = 0;
    cout << "====== 逾期检查 ======" << endl;
    for (size_t i = 0; i < readers.size(); i++) {
        const vector<BorrowRecord>& records = readers[i]->getBorrowRecords();
        for (size_t j = 0; j < records.size(); j++) {
            const BorrowRecord& rec = records[j];
            if (!rec.res || rec.dueTime == 0 || now <= rec.dueTime) continue;
            double days = readers[i]->calcFine(rec);
            double fine = days * Reader::getDailyFine();
            cout << "《" << rec.res->getTitle() << "》 借阅人：" << readers[i]->getName()
                << "（" << readers[i]->getReaderId() << "）逾期 " << (long)days
                << " 天，罚款 " << fixed << setprecision(2) << fine << " 元"
                << defaultfloat << endl;
            count++;
        }
    }
    if (count == 0) cout << "当前没有逾期未还的记录。" << endl;
}

size_t ReaderManager::size() const { return readers.size(); }

// 将读者档案和当前借阅记录写入输出流。
bool ReaderManager::save(ostream& out) const {
    for (size_t i = 0; i < readers.size(); i++)
        if (!readers[i]) return false;

    out << "READER_PROFILES " << readers.size() << '\n';
    for (size_t i = 0; i < readers.size(); i++) {
        out << readers[i]->getReaderType() << ' ';
        if (!readers[i]->saveProfileFields(out)) return false;
        out << '\n';
    }

    out << "READER_BORROWS " << readers.size() << '\n';
    for (size_t i = 0; i < readers.size(); i++) {
        const vector<BorrowRecord>& records = readers[i]->getBorrowRecords();
        out << quoted(readers[i]->getReaderId()) << ' ' << records.size() << '\n';
        for (size_t j = 0; j < records.size(); j++) {
            if (!records[j].res) return false;
            out << quoted(records[j].res->getId()) << ' '
                << static_cast<long long>(records[j].borrowTime) << ' '
                << static_cast<long long>(records[j].dueTime) << '\n';
        }
    }
    return static_cast<bool>(out);
}

// 从输入流重建读者档案，并关联其借阅资源。
bool ReaderManager::load(istream& in, Library& library) {//依赖于Library对象来查找资源

    string token;
    size_t profileCount = 0;
    if (!(in >> token) || token != "READER_PROFILES" || !(in >> profileCount))
        return false;

    vector<Reader*> loadedReaders;
    auto discard = [&]() { deleteReaders(loadedReaders); };

    for (size_t i = 0; i < profileCount; i++) {
        string type;
        if (!(in >> type)) { discard(); return false; }

        Reader* reader = nullptr;
        if (type == "STUDENT") reader = new Student("", "", "", 3);
        else if (type == "TEACHER") reader = new Teacher("", "", "", 8);
        else { discard(); return false; }

        if (!reader->loadProfileFields(in)) { delete reader; discard(); return false; }
        for (size_t j = 0; j < loadedReaders.size(); j++) {
            if (loadedReaders[j]->getReaderId() == reader->getReaderId()) {
                delete reader;
                discard();
                return false;
            }
        }
        loadedReaders.push_back(reader);
    }

    size_t groupCount = 0;
    if (!(in >> token) || token != "READER_BORROWS" || !(in >> groupCount)
        || groupCount != profileCount) {
        discard();
        return false;
    }

    vector<vector<BorrowRecord> > records(profileCount);
    vector<bool> seenGroup(profileCount, false);
    for (size_t g = 0; g < groupCount; g++) {
        string readerId;
        size_t count = 0;
        if (!(in >> quoted(readerId) >> count)) { discard(); return false; }

        size_t index = profileCount;
        for (size_t i = 0; i < loadedReaders.size(); i++) {
            if (loadedReaders[i]->getReaderId() == readerId) { index = i; break; }
        }
        if (index == profileCount || seenGroup[index]) { discard(); return false; }
        seenGroup[index] = true;

        for (size_t k = 0; k < count; k++) {
            string resourceId;
            long long borrowTime = 0, dueTime = 0;
            if (!(in >> quoted(resourceId) >> borrowTime >> dueTime)) {
                discard();
                return false;
            }
            Resource* resource = library.findById(resourceId);
            if (!resource) { discard(); return false; }
            BorrowRecord record;
            record.res = resource;
            record.borrowTime = static_cast<time_t>(borrowTime);
            record.dueTime = dynamic_cast<EResource*>(resource)
                ? 0 : static_cast<time_t>(dueTime);
            records[index].push_back(record);
        }
    }

    // 全部读取成功后才替换现有数据，避免读取失败时破坏内存中的对象
    deleteReaders(readers);
    for (size_t i = 0; i < loadedReaders.size(); i++)
        loadedReaders[i]->setBorrowRecords(records[i]);
    readers.swap(loadedReaders);
    return true;
}
