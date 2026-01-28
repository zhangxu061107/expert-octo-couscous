#include "DataManager.h"

using namespace std;

// 文件路径定义
const char* DataManager::BOOKS_FILE = "books.txt";
const char* DataManager::USERS_FILE = "users.txt";
const char* DataManager::RECORDS_FILE = "records.txt";
const char* DataManager::SYSTEM_FILE = "system.txt";

// 保存图书数据
bool DataManager::saveBooks(Book** books, int count) {
    ofstream file(BOOKS_FILE);
    if (!file.is_open()) {
        cerr << "无法打开图书文件进行写入！\n";
        return false;
    }

    try {
        file << count << endl;  // 第一行：图书数量

        for (int i = 0; i < count; i++) {
            if (books[i]) {
                file << books[i]->getISBN() << endl;
                file << books[i]->getTitle() << endl;
                file << books[i]->getAuthor() << endl;
                file << books[i]->getPublisher() << endl;
                file << books[i]->getYear() << endl;
                file << books[i]->isAvailable() << endl;
                file << books[i]->getIsSpecial() << endl;
            }
        }

        cout << "保存了 " << count << " 本图书\n";
        file.close();
        return true;
    }
    catch (...) {
        cerr << "保存图书数据时发生错误！\n";
        file.close();
        return false;
    }
}

// 加载图书数据
int DataManager::loadBooks(Book** books, int maxCount) {
    ifstream file(BOOKS_FILE);
    if (!file.is_open()) {
        cout << "图书文件不存在，将创建新文件。\n";
        return 0;
    }

    try {
        int count;
        file >> count;
        file.ignore();  // 忽略换行符

        if (count > maxCount) {
            count = maxCount;
            cout << "警告：文件中的图书数量超过最大限制，只加载前 " << maxCount << " 本\n";
        }

        for (int i = 0; i < count; i++) {
            char isbn[20];
            char title[100];
            char author[50];
            char publisher[50];
            int year;
            bool available;
            bool isSpecial;

            readLine(file, isbn, sizeof(isbn));
            readLine(file, title, sizeof(title));
            readLine(file, author, sizeof(author));
            readLine(file, publisher, sizeof(publisher));
            file >> year;
            file.ignore();
            file >> available;
            file.ignore();
            file >> isSpecial;
            file.ignore();

            books[i] = new Book(isbn, title, author, publisher, year, isSpecial);
            books[i]->setAvailable(available);
        }

        cout << "加载了 " << count << " 本图书\n";
        file.close();
        return count;
    }
    catch (...) {
        cerr << "加载图书数据时发生错误！\n";
        file.close();
        return 0;
    }
}

// 保存用户数据
bool DataManager::saveUsers(User** users, int count) {
    ofstream file(USERS_FILE);
    if (!file.is_open()) {
        cerr << "无法打开用户文件进行写入！\n";
        return false;
    }

    try {
        file << count << endl;  // 第一行：用户数量

        for (int i = 0; i < count; i++) {
            if (users[i]) {
                // 保存用户类型
                file << users[i]->getUserType() << endl;

                // 保存基本信息
                file << users[i]->getUserId() << endl;
                file << users[i]->getName() << endl;
                file << users[i]->getPassword() << endl;

                // 保存借阅数量
                file << users[i]->getBorrowCount() << endl;

                // 注意：这里简化处理，不保存用户的借阅记录
                // 实际项目中，用户借阅记录应该单独保存
            }
        }

        cout << "保存了 " << count << " 个用户\n";
        file.close();
        return true;
    }
    catch (...) {
        cerr << "保存用户数据时发生错误！\n";
        file.close();
        return false;
    }
}

// 加载用户数据
int DataManager::loadUsers(User** users, int maxCount) {
    ifstream file(USERS_FILE);
    if (!file.is_open()) {
        cout << "用户文件不存在，将创建新文件。\n";
        return 0;
    }

    try {
        int count;
        file >> count;
        file.ignore();  // 忽略换行符

        if (count > maxCount) {
            count = maxCount;
            cout << "警告：文件中的用户数量超过最大限制，只加载前 " << maxCount << " 个\n";
        }

        for (int i = 0; i < count; i++) {
            char userType;
            char userId[20];
            char name[50];
            char password[20];
            int borrowCount;

            file >> userType;
            file.ignore();

            readLine(file, userId, sizeof(userId));
            readLine(file, name, sizeof(name));
            readLine(file, password, sizeof(password));

            file >> borrowCount;
            file.ignore();

            User* user = nullptr;
            if (userType == 'S') {
                user = new Student(userId, name, password);
            }
            else if (userType == 'T') {
                user = new Teacher(userId, name, password);
            }

            if (user) {
                users[i] = user;
            }
        }

        cout << "加载了 " << count << " 个用户\n";
        file.close();
        return count;
    }
    catch (...) {
        cerr << "加载用户数据时发生错误！\n";
        file.close();
        return 0;
    }
}

// 保存借阅记录
bool DataManager::saveRecords(BorrowRecord* records, int count) {
    ofstream file(RECORDS_FILE);
    if (!file.is_open()) {
        cerr << "无法打开借阅记录文件进行写入！\n";
        return false;
    }

    try {
        file << count << endl;  // 第一行：记录数量

        for (int i = 0; i < count; i++) {
            file << records[i].getISBN() << endl;
            file << records[i].getBookTitle() << endl;
            file << records[i].getUserId() << endl;
            file << records[i].getBorrowDay() << endl;
            file << records[i].getBorrowDuration() << endl;
            file << records[i].getRenewCount() << endl;
            file << records[i].isReturned() << endl;
        }

        cout << "保存了 " << count << " 条借阅记录\n";
        file.close();
        return true;
    }
    catch (...) {
        cerr << "保存借阅记录时发生错误！\n";
        file.close();
        return false;
    }
}

// 加载借阅记录
int DataManager::loadRecords(BorrowRecord* records, int maxCount) {
    ifstream file(RECORDS_FILE);
    if (!file.is_open()) {
        cout << "借阅记录文件不存在，将创建新文件。\n";
        return 0;
    }

    try {
        int count;
        file >> count;
        file.ignore();  // 忽略换行符

        if (count > maxCount) {
            count = maxCount;
            cout << "警告：文件中的记录数量超过最大限制，只加载前 " << maxCount << " 条\n";
        }

        for (int i = 0; i < count; i++) {
            char isbn[20];
            char bookTitle[100];
            char userId[20];
            int borrowDay;
            int borrowDuration;
            int renewCount;
            bool returned;

            readLine(file, isbn, sizeof(isbn));
            readLine(file, bookTitle, sizeof(bookTitle));
            readLine(file, userId, sizeof(userId));

            file >> borrowDay;
            file.ignore();
            file >> borrowDuration;
            file.ignore();
            file >> renewCount;
            file.ignore();
            file >> returned;
            file.ignore();

            records[i] = BorrowRecord(isbn, bookTitle, userId, borrowDuration);
            // 手动设置其他属性
            records[i].setReturned(returned);
            // 注意：这里无法直接设置borrowDay，因为它是只读的
            // 实际项目中需要修改BorrowRecord类以支持完整加载
        }

        cout << "加载了 " << count << " 条借阅记录\n";
        file.close();
        return count;
    }
    catch (...) {
        cerr << "加载借阅记录时发生错误！\n";
        file.close();
        return 0;
    }
}

// 保存系统数据
bool DataManager::saveSystemData(int systemDays) {
    ofstream file(SYSTEM_FILE);
    if (!file.is_open()) {
        cerr << "无法打开系统文件进行写入！\n";
        return false;
    }

    try {
        file << systemDays << endl;
        cout << "保存了系统天数: " << systemDays << endl;
        file.close();
        return true;
    }
    catch (...) {
        cerr << "保存系统数据时发生错误！\n";
        file.close();
        return false;
    }
}

// 加载系统数据
int DataManager::loadSystemData() {
    ifstream file(SYSTEM_FILE);
    if (!file.is_open()) {
        cout << "系统文件不存在，将创建新文件。\n";
        return 0;
    }

    try {
        int systemDays;
        file >> systemDays;
        cout << "加载了系统天数: " << systemDays << endl;
        file.close();
        return systemDays;
    }
    catch (...) {
        cerr << "加载系统数据时发生错误！\n";
        file.close();
        return 0;
    }
}

// 工具函数：去掉字符串末尾的换行符
void DataManager::trimNewline(char* str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// 工具函数：安全读取一行
bool DataManager::readLine(ifstream& file, char* buffer, int maxSize) {
    if (!file.getline(buffer, maxSize)) {
        return false;
    }
    trimNewline(buffer);
    return true;
}