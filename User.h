#ifndef USER_H
#define USER_H

#include "BorrowRecord.h"
#include <fstream>

const int MAX_BOOKS_PER_USER = 20;

class User {
protected:
    char* userId;        // 用户ID
    char* name;          // 姓名
    char* password;      // 密码
    BorrowRecord* borrowedBooks;  // 借阅记录数组（动态分配）
    int borrowCount;     // 当前借阅数量
    int capacity;        // 数组容量

public:
    // 构造函数
    User();
    User(const char* userId, const char* name, const char* password);

    // 拷贝构造函数
    User(const User& other);

    // 析构函数
    virtual ~User();

    // 赋值运算符重载
    User& operator=(const User& other);

    // 纯虚函数 - 定义接口
    virtual int getMaxBorrowLimit() const = 0;
    virtual int getBorrowDuration() const = 0;
    virtual int getMaxRenewals() const = 0;
    virtual bool canBorrowSpecialBook() const = 0;
    virtual void displayInfo() const = 0;
    virtual char getUserType() const = 0;

    // 通用方法
    const char* getUserId() const { return userId; }
    const char* getName() const { return name; }
    const char* getPassword() const { return password; }
    int getBorrowCount() const { return borrowCount; }

    void setName(const char* newName);
    void setPassword(const char* newPassword);

    // 借阅管理
    bool borrowBook(const char* isbn, const char* bookTitle);
    bool returnBook(const char* isbn);
    bool renewBook(const char* isbn);
    void displayBorrowedBooks() const;
    BorrowRecord* findBorrowRecord(const char* isbn);

    // 检查是否可以借书
    bool canBorrow() const {
        return borrowCount < getMaxBorrowLimit();
    }

    // 比较用户ID
    bool compareUserId(const char* id) const;

    // 比较密码
    bool comparePassword(const char* pwd) const;

    // 保存到文件
    virtual void saveToFile(std::ofstream& file) const;

    // 从文件加载
    virtual void loadFromFile(std::ifstream& file);

protected:
    // 扩容函数
    void expandCapacity();

    // 辅助函数
    void copyString(char*& dest, const char* src);
    bool compareStrings(const char* str1, const char* str2) const;
};

#endif