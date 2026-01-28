#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "Book.h"
#include "User.h"
#include "Student.h"
#include "Teacher.h"
#include "BorrowRecord.h"
#include <fstream>
#include <iostream>
#include <cstring>

class DataManager {
private:
    static const char* BOOKS_FILE;
    static const char* USERS_FILE;
    static const char* RECORDS_FILE;
    static const char* SYSTEM_FILE;

public:
    // 保存数据
    static bool saveBooks(Book** books, int count);
    static bool saveUsers(User** users, int count);
    static bool saveRecords(BorrowRecord* records, int count);
    static bool saveSystemData(int systemDays);

    // 加载数据
    static int loadBooks(Book** books, int maxCount);
    static int loadUsers(User** users, int maxCount);
    static int loadRecords(BorrowRecord* records, int maxCount);
    static int loadSystemData();

    // 工具函数
    static void trimNewline(char* str);
    static bool readLine(std::ifstream& file, char* buffer, int maxSize);
};

#endif