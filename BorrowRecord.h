#ifndef BORROWRECORD_H
#define BORROWRECORD_H

#include <iostream>
#include <fstream>

class BorrowRecord {
private:
    char* isbn;          // 图书ISBN
    char* bookTitle;     // 图书标题
    char* userId;        // 用户ID
    int borrowDay;       // 借阅天数（从系统开始算起）
    int borrowDuration;  // 借阅时长（天）
    int renewCount;      // 续借次数
    bool returned;       // 是否已归还

    static int systemDays;  // 系统运行天数

public:
    // 构造函数
    BorrowRecord();
    BorrowRecord(const char* isbn, const char* bookTitle,
        const char* userId, int borrowDuration);

    // 拷贝构造函数
    BorrowRecord(const BorrowRecord& other);

    // 析构函数
    ~BorrowRecord();

    // 赋值运算符重载
    BorrowRecord& operator=(const BorrowRecord& other);

    // Getter方法
    const char* getISBN() const { return isbn; }
    const char* getBookTitle() const { return bookTitle; }
    const char* getUserId() const { return userId; }
    int getBorrowDay() const { return borrowDay; }
    int getBorrowDuration() const { return borrowDuration; }
    int getRenewCount() const { return renewCount; }
    bool isReturned() const { return returned; }

    // 设置已归还
    void setReturned(bool status) { returned = status; }

    // 续借
    void renew(int additionalDays);

    // 显示借阅记录
    void display() const;

    // 检查是否过期
    bool isOverdue() const;

    // 保存到文件
    void saveToFile(std::ofstream& file) const;

    // 从文件加载
    void loadFromFile(std::ifstream& file);

    // 静态方法：增加系统天数
    static void addSystemDays(int days) { systemDays += days; }

    // 静态方法：获取系统天数
    static int getSystemDays() { return systemDays; }

    // 静态方法：设置系统天数
    static void setSystemDays(int days) { systemDays = days; }

private:
    // 辅助函数：复制字符串
    void copyString(char*& dest, const char* src);

    // 辅助函数：比较字符串
    bool compareStrings(const char* str1, const char* str2) const;
    // 设置借阅天数（用于文件加载）
    void setBorrowDay(int day) {
        borrowDay = day;  // 注意：需要将borrowDay从const改为非const
    }
};

#endif