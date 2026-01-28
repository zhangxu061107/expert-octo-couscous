#ifndef BOOK_H
#define BOOK_H

#include <iostream>

class Book {
private:
    char* isbn;           // ISBN号
    char* title;          // 书名
    char* author;         // 作者
    char* publisher;      // 出版社
    int year;             // 出版年份
    bool available;       // 是否可借
    bool isSpecial;       // 是否为特殊图书

public:
    // 构造函数
    Book();
    Book(const char* isbn, const char* title, const char* author,
        const char* publisher, int year, bool isSpecial = false);

    // 拷贝构造函数（深拷贝）
    Book(const Book& other);

    // 析构函数
    ~Book();

    // 赋值运算符重载
    Book& operator=(const Book& other);

    // Getter方法
    const char* getISBN() const { return isbn; }
    const char* getTitle() const { return title; }
    const char* getAuthor() const { return author; }
    const char* getPublisher() const { return publisher; }
    int getYear() const { return year; }
    bool isAvailable() const { return available; }
    bool getIsSpecial() const { return isSpecial; }

    // Setter方法
    void setAvailable(bool status) { available = status; }
    void setTitle(const char* newTitle);
    void setAuthor(const char* newAuthor);
    void setPublisher(const char* newPublisher);
    void setYear(int newYear) { year = newYear; }
    void setIsSpecial(bool special) { isSpecial = special; }

    // 显示图书信息
    void display() const;

    // 简化显示版本（用于列表）
    void displaySimple() const;

    // 保存到文件
    void saveToFile(std::ofstream& file) const;

    // 从文件加载
    void loadFromFile(std::ifstream& file);

private:
    // 辅助函数：复制字符串
    void copyString(char*& dest, const char* src);
};

#endif