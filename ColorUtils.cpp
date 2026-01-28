#include "ColorUtils.h"
#include <iostream>

#ifdef _WIN32
bool Color::isWindows = true;
#else
bool Color::isWindows = false;
#endif
bool Color::colorsEnabled = false;

// ANSI转义序列
const char* Color::RESET = "\033[0m";
const char* Color::BLACK = "\033[30m";
const char* Color::RED = "\033[31m";
const char* Color::GREEN = "\033[32m";
const char* Color::YELLOW = "\033[33m";
const char* Color::BLUE = "\033[34m";
const char* Color::MAGENTA = "\033[35m";
const char* Color::CYAN = "\033[36m";
const char* Color::WHITE = "\033[37m";
const char* Color::BRIGHT_BLACK = "\033[90m";
const char* Color::BRIGHT_RED = "\033[91m";
const char* Color::BRIGHT_GREEN = "\033[92m";
const char* Color::BRIGHT_YELLOW = "\033[93m";
const char* Color::BRIGHT_BLUE = "\033[94m";
const char* Color::BRIGHT_MAGENTA = "\033[95m";
const char* Color::BRIGHT_CYAN = "\033[96m";
const char* Color::BRIGHT_WHITE = "\033[97m";
const char* Color::BG_BLACK = "\033[40m";
const char* Color::BG_RED = "\033[41m";
const char* Color::BG_GREEN = "\033[42m";
const char* Color::BG_YELLOW = "\033[43m";
const char* Color::BG_BLUE = "\033[44m";
const char* Color::BG_MAGENTA = "\033[45m";
const char* Color::BG_CYAN = "\033[46m";
const char* Color::BG_WHITE = "\033[47m";
const char* Color::BOLD = "\033[1m";
const char* Color::DIM = "\033[2m";
const char* Color::UNDERLINE = "\033[4m";
const char* Color::BLINK = "\033[5m";
const char* Color::REVERSE = "\033[7m";
const char* Color::HIDDEN = "\033[8m";

void Color::init() {
#ifdef _WIN32
    // Windows启用虚拟终端序列
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (SetConsoleMode(hOut, dwMode)) {
        colorsEnabled = true;
    }
#else
    colorsEnabled = true;
#endif
}

void Color::print(const char* color, const std::string& text) {
    if (colorsEnabled) {
        std::cout << color << text << RESET;
    }
    else {
        std::cout << text;
    }
}

void Color::print(const char* color, const char* text) {
    if (colorsEnabled) {
        std::cout << color << text << RESET;
    }
    else {
        std::cout << text;
    }
}

void Color::println(const char* color, const std::string& text) {
    if (colorsEnabled) {
        std::cout << color << text << RESET << std::endl;
    }
    else {
        std::cout << text << std::endl;
    }
}

void Color::success(const std::string& text) {
    println(GREEN, " " + text);
}

void Color::error(const std::string& text) {
    println(RED, " " + text);
}

void Color::warning(const std::string& text) {
    println(YELLOW, " " + text);
}

void Color::info(const std::string& text) {
    println(CYAN, " " + text);
}

void Color::title(const std::string& text) {
    std::cout << std::endl;
    if (colorsEnabled) {
        std::cout << BRIGHT_BLUE << "╔══════════════════════════════════════════════════════════════════╗" << RESET << std::endl;
        std::cout << BRIGHT_BLUE << "║" << RESET << std::string(66, ' ') << BRIGHT_BLUE << "║" << RESET << std::endl;
        std::cout << BRIGHT_BLUE << "║" << RESET << BRIGHT_WHITE << "  " << text << std::string(66 - text.length() - 2, ' ') << BRIGHT_BLUE << "║" << RESET << std::endl;
        std::cout << BRIGHT_BLUE << "║" << RESET << std::string(66, ' ') << BRIGHT_BLUE << "║" << RESET << std::endl;
        std::cout << BRIGHT_BLUE << "╚══════════════════════════════════════════════════════════════════╝" << RESET << std::endl;
    }
    else {
        std::cout << "╔══════════════════════════════════════════════════════════════════╗" << std::endl;
        std::cout << "║                                                                  ║" << std::endl;
        std::cout << "║  " << text << std::string(56 - text.length(), ' ') << "║" << std::endl;
        std::cout << "║                                                                  ║" << std::endl;
        std::cout << "╚══════════════════════════════════════════════════════════════════╝" << std::endl;
    }
    std::cout << std::endl;
}