#ifndef DISPLAYUTILS_H
#define DISPLAYUTILS_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "ColorUtils.h"

class DisplayUtils {
public:
    // 显示菜单
    static void showMenu(int systemDays, int bookCount, int userCount, int recordCount);

    // 显示图书表格
    static void showBookTableHeader();
    static void showBookTableRow(const std::string& isbn, const std::string& title,
        const std::string& author, int year, bool available, bool special);
    static void showBookTableFooter();

    // 显示用户表格
    static void showUserTableHeader();
    static void showUserTableRow(const std::string& id, const std::string& name,
        const std::string& type, int borrowed, int maxLimit);
    static void showUserTableFooter();

    // 显示消息框
    static void showMessageBox(const std::string& title, const std::string& message,
        const char* color = Color::CYAN);
    static void showSuccessBox(const std::string& message);
    static void showErrorBox(const std::string& message);
    static void showWarningBox(const std::string& message);

    // 显示统计信息
    static void showStats(int books, int available, int special, int borrowed);

    // 显示进度条
    static void showProgressBar(int current, int total, int width = 50);

    // 清屏
    static void clearScreen();

    // ASCII艺术
    static void showLibraryLogo();

private:
    static std::string repeat(char ch, int count);
    static std::string centerText(const std::string& text, int width);
};

#endif