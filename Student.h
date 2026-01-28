#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
public:
    // 构造函数
    Student();
    Student(const char* userId, const char* name, const char* password);

    // 实现纯虚函数
    int getMaxBorrowLimit() const override;
    int getBorrowDuration() const override;
    int getMaxRenewals() const override;
    bool canBorrowSpecialBook() const override;
    void displayInfo() const override;
    char getUserType() const override;

    // 保存到文件
    void saveToFile(std::ofstream& file) const override;
};

#endif