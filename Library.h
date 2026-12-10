#pragma once
#include "Resource.h"
#include <vector>
#include <iosfwd>
class Library {
private:
    // vector 容器：保存所有资源的基类指针，支持多态
    vector<Resource*> resources;//Library 用 vector<Resource*> 保存不同资源，并通过基类指针调用 show()；程序会根据对象的实际类型，执行对应子类的重写函数。
public:
	~Library();//析构时释放图书馆持有的资源对象
	//这下面是几个成员函数的声明，分别用于清空资源列表、添加资源、添加默认资源、按编号查找资源、检查编号是否已被其他资源使用、增加库存、减少库存、删除资源、显示所有资源、显示单个资源、按关键字搜索资源，以及保存和加载资源数据
    void clear();
    bool addResource(Resource* r);
    void addDefaultResources();
    Resource* findById(string id);
    bool hasId(string id, const Resource* except = nullptr) const;
    void increaseStock(string id, int n);
    void decreaseStock(string id, int n);
	void removeById(string id);//删除资源；仍有借出数量时不允许删除  
    void showAll();//遍历resource
    void showOne(string id);
    void searchByKeyword(string keyword);
	bool save(std::ostream& out) const;//文件输入输出流：通过 ostream 接口保存资源数据
    bool load(std::istream& in);
};