#include "Teacher.h"
#include <iostream>

using namespace std;

// 默认构造函数
Teacher::Teacher() : User() {}

// 参数构造函数
Teacher::Teacher(const char* userId, const char* name, const char* password)
    : User(userId, name, password) {
}

// 实现纯虚函数
int Teacher::getMaxBorrowLimit() const {
    return 15;  // 教师最多借15本
}

int Teacher::getBorrowDuration() const {
    return 60;  // 借阅时长60天
}

int Teacher::getMaxRenewals() const {
    return 3;  // 可续借3次
}

bool Teacher::canBorrowSpecialBook() const {
    return true;  // 教师可以借特殊图书
}

void Teacher::displayInfo() const {
    cout << "用户类型: 教师\n";
    cout << "用户ID: " << getUserId() << "\n";
    cout << "姓名: " << getName() << "\n";
    cout << "最大借阅数量: " << getMaxBorrowLimit() << "本\n";
    cout << "借阅时长: " << getBorrowDuration() << "天\n";
    cout << "最大续借次数: " << getMaxRenewals() << "次\n";
    cout << "特殊图书权限: " << (canBorrowSpecialBook() ? "有" : "无") << "\n";
    cout << "当前借阅数量: " << getBorrowCount() << "本\n";
    cout << "------------------------\n";
}

char Teacher::getUserType() const {
    return 'T';  // 教师标识
}

// 保存到文件
void Teacher::saveToFile(ofstream& file) const {
    if (!file.is_open()) return;
    User::saveToFile(file);
}