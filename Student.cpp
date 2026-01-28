#include "Student.h"
#include <iostream>

using namespace std;

// 默认构造函数
Student::Student() : User() {}

// 参数构造函数
Student::Student(const char* userId, const char* name, const char* password)
    : User(userId, name, password) {
}

// 实现纯虚函数
int Student::getMaxBorrowLimit() const {
    return 8;  // 学生最多借8本
}

int Student::getBorrowDuration() const {
    return 30;  // 借阅时长30天
}

int Student::getMaxRenewals() const {
    return 1;  // 可续借1次
}

bool Student::canBorrowSpecialBook() const {
    return false;  // 学生不能借特殊图书
}

void Student::displayInfo() const {
    cout << "用户类型: 学生\n";
    cout << "用户ID: " << getUserId() << "\n";
    cout << "姓名: " << getName() << "\n";
    cout << "最大借阅数量: " << getMaxBorrowLimit() << "本\n";
    cout << "借阅时长: " << getBorrowDuration() << "天\n";
    cout << "最大续借次数: " << getMaxRenewals() << "次\n";
    cout << "特殊图书权限: " << (canBorrowSpecialBook() ? "有" : "无") << "\n";
    cout << "当前借阅数量: " << getBorrowCount() << "本\n";
    cout << "------------------------\n";
}

char Student::getUserType() const {
    return 'S';  // 学生标识
}

// 保存到文件
void Student::saveToFile(ofstream& file) const {
    if (!file.is_open()) return;
    User::saveToFile(file);
}