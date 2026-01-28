#include "BorrowRecord.h"
#include <cstring>
#include <iostream>

using namespace std;

// 初始化静态成员变量
int BorrowRecord::systemDays = 0;

// 默认构造函数
BorrowRecord::BorrowRecord()
    : isbn(nullptr), bookTitle(nullptr), userId(nullptr),
    borrowDay(0), borrowDuration(0), renewCount(0), returned(false) {
    copyString(isbn, "");
    copyString(bookTitle, "");
    copyString(userId, "");
}

// 参数构造函数
BorrowRecord::BorrowRecord(const char* isbn, const char* bookTitle,
    const char* userId, int borrowDuration)
    : borrowDay(systemDays), borrowDuration(borrowDuration),
    renewCount(0), returned(false) {
    copyString(this->isbn, isbn);
    copyString(this->bookTitle, bookTitle);
    copyString(this->userId, userId);
}

// 拷贝构造函数
BorrowRecord::BorrowRecord(const BorrowRecord& other)
    : borrowDay(other.borrowDay), borrowDuration(other.borrowDuration),
    renewCount(other.renewCount), returned(other.returned) {
    copyString(isbn, other.isbn);
    copyString(bookTitle, other.bookTitle);
    copyString(userId, other.userId);
}

// 析构函数
BorrowRecord::~BorrowRecord() {
    delete[] isbn;
    delete[] bookTitle;
    delete[] userId;
}

// 赋值运算符重载
BorrowRecord& BorrowRecord::operator=(const BorrowRecord& other) {
    if (this != &other) {
        delete[] isbn;
        delete[] bookTitle;
        delete[] userId;

        copyString(isbn, other.isbn);
        copyString(bookTitle, other.bookTitle);
        copyString(userId, other.userId);

        borrowDay = other.borrowDay;
        borrowDuration = other.borrowDuration;
        renewCount = other.renewCount;
        returned = other.returned;
    }
    return *this;
}

// 续借
void BorrowRecord::renew(int additionalDays) {
    borrowDuration += additionalDays;
    renewCount++;
}

// 显示借阅记录
void BorrowRecord::display() const {
    cout << "ISBN: " << (isbn ? isbn : "") << "\n";
    cout << "书名: " << (bookTitle ? bookTitle : "") << "\n";
    cout << "用户ID: " << (userId ? userId : "") << "\n";
    cout << "借阅于第 " << borrowDay << " 天\n";
    cout << "借阅时长: " << borrowDuration << " 天\n";
    cout << "应还于第 " << (borrowDay + borrowDuration) << " 天\n";
    cout << "当前系统天数: " << systemDays << "\n";
    cout << "续借次数: " << renewCount << "\n";
    cout << "状态: " << (returned ? "已归还" : "未归还") << "\n";

    if (!returned && isOverdue()) {
        cout << "警告：已过期 " << (systemDays - (borrowDay + borrowDuration)) << " 天\n";
    }

    cout << "------------------------\n";
}

// 检查是否过期
bool BorrowRecord::isOverdue() const {
    if (returned) return false;
    return systemDays > (borrowDay + borrowDuration);
}

// 保存到文件
void BorrowRecord::saveToFile(ofstream& file) const {
    if (!file.is_open()) return;

    try {
        // 保存字符串
        int len = strlen(isbn) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(isbn, len);

        len = strlen(bookTitle) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(bookTitle, len);

        len = strlen(userId) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(userId, len);

        // 保存其他数据
        file.write(reinterpret_cast<const char*>(&borrowDay), sizeof(int));
        file.write(reinterpret_cast<const char*>(&borrowDuration), sizeof(int));
        file.write(reinterpret_cast<const char*>(&renewCount), sizeof(int));
        file.write(reinterpret_cast<const char*>(&returned), sizeof(bool));
    }
    catch (...) {
        cerr << "保存借阅记录时发生错误！\n";
    }
}

// 从文件加载
void BorrowRecord::loadFromFile(ifstream& file) {
    if (!file.is_open()) return;

    try {
        // 读取字符串
        int len;
        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] isbn;
        isbn = new char[len];
        file.read(isbn, len);

        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] bookTitle;
        bookTitle = new char[len];
        file.read(bookTitle, len);

        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] userId;
        userId = new char[len];
        file.read(userId, len);

        // 读取其他数据
        file.read(reinterpret_cast<char*>(&borrowDay), sizeof(int));
        file.read(reinterpret_cast<char*>(&borrowDuration), sizeof(int));
        file.read(reinterpret_cast<char*>(&renewCount), sizeof(int));
        file.read(reinterpret_cast<char*>(&returned), sizeof(bool));
    }
    catch (...) {
        cerr << "读取借阅记录时发生错误！\n";
    }
}

// 辅助函数：复制字符串
void BorrowRecord::copyString(char*& dest, const char* src) {
    if (src == nullptr) {
        dest = new char[1];
        dest[0] = '\0';
    }
    else {
        int len = 0;
        while (src[len] != '\0') len++;
        len++;  // 包含结束符

        dest = new char[len];
        for (int i = 0; i < len; i++) {
            dest[i] = src[i];
        }
    }
}

// 辅助函数：比较字符串
bool BorrowRecord::compareStrings(const char* str1, const char* str2) const {
    if (str1 == nullptr || str2 == nullptr) return false;

    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) return false;
        i++;
    }
    return str1[i] == '\0' && str2[i] == '\0';
}