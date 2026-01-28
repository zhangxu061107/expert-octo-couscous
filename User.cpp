#include "User.h"
#include <iostream>
#include <cstring>

using namespace std;

// 默认构造函数
User::User() : userId(nullptr), name(nullptr), password(nullptr),
borrowedBooks(nullptr), borrowCount(0), capacity(5) {
    copyString(userId, "");
    copyString(name, "");
    copyString(password, "");
    borrowedBooks = new BorrowRecord[capacity];
}

// 参数构造函数
User::User(const char* userId, const char* name, const char* password)
    : borrowCount(0), capacity(5) {
    copyString(this->userId, userId);
    copyString(this->name, name);
    copyString(this->password, password);
    borrowedBooks = new BorrowRecord[capacity];
}

// 拷贝构造函数
User::User(const User& other)
    : borrowCount(other.borrowCount), capacity(other.capacity) {
    copyString(userId, other.userId);
    copyString(name, other.name);
    copyString(password, other.password);

    borrowedBooks = new BorrowRecord[capacity];
    for (int i = 0; i < borrowCount; i++) {
        borrowedBooks[i] = other.borrowedBooks[i];
    }
}

// 析构函数
User::~User() {
    delete[] userId;
    delete[] name;
    delete[] password;
    delete[] borrowedBooks;
}

// 赋值运算符重载
User& User::operator=(const User& other) {
    if (this != &other) {
        delete[] userId;
        delete[] name;
        delete[] password;
        delete[] borrowedBooks;

        copyString(userId, other.userId);
        copyString(name, other.name);
        copyString(password, other.password);

        borrowCount = other.borrowCount;
        capacity = other.capacity;

        borrowedBooks = new BorrowRecord[capacity];
        for (int i = 0; i < borrowCount; i++) {
            borrowedBooks[i] = other.borrowedBooks[i];
        }
    }
    return *this;
}

// 设置姓名
void User::setName(const char* newName) {
    delete[] name;
    copyString(name, newName);
}

// 设置密码
void User::setPassword(const char* newPassword) {
    delete[] password;
    copyString(password, newPassword);
}

// 借阅图书
bool User::borrowBook(const char* isbn, const char* bookTitle) {
    if (borrowCount >= getMaxBorrowLimit()) {
        return false;
    }

    // 检查是否已经借阅过同一本书
    for (int i = 0; i < borrowCount; i++) {
        if (!borrowedBooks[i].isReturned() &&
            compareStrings(borrowedBooks[i].getISBN(), isbn)) {
            return false;
        }
    }

    // 如果数组已满，扩容
    if (borrowCount >= capacity) {
        expandCapacity();
    }

    // 添加借阅记录（使用新的构造函数）
    borrowedBooks[borrowCount] = BorrowRecord(isbn, bookTitle, userId, getBorrowDuration());
    borrowCount++;
    return true;
}

// 归还图书
bool User::returnBook(const char* isbn) {
    for (int i = 0; i < borrowCount; i++) {
        if (!borrowedBooks[i].isReturned() &&
            compareStrings(borrowedBooks[i].getISBN(), isbn)) {
            borrowedBooks[i].setReturned(true);
            return true;
        }
    }
    return false;
}

// 续借图书
bool User::renewBook(const char* isbn) {
    for (int i = 0; i < borrowCount; i++) {
        if (!borrowedBooks[i].isReturned() &&
            compareStrings(borrowedBooks[i].getISBN(), isbn)) {
            if (borrowedBooks[i].getRenewCount() < getMaxRenewals()) {
                borrowedBooks[i].renew(getBorrowDuration());
                return true;
            }
        }
    }
    return false;
}

// 显示借阅的图书
void User::displayBorrowedBooks() const {
    if (borrowCount == 0) {
        cout << "没有借阅记录！\n";
        return;
    }

    cout << "用户 " << name << " 的借阅记录:\n";
    int count = 0;
    for (int i = 0; i < borrowCount; i++) {
        if (!borrowedBooks[i].isReturned()) {
            cout << "记录 " << ++count << ":\n";
            borrowedBooks[i].display();
        }
    }
    if (count == 0) {
        cout << "当前没有在借图书。\n";
    }
}

// 查找借阅记录
BorrowRecord* User::findBorrowRecord(const char* isbn) {
    for (int i = 0; i < borrowCount; i++) {
        if (!borrowedBooks[i].isReturned() &&
            compareStrings(borrowedBooks[i].getISBN(), isbn)) {
            return &borrowedBooks[i];
        }
    }
    return nullptr;
}

// 比较用户ID
bool User::compareUserId(const char* id) const {
    return compareStrings(userId, id);
}

// 比较密码
bool User::comparePassword(const char* pwd) const {
    return compareStrings(password, pwd);
}

// 扩容函数
void User::expandCapacity() {
    int newCapacity = capacity * 2;
    BorrowRecord* newArray = new BorrowRecord[newCapacity];

    for (int i = 0; i < borrowCount; i++) {
        newArray[i] = borrowedBooks[i];
    }

    delete[] borrowedBooks;
    borrowedBooks = newArray;
    capacity = newCapacity;
}

// 保存到文件
void User::saveToFile(ofstream& file) const {
    if (!file.is_open()) return;

    try {
        // 保存用户类型（由子类保存）
        char type = getUserType();
        file.write(&type, sizeof(char));

        // 保存字符串
        int len = strlen(userId) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(userId, len);

        len = strlen(name) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(name, len);

        len = strlen(password) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(password, len);

        // 保存借阅记录
        file.write(reinterpret_cast<const char*>(&borrowCount), sizeof(int));
        for (int i = 0; i < borrowCount; i++) {
            borrowedBooks[i].saveToFile(file);
        }
    }
    catch (...) {
        cerr << "保存用户数据时发生错误！\n";
    }
}

// 从文件加载
void User::loadFromFile(ifstream& file) {
    if (!file.is_open()) return;

    try {
        // 读取字符串
        int len;
        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] userId;
        userId = new char[len];
        file.read(userId, len);

        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] name;
        name = new char[len];
        file.read(name, len);

        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] password;
        password = new char[len];
        file.read(password, len);

        // 读取借阅记录
        file.read(reinterpret_cast<char*>(&borrowCount), sizeof(int));
        capacity = (borrowCount > 5) ? borrowCount * 2 : 5;
        delete[] borrowedBooks;
        borrowedBooks = new BorrowRecord[capacity];

        for (int i = 0; i < borrowCount; i++) {
            borrowedBooks[i].loadFromFile(file);
        }
    }
    catch (...) {
        cerr << "读取用户数据时发生错误！\n";
    }
}

// 辅助函数：复制字符串
void User::copyString(char*& dest, const char* src) {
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
bool User::compareStrings(const char* str1, const char* str2) const {
    if (str1 == nullptr || str2 == nullptr) return false;

    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) return false;
        i++;
    }
    return str1[i] == '\0' && str2[i] == '\0';
}