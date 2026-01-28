#include "Book.h"
#include "ColorUtils.h"
#include "DisplayUtils.h"
#include <iomanip>
#include <iostream>
#include <fstream>

using namespace std;

// 默认构造函数
Book::Book() : isbn(nullptr), title(nullptr), author(nullptr),
publisher(nullptr), year(0), available(true), isSpecial(false) {
    copyString(isbn, "");
    copyString(title, "");
    copyString(author, "");
    copyString(publisher, "");
}

// 参数构造函数
Book::Book(const char* isbn, const char* title, const char* author,
    const char* publisher, int year, bool isSpecial)
    : year(year), available(true), isSpecial(isSpecial) {
    copyString(this->isbn, isbn);
    copyString(this->title, title);
    copyString(this->author, author);
    copyString(this->publisher, publisher);
}

// 拷贝构造函数（深拷贝）
Book::Book(const Book& other)
    : year(other.year), available(other.available), isSpecial(other.isSpecial) {
    copyString(isbn, other.isbn);
    copyString(title, other.title);
    copyString(author, other.author);
    copyString(publisher, other.publisher);
}

// 析构函数
Book::~Book() {
    delete[] isbn;
    delete[] title;
    delete[] author;
    delete[] publisher;
}

// 赋值运算符重载
Book& Book::operator=(const Book& other) {
    if (this != &other) {
        delete[] isbn;
        delete[] title;
        delete[] author;
        delete[] publisher;

        copyString(isbn, other.isbn);
        copyString(title, other.title);
        copyString(author, other.author);
        copyString(publisher, other.publisher);

        year = other.year;
        available = other.available;
        isSpecial = other.isSpecial;
    }
    return *this;
}

// 设置书名
void Book::setTitle(const char* newTitle) {
    delete[] title;
    copyString(title, newTitle);
}

// 设置作者
void Book::setAuthor(const char* newAuthor) {
    delete[] author;
    copyString(author, newAuthor);
}

// 设置出版社
void Book::setPublisher(const char* newPublisher) {
    delete[] publisher;
    copyString(publisher, newPublisher);
}

// 显示图书信息
void Book::display() const {
    DisplayUtils::showMessageBox("BOOK DETAILS",
        "ISBN: " + string(isbn ? isbn : "") + "\n" +
        "Title: " + string(title ? title : "") + "\n" +
        "Author: " + string(author ? author : "") + "\n" +
        "Publisher: " + string(publisher ? publisher : "") + "\n" +
        "Year: " + to_string(year) + "\n" +
        "Status: " + string(available ? "Available" : "Borrowed") + "\n" +
        "Type: " + string(isSpecial ? "Special Book" : "Regular Book"));
}

// 简化显示版本（用于列表）
void Book::displaySimple() const {
    // 直接使用DisplayUtils的表格显示函数
    DisplayUtils::showBookTableRow(
        isbn ? isbn : "",
        title ? title : "",
        author ? author : "",
        year,
        available,
        isSpecial
    );
}

// 保存到文件
void Book::saveToFile(ofstream& file) const {
    if (!file.is_open()) return;

    try {
        // 保存字符串长度和内容
        int len = strlen(isbn) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(isbn, len);

        len = strlen(title) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(title, len);

        len = strlen(author) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(author, len);

        len = strlen(publisher) + 1;
        file.write(reinterpret_cast<const char*>(&len), sizeof(int));
        file.write(publisher, len);

        file.write(reinterpret_cast<const char*>(&year), sizeof(int));
        file.write(reinterpret_cast<const char*>(&available), sizeof(bool));
        file.write(reinterpret_cast<const char*>(&isSpecial), sizeof(bool));
    }
    catch (...) {
        cerr << "保存图书数据时发生错误！\n";
    }
}

// 从文件加载
void Book::loadFromFile(ifstream& file) {
    if (!file.is_open()) return;

    try {
        // 读取ISBN
        int len;
        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] isbn;
        isbn = new char[len];
        file.read(isbn, len);

        // 读取书名
        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] title;
        title = new char[len];
        file.read(title, len);

        // 读取作者
        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] author;
        author = new char[len];
        file.read(author, len);

        // 读取出版社
        file.read(reinterpret_cast<char*>(&len), sizeof(int));
        delete[] publisher;
        publisher = new char[len];
        file.read(publisher, len);

        // 读取其他数据
        file.read(reinterpret_cast<char*>(&year), sizeof(int));
        file.read(reinterpret_cast<char*>(&available), sizeof(bool));
        file.read(reinterpret_cast<char*>(&isSpecial), sizeof(bool));
    }
    catch (...) {
        cerr << "读取图书数据时发生错误！\n";
    }
}

// 辅助函数：复制字符串
void Book::copyString(char*& dest, const char* src) {
    if (src == nullptr) {
        dest = new char[1];
        dest[0] = '\0';
    }
    else {
        int len = strlen(src) + 1;
        dest = new char[len];
        for (int i = 0; i < len; i++) {
            dest[i] = src[i];
        }
    }
}