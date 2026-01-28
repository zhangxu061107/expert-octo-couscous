#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "User.h"
#include "Student.h"
#include "Teacher.h"
#include "BorrowRecord.h"
#include "DataManager.h"
#include <fstream>

const int MAX_BOOKS = 100;
const int MAX_USERS = 50;
const int MAX_RECORDS = 200;

class Library {
private:
    Book** books;           // 图书数组（指针数组）
    User** users;          // 用户数组（指针数组，多态）
    BorrowRecord* records;  // 借阅记录数组
    int bookCount;         // 图书数量
    int userCount;         // 用户数量
    int recordCount;       // 记录数量
    int bookCapacity;      // 图书数组容量
    int userCapacity;      // 用户数组容量
    int recordCapacity;    // 记录数组容量
    int systemDays;        // 系统天数

public:
    // 构造函数
    Library();

    // 拷贝构造函数
    Library(const Library& other);

    // 析构函数
    ~Library();

    // 赋值运算符重载
    Library& operator=(const Library& other);

    // 文件操作
    bool loadFromFile();
    bool saveToFile();

    // 图书管理
    void addBook();
    void deleteBook();
    void modifyBook();
    void displayAllBooks();
    Book* findBookByISBN(const char* isbn);

    // 用户管理
    void registerUser();
    void modifyUser();
    void displayAllUsers();
    User* findUserById(const char* userId);

    // 借阅管理
    void borrowBook();
    void returnBook();
    void renewBook();
    void displayBorrowRecords();

    // 查询功能
    void searchBooks();

    // 系统时间管理
    void advanceSystemDays();
    void checkOverdueBooks();

    // 显示功能
    void showWelcomeAnimation();
    void showMenu() const;

    // 运行系统
    void run();

private:
    // 扩容函数
    void expandBookArray();
    void expandUserArray();
    void expandRecordArray();

    // 辅助函数
    void clearInputBuffer();

    // 私有辅助函数
    void displayBookDetails(Book* book);
    void displayUserDetails(User* user);
};

#endif