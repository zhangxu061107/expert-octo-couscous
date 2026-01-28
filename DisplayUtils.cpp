// DisplayUtils.cpp
#include "DisplayUtils.h"
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <cstdlib>
#include <unistd.h>
#endif

using namespace std;

string DisplayUtils::repeat(char ch, int count) {
    return string(count, ch);
}

string DisplayUtils::centerText(const string& text, int width) {
    if (text.length() >= width) return text;
    int leftPadding = (width - text.length()) / 2;
    int rightPadding = width - text.length() - leftPadding;
    return string(leftPadding, ' ') + text + string(rightPadding, ' ');
}

void DisplayUtils::showMenu(int systemDays, int bookCount, int userCount, int recordCount) {
    cout << endl;
    Color::title("LIBRARY MANAGEMENT SYSTEM V3.0");

    // 统计信息
    cout << Color::BRIGHT_CYAN << "  System Day: " << Color::BRIGHT_YELLOW << systemDays
        << Color::BRIGHT_CYAN << "  │  Books: " << Color::BRIGHT_YELLOW << bookCount
        << Color::BRIGHT_CYAN << "  │  Users: " << Color::BRIGHT_YELLOW << userCount
        << Color::BRIGHT_CYAN << "  │  Records: " << Color::BRIGHT_YELLOW << recordCount
        << Color::RESET << endl;

    cout << Color::BRIGHT_BLUE << repeat('═', 60) << Color::RESET << endl << endl;

    // 左侧菜单
    cout << Color::BRIGHT_WHITE << "   BOOK MANAGEMENT" << Color::RESET << endl;
    cout << "    " << Color::CYAN << "1." << Color::RESET << " Add Book" << string(20, ' ')
        << Color::CYAN << "  2." << Color::RESET << " Delete Book" << endl;
    cout << "    " << Color::CYAN << "3." << Color::RESET << " Modify Book" << string(18, ' ')
        << Color::CYAN << " 4." << Color::RESET << " Display All Books" << endl;
    cout << "    " << Color::CYAN << "12." << Color::RESET << " Search Books" << endl << endl;

    cout << Color::BRIGHT_WHITE << "   USER MANAGEMENT" << Color::RESET << endl;
    cout << "    " << Color::CYAN << "5." << Color::RESET << " Register User" << string(17, ' ')
        << Color::CYAN << "6." << Color::RESET << " Modify User Info" << endl;
    cout << "    " << Color::CYAN << "7." << Color::RESET << " Display All Users" << endl << endl;

    cout << Color::BRIGHT_WHITE << "   BORROWING MANAGEMENT" << Color::RESET << endl;
    cout << "    " << Color::CYAN << "8." << Color::RESET << " Borrow Book" << string(19, ' ')
        << Color::CYAN << "9." << Color::RESET << " Return Book" << endl;
    cout << "    " << Color::CYAN << "10." << Color::RESET << " Renew Book" << string(19, ' ')
        << Color::CYAN << "11." << Color::RESET << " Borrowing Records" << endl << endl;

    cout << Color::BRIGHT_WHITE << "   SYSTEM" << Color::RESET << endl;
    cout << "    " << Color::CYAN << "13." << Color::RESET << " Advance System Days" << string(10, ' ')
        << Color::CYAN << "14." << Color::RESET << " Save Data" << endl;
    cout << "    " << Color::CYAN << "0." << Color::RESET << " Exit System" << endl << endl;

    cout << Color::BRIGHT_BLUE << repeat('═', 60) << Color::RESET << endl;
    cout << Color::BRIGHT_GREEN << "   Select option (0-14): " << Color::RESET;
}

void DisplayUtils::showBookTableHeader() {
    cout << endl;
    // 使用公共接口检查颜色是否启用
    bool colorsEnabled = Color::areColorsEnabled();

    if (colorsEnabled) {
        cout << Color::BRIGHT_BLUE << "┌─────────────────┬───────────────────────────┬──────────────────────┬──────┬───────────┬────────────┐" << Color::RESET << endl;
        cout << Color::BRIGHT_BLUE << "│" << Color::BRIGHT_WHITE << " ISBN" << Color::BRIGHT_BLUE << "            │"
            << Color::BRIGHT_WHITE << " Title" << Color::BRIGHT_BLUE << "                     │"
            << Color::BRIGHT_WHITE << " Author" << Color::BRIGHT_BLUE << "               │"
            << Color::BRIGHT_WHITE << " Year" << Color::BRIGHT_BLUE << " │"
            << Color::BRIGHT_WHITE << " Status" << Color::BRIGHT_BLUE << "    │"
            << Color::BRIGHT_WHITE << " Type" << Color::BRIGHT_BLUE << "      │" << Color::RESET << endl;
        cout << Color::BRIGHT_BLUE << "├─────────────────┼───────────────────────────┼──────────────────────┼──────┼───────────┼───────────┤" << Color::RESET << endl;
    }
    else {
        cout << "┌─────────────────┬───────────────────────────┬──────────────────────┬──────┬─────────┬────────┐" << endl;
        cout << "│ ISBN            │ Title                     │ Author               │ Year │ Status  │ Type   │" << endl;
        cout << "├─────────────────┼───────────────────────────┼──────────────────────┼──────┼─────────┼────────┤" << endl;
    }
}

void DisplayUtils::showBookTableRow(const string& isbn, const string& title,
    const string& author, int year, bool available, bool special) {
    cout << left;
    cout << "│ " << setw(15) << isbn
        << " │ " << setw(25) << (title.length() > 25 ? title.substr(0, 22) + "..." : title)
        << " │ " << setw(20) << (author.length() > 20 ? author.substr(0, 17) + "..." : author)
        << " │ " << setw(4) << year
        << " │ ";

    if (available) {
        Color::print(Color::GREEN, "Available");
        cout << " │ ";
    }
    else {
        Color::print(Color::RED, "Borrowed ");
        cout << " │ ";
    }

    if (special) {
        Color::print(Color::YELLOW, "★ Special");
        cout << " │" << endl;
    }
    else {
        Color::print(Color::CYAN, "☆ Regular");
        cout << " │" << endl;
    }
    cout << Color::RESET;
}

void DisplayUtils::showBookTableFooter() {
    bool colorsEnabled = Color::areColorsEnabled();

    if (colorsEnabled) {
        cout << Color::BRIGHT_BLUE << "└─────────────────┴───────────────────────────┴──────────────────────┴──────┼───────────┼───────────┤" << Color::RESET << endl;
    }
    else {
        cout << "└─────────────────┴───────────────────────────┴──────────────────────┴──────┼───────────┼───────────┤" << endl;
    }
}

void DisplayUtils::showUserTableHeader() {
    cout << endl;
    bool colorsEnabled = Color::areColorsEnabled();

    if (colorsEnabled) {
        cout << Color::BRIGHT_BLUE << "┌─────────────┬────────────────────┬────────────┬────────────┬───────────────┐" << Color::RESET << endl;
        cout << Color::BRIGHT_BLUE << "│" << Color::BRIGHT_WHITE << " User ID" << Color::BRIGHT_BLUE << "     │"
            << Color::BRIGHT_WHITE << " Name" << Color::BRIGHT_BLUE << "               │"
            << Color::BRIGHT_WHITE << " Type" << Color::BRIGHT_BLUE << "       │"
            << Color::BRIGHT_WHITE << " Borrowed" << Color::BRIGHT_BLUE << "   │"
            << Color::BRIGHT_WHITE << " Max Limit" << Color::BRIGHT_BLUE << "     │" << Color::RESET << endl;
        cout << Color::BRIGHT_BLUE << "├─────────────┼────────────────────┼────────────┼────────────┼───────────────┤" << Color::RESET << endl;
    }
    else {
        cout << "┌─────────────┬────────────────────┬────────────┬────────────┬───────────────┐" << endl;
        cout << "│ User ID     │ Name               │ Type       │ Borrowed   │ Max Limit     │" << endl;
        cout << "├─────────────┼────────────────────┼────────────┼────────────┼───────────────┤" << endl;
    }
}

void DisplayUtils::showUserTableRow(const string& id, const string& name,
    const string& type, int borrowed, int maxLimit) {
    cout << left;
    cout << "│ " << setw(11) << id
        << " │ " << setw(18) << (name.length() > 18 ? name.substr(0, 15) + "..." : name)
        << " │ ";

    if (type == "Student") {
        Color::print(Color::CYAN, "Student   ");
    }
    else {
        Color::print(Color::YELLOW, "Teacher   ");
    }

    cout << " │ ";

    // 显示借阅进度
    double percent = (double)borrowed / maxLimit;
    if (percent >= 0.8) {
        Color::print(Color::RED, to_string(borrowed) + "/" + to_string(maxLimit));
    }
    else if (percent >= 0.5) {
        Color::print(Color::YELLOW, to_string(borrowed) + "/" + to_string(maxLimit));
    }
    else {
        Color::print(Color::GREEN, to_string(borrowed) + "/" + to_string(maxLimit));
    }
   
    cout << "        │ " << setw(13) << (to_string(maxLimit) + " books") << " │" << endl;
    cout << Color::RESET;
}

void DisplayUtils::showUserTableFooter() {
    bool colorsEnabled = Color::areColorsEnabled();

    if (colorsEnabled) {
        cout << Color::BRIGHT_BLUE << "└─────────────┴────────────────────┴────────────┴────────────┴───────────────┘" << Color::RESET << endl;
    }
    else {
        cout << "└─────────────┴────────────────────┴────────────┴────────────┴───────────────┘" << endl;
    }
}

void DisplayUtils::showMessageBox(const string& title, const string& message, const char* color) {
    cout << endl;
    string line = repeat('═', 50);
    Color::print(color, "╔" + line + "╗\n");
    Color::print(color, "║" + centerText(title, 50) + "║\n");
    Color::print(color, "╠" + line + "╣\n");

    // 分行显示消息
    size_t pos = 0;
    while (pos < message.length()) {
        string lineText = message.substr(pos, 46);
        if (lineText.length() == 46 && message.length() > pos + 46) {
            size_t lastSpace = lineText.find_last_of(' ');
            if (lastSpace != string::npos) {
                lineText = message.substr(pos, lastSpace);
                pos += lastSpace + 1;
            }
            else {
                pos += 46;
            }
        }
        else {
            pos = message.length();
        }
        Color::print(color, "║ " + lineText + string(59 - lineText.length(), ' ') + "║\n");
    }

    Color::print(color, "╚" + line + "╝\n");
    cout << Color::RESET;
}

void DisplayUtils::showSuccessBox(const string& message) {
    showMessageBox("", message, Color::GREEN);
}

void DisplayUtils::showErrorBox(const string& message) {
    showMessageBox("", message, Color::RED);
}

void DisplayUtils::showWarningBox(const string& message) {
    showMessageBox("", message, Color::YELLOW);
}

void DisplayUtils::showStats(int books, int available, int special, int borrowed) {
    cout << endl;
    Color::title(" LIBRARY STATISTICS");

    cout << Color::CYAN << "  Total Books: " << Color::BRIGHT_WHITE << books << Color::RESET << endl;

    cout << Color::GREEN << "  └─ Available: " << Color::BRIGHT_WHITE << available
        << Color::GREEN << " (" << fixed << setprecision(1) << (books > 0 ? (available * 100.0 / books) : 0) << "%)" << Color::RESET << endl;

    cout << Color::YELLOW << "  └─ Special: " << Color::BRIGHT_WHITE << special
        << Color::YELLOW << " (" << fixed << setprecision(1) << (books > 0 ? (special * 100.0 / books) : 0) << "%)" << Color::RESET << endl;

    cout << Color::RED << "  └─ Borrowed: " << Color::BRIGHT_WHITE << borrowed
        << Color::RED << " (" << fixed << setprecision(1) << (books > 0 ? (borrowed * 100.0 / books) : 0) << "%)" << Color::RESET << endl;

    // 进度条
    cout << endl << Color::CYAN << "  Availability: " << Color::RESET;
    showProgressBar(available, books);
    cout << endl;
}

void DisplayUtils::showProgressBar(int current, int total, int width) {
    if (total == 0) return;

    float percentage = (float)current / total;
    int filled = width * percentage;

    cout << "[";
    for (int i = 0; i < width; i++) {
        if (i < filled) {
            if (percentage > 0.7) {
                Color::print(Color::GREEN, "█");
            }
            else if (percentage > 0.3) {
                Color::print(Color::YELLOW, "█");
            }
            else {
                Color::print(Color::RED, "█");
            }
        }
        else {
            cout << " ";
        }
    }
    cout << "] " << fixed << setprecision(1) << (percentage * 100) << "%";
}

void DisplayUtils::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void DisplayUtils::showLibraryLogo() {
    cout << endl;
    bool colorsEnabled = Color::areColorsEnabled();

    if (colorsEnabled) {
        cout << Color::BRIGHT_CYAN;
        cout << "    ╔═══════════════════════════════════════════════════════════════════╗" << endl;
        cout << "    ║" << Color::BRIGHT_YELLOW << "        ██╗     ██╗██████╗ ██████╗  █████╗ ██████╗ ██╗   ██╗       " << Color::BRIGHT_CYAN << "║" << endl;
        cout << "    ║" << Color::BRIGHT_YELLOW << "        ██║     ██║██╔══██╗██╔══██╗██╔══██╗██╔══██╗╚██╗ ██╔╝       " << Color::BRIGHT_CYAN << "║" << endl;
        cout << "    ║" << Color::BRIGHT_YELLOW << "        ██║     ██║██████╔╝██████╔╝███████║██████╔╝ ╚████╔╝        " << Color::BRIGHT_CYAN << "║" << endl;
        cout << "    ║" << Color::BRIGHT_YELLOW << "        ██║     ██║██╔══██╗██╔══██╗██╔══██║██╔══██╗  ╚██╔╝         " << Color::BRIGHT_CYAN << "║" << endl;
        cout << "    ║" << Color::BRIGHT_YELLOW << "        ███████╗██║██████╔╝██║  ██║██║  ██║██║  ██║   ██║          " << Color::BRIGHT_CYAN << "║" << endl;
        cout << "    ║" << Color::BRIGHT_YELLOW << "        ╚══════╝╚═╝╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝          " << Color::BRIGHT_CYAN << "║" << endl;
        cout << "    ║                                                                   ║" << endl;
        cout << "    ║" << Color::BRIGHT_MAGENTA << "             ┌──────────────────────────────────────┐" << Color::BRIGHT_CYAN << "              ║" << endl;
        cout << "    ║" << Color::BRIGHT_MAGENTA << "             │     LIBRARY SYSTEM OF ZHANGXU        │" << Color::BRIGHT_CYAN << "              ║" << endl;
        cout << "    ║" << Color::BRIGHT_MAGENTA << "             │         Version 3.0 (C++)            │" << Color::BRIGHT_CYAN << "              ║" << endl;
        cout << "    ║" << Color::BRIGHT_MAGENTA << "             └──────────────────────────────────────┘" << Color::BRIGHT_CYAN << "              ║" << endl;
        cout << "    ╚═══════════════════════════════════════════════════════════════════╝" << endl;
        cout << Color::RESET << endl;
    }
    else {
        cout << "    ╔═══════════════════════════════════════════════════════════════╗" << endl;
        cout << "    ║                                                               ║" << endl;
        cout << "    ║                   LIBRARY MANAGEMENT SYSTEM                   ║" << endl;
        cout << "    ║                                                               ║" << endl;
        cout << "    ║           ┌──────────────────────────────────────┐            ║" << endl;
        cout << "    ║           │     LIBRARY SYSTEM OF ZHANGXU        │            ║" << endl;
        cout << "    ║           │         Version 3.0 (C++)            │            ║" << endl;
        cout << "    ║           └──────────────────────────────────────┘            ║" << endl;
        cout << "    ║                                                               ║" << endl;
        cout << "    ╚═══════════════════════════════════════════════════════════════╝" << endl << endl;
    }
}