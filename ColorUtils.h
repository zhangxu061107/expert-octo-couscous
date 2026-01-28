#ifndef COLORUTILS_H
#define COLORUTILS_H

#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

class Color {
public:
    // ANSI颜色代码
    static const char* RESET;
    static const char* BLACK;
    static const char* RED;
    static const char* GREEN;
    static const char* YELLOW;
    static const char* BLUE;
    static const char* MAGENTA;
    static const char* CYAN;
    static const char* WHITE;
    static const char* BRIGHT_BLACK;
    static const char* BRIGHT_RED;
    static const char* BRIGHT_GREEN;
    static const char* BRIGHT_YELLOW;
    static const char* BRIGHT_BLUE;
    static const char* BRIGHT_MAGENTA;
    static const char* BRIGHT_CYAN;
    static const char* BRIGHT_WHITE;

    // 背景色
    static const char* BG_BLACK;
    static const char* BG_RED;
    static const char* BG_GREEN;
    static const char* BG_YELLOW;
    static const char* BG_BLUE;
    static const char* BG_MAGENTA;
    static const char* BG_CYAN;
    static const char* BG_WHITE;

    // 样式
    static const char* BOLD;
    static const char* DIM;
    static const char* UNDERLINE;
    static const char* BLINK;
    static const char* REVERSE;
    static const char* HIDDEN;

    // 初始化（Windows需要）
    static void init();

    // 带颜色的输出
    static void print(const char* color, const std::string& text);
    static void print(const char* color, const char* text);
    static void println(const char* color, const std::string& text);

    // 预定义的颜色组合
    static void success(const std::string& text);
    static void error(const std::string& text);
    static void warning(const std::string& text);
    static void info(const std::string& text);
    static void title(const std::string& text);

    // 获取颜色是否启用
    static bool areColorsEnabled() { return colorsEnabled; }

private:
    static bool isWindows;
    static bool colorsEnabled;  // 设为private，但提供访问函数

    // 声明DisplayUtils为友元类
    friend class DisplayUtils;
};

#endif