#include "Library.h"
#include "ColorUtils.h"
#include "DisplayUtils.h"
#include <iostream>
#include <cstring>
#include <iomanip>

using namespace std;

// 构造函数
Library::Library() : bookCount(0), userCount(0), recordCount(0),
bookCapacity(10), userCapacity(10), recordCapacity(20),
systemDays(0) {
    Color::init();  // 初始化颜色支持
    books = new Book * [bookCapacity];
    users = new User * [userCapacity];
    records = new BorrowRecord[recordCapacity];

    for (int i = 0; i < bookCapacity; i++) books[i] = nullptr;
    for (int i = 0; i < userCapacity; i++) users[i] = nullptr;

    // 初始化系统天数
    BorrowRecord::setSystemDays(systemDays);
}

// 拷贝构造函数
Library::Library(const Library& other)
    : bookCount(other.bookCount), userCount(other.userCount),
    recordCount(other.recordCount), bookCapacity(other.bookCapacity),
    userCapacity(other.userCapacity), recordCapacity(other.recordCapacity),
    systemDays(other.systemDays) {

    books = new Book * [bookCapacity];
    users = new User * [userCapacity];
    records = new BorrowRecord[recordCapacity];

    for (int i = 0; i < bookCount; i++) {
        books[i] = new Book(*other.books[i]);
    }

    for (int i = 0; i < userCount; i++) {
        // 这里需要根据用户类型动态创建，简化处理
        users[i] = nullptr;
    }

    for (int i = 0; i < recordCount; i++) {
        records[i] = other.records[i];
    }
}

// 析构函数
Library::~Library() {
    // 删除所有图书
    for (int i = 0; i < bookCount; i++) {
        delete books[i];
    }
    delete[] books;

    // 删除所有用户
    for (int i = 0; i < userCount; i++) {
        delete users[i];
    }
    delete[] users;

    // 删除记录数组
    delete[] records;
}

// 赋值运算符重载
Library& Library::operator=(const Library& other) {
    if (this != &other) {
        // 删除当前数据
        for (int i = 0; i < bookCount; i++) {
            delete books[i];
        }
        delete[] books;

        for (int i = 0; i < userCount; i++) {
            delete users[i];
        }
        delete[] users;

        delete[] records;

        // 复制数据
        bookCount = other.bookCount;
        userCount = other.userCount;
        recordCount = other.recordCount;
        bookCapacity = other.bookCapacity;
        userCapacity = other.userCapacity;
        recordCapacity = other.recordCapacity;
        systemDays = other.systemDays;

        books = new Book * [bookCapacity];
        users = new User * [userCapacity];
        records = new BorrowRecord[recordCapacity];

        for (int i = 0; i < bookCount; i++) {
            books[i] = new Book(*other.books[i]);
        }

        for (int i = 0; i < userCount; i++) {
            // 简化处理，实际需要根据类型复制
            users[i] = nullptr;
        }

        for (int i = 0; i < recordCount; i++) {
            records[i] = other.records[i];
        }
    }
    return *this;
}

// 查找图书
Book* Library::findBookByISBN(const char* isbn) {
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i]->getISBN(), isbn) == 0) {
            return books[i];
        }
    }
    return nullptr;
}

// 查找用户
User* Library::findUserById(const char* userId) {
    for (int i = 0; i < userCount; i++) {
        if (users[i]->compareUserId(userId)) {
            return users[i];
        }
    }
    return nullptr;
}

// 添加图书
void Library::addBook() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("ADD NEW BOOK", "Please enter book details:");

    if (bookCount >= bookCapacity) {
        expandBookArray();
    }

    char isbn[20], title[100], author[50], publisher[50];
    int year;
    char special;
    bool isSpecial;

    cout << Color::CYAN << "  ISBN: " << Color::RESET;
    cin >> isbn;
    clearInputBuffer();

    // 检查ISBN是否已存在
    if (findBookByISBN(isbn) != nullptr) {
        DisplayUtils::showErrorBox("Book with ISBN " + string(isbn) + " already exists!");
        return;
    }

    cout << Color::CYAN << "  Title: " << Color::RESET;
    cin.getline(title, 100);

    cout << Color::CYAN << "  Author: " << Color::RESET;
    cin.getline(author, 50);

    cout << Color::CYAN << "  Publisher: " << Color::RESET;
    cin.getline(publisher, 50);

    cout << Color::CYAN << "  Publication Year: " << Color::RESET;
    cin >> year;

    cout << Color::CYAN << "  Is Special Book? (Y/N): " << Color::RESET;
    cin >> special;
    isSpecial = (special == 'Y' || special == 'y');

    // 创建新图书
    books[bookCount] = new Book(isbn, title, author, publisher, year, isSpecial);
    bookCount++;

    DisplayUtils::showSuccessBox(
        "Book added successfully!\n\n" +
        string("Title:     ") + title + "\n" +
        string("ISBN:      ") + isbn + "\n" +
        string("Type:      ") + (isSpecial ? "Special Book" : "Regular Book")
    );

    clearInputBuffer();
}

// 删除图书
void Library::deleteBook() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("DELETE BOOK", "Enter ISBN of the book to delete:");

    char isbn[20];
    cout << Color::CYAN << "  ISBN: " << Color::RESET;
    cin >> isbn;

    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i]->getISBN(), isbn) == 0) {
            string bookTitle = books[i]->getTitle();
            delete books[i];

            // 移动数组元素
            for (int j = i; j < bookCount - 1; j++) {
                books[j] = books[j + 1];
            }
            books[bookCount - 1] = nullptr;
            bookCount--;

            DisplayUtils::showSuccessBox("Book '" + bookTitle + "' has been deleted!");
            return;
        }
    }

    DisplayUtils::showErrorBox("Book with ISBN " + string(isbn) + " not found!");
}

// 修改图书信息
void Library::modifyBook() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("MODIFY BOOK", "Enter ISBN of the book to modify:");

    char isbn[20];
    cout << Color::CYAN << "  ISBN: " << Color::RESET;
    cin >> isbn;

    Book* book = findBookByISBN(isbn);
    if (!book) {
        DisplayUtils::showErrorBox("Book not found!");
        return;
    }

    clearInputBuffer();

    int choice;
    do {
        DisplayUtils::clearScreen();
        DisplayUtils::showMessageBox("MODIFY BOOK: " + string(book->getTitle()),
            "What would you like to modify?");

        cout << Color::CYAN << "  1." << Color::RESET << " Modify Title" << endl;
        cout << Color::CYAN << "  2." << Color::RESET << " Modify Author" << endl;
        cout << Color::CYAN << "  3." << Color::RESET << " Modify Publisher" << endl;
        cout << Color::CYAN << "  4." << Color::RESET << " Modify Publication Year" << endl;
        cout << Color::CYAN << "  5." << Color::RESET << " Modify Book Type" << endl;
        cout << Color::CYAN << "  0." << Color::RESET << " Finish Editing" << endl;
        cout << endl << Color::BRIGHT_GREEN << "  Select option: " << Color::RESET;

        cin >> choice;
        clearInputBuffer();

        switch (choice) {
        case 1: {
            char newTitle[100];
            cout << Color::CYAN << "  New Title: " << Color::RESET;
            cin.getline(newTitle, 100);
            book->setTitle(newTitle);
            DisplayUtils::showSuccessBox("Title updated successfully!");
            break;
        }
        case 2: {
            char newAuthor[50];
            cout << Color::CYAN << "  New Author: " << Color::RESET;
            cin.getline(newAuthor, 50);
            book->setAuthor(newAuthor);
            DisplayUtils::showSuccessBox("Author updated successfully!");
            break;
        }
        case 3: {
            char newPublisher[50];
            cout << Color::CYAN << "  New Publisher: " << Color::RESET;
            cin.getline(newPublisher, 50);
            book->setPublisher(newPublisher);
            DisplayUtils::showSuccessBox("Publisher updated successfully!");
            break;
        }
        case 4: {
            int newYear;
            cout << Color::CYAN << "  New Publication Year: " << Color::RESET;
            cin >> newYear;
            book->setYear(newYear);
            DisplayUtils::showSuccessBox("Publication year updated successfully!");
            clearInputBuffer();
            break;
        }
        case 5: {
            char special;
            cout << Color::CYAN << "  Is Special Book? (Y/N): " << Color::RESET;
            cin >> special;
            book->setIsSpecial(special == 'Y' || special == 'y');
            DisplayUtils::showSuccessBox("Book type updated successfully!");
            clearInputBuffer();
            break;
        }
        case 0:
            DisplayUtils::showSuccessBox("Book modifications saved!");
            break;
        default:
            DisplayUtils::showErrorBox("Invalid option!");
        }

        if (choice != 0) {
            cout << endl;
            Color::info("Press Enter to continue...");
            cin.get();
        }

    } while (choice != 0);
}

// 显示所有图书
void Library::displayAllBooks() {
    if (bookCount == 0) {
        DisplayUtils::showWarningBox("No books found in the library!");
        return;
    }

    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("ALL BOOKS", "Total books in library: " + to_string(bookCount));

    // 显示表格头部
    DisplayUtils::showBookTableHeader();

    int availableCount = 0;
    int specialCount = 0;

    // 显示图书行
    for (int i = 0; i < bookCount; i++) {
        books[i]->displaySimple();
        if (books[i]->isAvailable()) availableCount++;
        if (books[i]->getIsSpecial()) specialCount++;
    }

    // 显示表格底部
    DisplayUtils::showBookTableFooter();

    // 显示统计信息
    DisplayUtils::showStats(bookCount, availableCount, specialCount, bookCount - availableCount);

    cout << endl;
    Color::info("Press Enter to continue...");
    cin.ignore();
    cin.get();
}

// 注册用户
void Library::registerUser() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("REGISTER NEW USER", "Please enter user details:");

    if (userCount >= userCapacity) {
        expandUserArray();
    }

    char userId[20], name[50], password[20], userType;

    cout << Color::CYAN << "  User ID: " << Color::RESET;
    cin >> userId;
    clearInputBuffer();

    // 检查用户ID是否已存在
    if (findUserById(userId) != nullptr) {
        DisplayUtils::showErrorBox("User ID already exists!");
        return;
    }

    cout << Color::CYAN << "  Name: " << Color::RESET;
    cin.getline(name, 50);

    cout << Color::CYAN << "  Password: " << Color::RESET;
    cin.getline(password, 20);

    cout << Color::CYAN << "  User Type (S-Student/T-Teacher): " << Color::RESET;
    cin >> userType;

    User* newUser = nullptr;
    if (userType == 'S' || userType == 's') {
        newUser = new Student(userId, name, password);
    }
    else if (userType == 'T' || userType == 't') {
        newUser = new Teacher(userId, name, password);
    }
    else {
        DisplayUtils::showErrorBox("Invalid user type!");
        return;
    }

    users[userCount] = newUser;
    userCount++;

    string typeStr = (userType == 'S' || userType == 's') ? "Student" : "Teacher";
    DisplayUtils::showSuccessBox(
        "User registered successfully!\n\n" +
        string("Name:      ") + name + "\n" +
        string("User ID:   ") + userId + "\n" +
        string("Type:      ") + typeStr + "\n" +
        string("Max Books: ") + to_string(newUser->getMaxBorrowLimit())
    );

    clearInputBuffer();
}

// 修改用户信息
void Library::modifyUser() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("MODIFY USER", "Enter User ID to modify:");

    char userId[20];
    cout << Color::CYAN << "  User ID: " << Color::RESET;
    cin >> userId;

    User* user = findUserById(userId);
    if (!user) {
        DisplayUtils::showErrorBox("User not found!");
        return;
    }

    clearInputBuffer();

    int choice;
    do {
        DisplayUtils::clearScreen();
        DisplayUtils::showMessageBox("MODIFY USER: " + string(user->getName()),
            "What would you like to modify?");

        cout << Color::CYAN << "  1." << Color::RESET << " Modify Name" << endl;
        cout << Color::CYAN << "  2." << Color::RESET << " Modify Password" << endl;
        cout << Color::CYAN << "  0." << Color::RESET << " Finish Editing" << endl;
        cout << endl << Color::BRIGHT_GREEN << "  Select option: " << Color::RESET;

        cin >> choice;
        clearInputBuffer();

        switch (choice) {
        case 1: {
            char newName[50];
            cout << Color::CYAN << "  New Name: " << Color::RESET;
            cin.getline(newName, 50);
            user->setName(newName);
            DisplayUtils::showSuccessBox("Name updated successfully!");
            break;
        }
        case 2: {
            char newPassword[20];
            cout << Color::CYAN << "  New Password: " << Color::RESET;
            cin.getline(newPassword, 20);
            user->setPassword(newPassword);
            DisplayUtils::showSuccessBox("Password updated successfully!");
            break;
        }
        case 0:
            DisplayUtils::showSuccessBox("User modifications saved!");
            break;
        default:
            DisplayUtils::showErrorBox("Invalid option!");
        }

        if (choice != 0) {
            cout << endl;
            Color::info("Press Enter to continue...");
            cin.get();
        }

    } while (choice != 0);
}

// 显示所有用户
void Library::displayAllUsers() {
    if (userCount == 0) {
        DisplayUtils::showWarningBox("No users found in the system!");
        return;
    }

    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("REGISTERED USERS", "Total users: " + to_string(userCount));

    DisplayUtils::showUserTableHeader();

    int studentCount = 0, teacherCount = 0;
    int totalBorrowed = 0;

    for (int i = 0; i < userCount; i++) {
        string type = (users[i]->getUserType() == 'S') ? "Student" : "Teacher";
        if (type == "Student") studentCount++;
        else teacherCount++;

        DisplayUtils::showUserTableRow(
            users[i]->getUserId(),
            users[i]->getName(),
            type,
            users[i]->getBorrowCount(),
            users[i]->getMaxBorrowLimit()
        );

        totalBorrowed += users[i]->getBorrowCount();
    }

    DisplayUtils::showUserTableFooter();

    // 显示用户统计
    cout << endl;
    DisplayUtils::showMessageBox("USER STATISTICS",
        "Students: " + to_string(studentCount) + "\n" +
        "Teachers: " + to_string(teacherCount) + "\n" +
        "Total Borrowed Books: " + to_string(totalBorrowed) + "\n" +
        "Average per User: " + to_string(userCount > 0 ? (double)totalBorrowed / userCount : 0)
    );

    cout << endl;
    Color::info("Press Enter to continue...");
    cin.ignore();
    cin.get();
}

// 借阅图书
void Library::borrowBook() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("BORROW A BOOK", "Enter borrowing details:");

    char userId[20], isbn[20];

    cout << Color::CYAN << "  User ID: " << Color::RESET;
    cin >> userId;

    cout << Color::CYAN << "  Book ISBN: " << Color::RESET;
    cin >> isbn;

    // 查找用户
    User* user = findUserById(userId);
    if (!user) {
        DisplayUtils::showErrorBox("User not found!");
        return;
    }

    // 查找图书
    Book* book = findBookByISBN(isbn);
    if (!book) {
        DisplayUtils::showErrorBox("Book not found!");
        return;
    }

    // 检查图书是否可借
    if (!book->isAvailable()) {
        DisplayUtils::showErrorBox("Book is already borrowed!");
        return;
    }

    // 检查特殊图书权限
    if (book->getIsSpecial() && !user->canBorrowSpecialBook()) {
        DisplayUtils::showErrorBox("Students cannot borrow special books!");
        return;
    }

    // 检查借阅数量限制
    if (!user->canBorrow()) {
        DisplayUtils::showErrorBox("User has reached maximum borrowing limit!");
        return;
    }

    // 执行借阅
    if (user->borrowBook(isbn, book->getTitle())) {
        book->setAvailable(false);

        // 添加借阅记录
        if (recordCount >= recordCapacity) {
            expandRecordArray();
        }
        records[recordCount] = BorrowRecord(isbn, book->getTitle(), userId, user->getBorrowDuration());
        recordCount++;

        DisplayUtils::showSuccessBox(
            "Book borrowed successfully!\n\n" +
            string("Book:      ") + book->getTitle() + "\n" +
            string("Borrower:  ") + user->getName() + "\n" +
            string("Duration:  ") + to_string(user->getBorrowDuration()) + " days\n" +
            string("Due Date:  Day ") + to_string(systemDays + user->getBorrowDuration())
        );
    }
    else {
        DisplayUtils::showErrorBox(
            "Borrowing failed!\n\n" +
            string("Possible reasons:\n") +
            "• User has reached borrowing limit\n" +
            "• Book is already borrowed\n" +
            "• No permission for special books"
        );
    }

    clearInputBuffer();
}

// 归还图书
void Library::returnBook() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("RETURN BOOK", "Enter book return details:");

    char userId[20], isbn[20];

    cout << Color::CYAN << "  User ID: " << Color::RESET;
    cin >> userId;

    cout << Color::CYAN << "  Book ISBN: " << Color::RESET;
    cin >> isbn;

    // 查找用户
    User* user = findUserById(userId);
    if (!user) {
        DisplayUtils::showErrorBox("User not found!");
        return;
    }

    // 归还图书
    if (user->returnBook(isbn)) {
        // 更新图书状态
        Book* book = findBookByISBN(isbn);
        if (book) {
            book->setAvailable(true);
        }

        // 更新借阅记录
        for (int i = 0; i < recordCount; i++) {
            if (strcmp(records[i].getISBN(), isbn) == 0 &&
                strcmp(records[i].getUserId(), userId) == 0 &&
                !records[i].isReturned()) {
                records[i].setReturned(true);
                break;
            }
        }

        DisplayUtils::showSuccessBox(
            "Book returned successfully!\n\n" +
            string("Book:       ") + (book ? book->getTitle() : "Unknown") + "\n" +
            string("Returned by: ") + user->getName()
        );
    }
    else {
        DisplayUtils::showErrorBox("Return failed! Book not found in user's borrowed list.");
    }

    clearInputBuffer();
}

// 续借图书
void Library::renewBook() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("RENEW BOOK", "Enter book renewal details:");

    char userId[20], isbn[20];

    cout << Color::CYAN << "  User ID: " << Color::RESET;
    cin >> userId;

    cout << Color::CYAN << "  Book ISBN: " << Color::RESET;
    cin >> isbn;

    // 查找用户
    User* user = findUserById(userId);
    if (!user) {
        DisplayUtils::showErrorBox("User not found!");
        return;
    }

    if (user->renewBook(isbn)) {
        // 更新借阅记录
        for (int i = 0; i < recordCount; i++) {
            if (strcmp(records[i].getISBN(), isbn) == 0 &&
                strcmp(records[i].getUserId(), userId) == 0 &&
                !records[i].isReturned()) {
                records[i].renew(user->getBorrowDuration());
                break;
            }
        }

        Book* book = findBookByISBN(isbn);
        DisplayUtils::showSuccessBox(
            "Book renewed successfully!\n\n" +
            string("Book:       ") + (book ? book->getTitle() : "Unknown") + "\n" +
            string("Borrower:   ") + user->getName() + "\n" +
            string("New Duration: ") + to_string(user->getBorrowDuration()) + " days added"
        );
    }
    else {
        DisplayUtils::showErrorBox("Renewal failed! Maximum renewals reached or book not found.");
    }

    clearInputBuffer();
}

// 显示借阅记录
void Library::displayBorrowRecords() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("BORROWING RECORDS", "Enter User ID to view records:");

    char userId[20];
    cout << Color::CYAN << "  User ID: " << Color::RESET;
    cin >> userId;

    // 查找用户
    User* user = findUserById(userId);
    if (!user) {
        DisplayUtils::showErrorBox("User not found!");
        return;
    }

    DisplayUtils::clearScreen();
    user->displayBorrowedBooks();

    cout << endl;
    Color::info("Press Enter to continue...");
    cin.ignore();
    cin.get();
}

// 查询图书
void Library::searchBooks() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("SEARCH BOOKS", "Choose search method:");

    int choice;
    cout << Color::CYAN << "  1." << Color::RESET << " Search by Title" << endl;
    cout << Color::CYAN << "  2." << Color::RESET << " Search by Author" << endl;
    cout << Color::CYAN << "  3." << Color::RESET << " Search by Publisher" << endl;
    cout << Color::CYAN << "  4." << Color::RESET << " Search by ISBN" << endl;
    cout << endl << Color::BRIGHT_GREEN << "  Select option: " << Color::RESET;
    cin >> choice;
    clearInputBuffer();

    char keyword[100];
    cout << Color::CYAN << "  Enter search keyword: " << Color::RESET;
    cin.getline(keyword, 100);

    bool found = false;
    int count = 0;

    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("SEARCH RESULTS", "Searching for: " + string(keyword));

    // 显示表格头部
    DisplayUtils::showBookTableHeader();

    for (int i = 0; i < bookCount; i++) {
        bool match = false;

        switch (choice) {
        case 1:  // 按书名
            match = (strstr(books[i]->getTitle(), keyword) != nullptr);
            break;
        case 2:  // 按作者
            match = (strstr(books[i]->getAuthor(), keyword) != nullptr);
            break;
        case 3:  // 按出版社
            match = (strstr(books[i]->getPublisher(), keyword) != nullptr);
            break;
        case 4:  // 按ISBN
            match = (strcmp(books[i]->getISBN(), keyword) == 0);
            break;
        default:
            DisplayUtils::showErrorBox("Invalid choice!");
            return;
        }

        if (match) {
            books[i]->displaySimple();
            found = true;
            count++;
        }
    }

    // 显示表格底部
    DisplayUtils::showBookTableFooter();

    if (!found) {
        DisplayUtils::showWarningBox("No books found matching your search!");
    }
    else {
        cout << endl;
        Color::success("Found " + to_string(count) + " book(s)");
    }

    cout << endl;
    Color::info("Press Enter to continue...");
    cin.get();
}
// 增加系统天数
void Library::advanceSystemDays() {
    DisplayUtils::clearScreen();
    DisplayUtils::showMessageBox("ADVANCE SYSTEM TIME",
        "Current System Day: " + to_string(systemDays));

    int days;
    cout << Color::CYAN << "  Enter days to advance: " << Color::RESET;
    cin >> days;

    if (days > 0) {
        systemDays += days;
        BorrowRecord::addSystemDays(days);

        DisplayUtils::showSuccessBox(
            "System time advanced by " + to_string(days) + " days!\n\n" +
            string("New System Day: ") + to_string(systemDays)
        );

        // 检查是否有过期图书
        checkOverdueBooks();
    }
    else if (days < 0) {
        DisplayUtils::showErrorBox("Cannot go back in time!");
    }
    else {
        DisplayUtils::showWarningBox("No change in system time.");
    }

    clearInputBuffer();
}

// 检查过期图书
void Library::checkOverdueBooks() {
    bool foundOverdue = false;

    cout << endl;
    DisplayUtils::showMessageBox("OVERDUE BOOKS CHECK",
        "Checking for overdue books on day " + to_string(systemDays));

    for (int i = 0; i < recordCount; i++) {
        if (!records[i].isReturned() && records[i].isOverdue()) {
            if (!foundOverdue) {
                foundOverdue = true;
                cout << endl;
                Color::warning("⚠ OVERDUE BOOKS FOUND:");
                cout << endl;
            }

            cout << Color::RED << "  • " << Color::RESET
                << records[i].getBookTitle() << " (ISBN: " << records[i].getISBN() << ")" << endl;
            cout << "    Borrowed by: " << records[i].getUserId()
                << ", Due: Day " << (records[i].getBorrowDay() + records[i].getBorrowDuration()) << endl;
        }
    }

    if (!foundOverdue) {
        cout << endl;
        Color::success("✓ No overdue books found!");
    }
    else {
        cout << endl;
        Color::warning("Please remind users to return overdue books!");
    }

    cout << endl;
    Color::info("Press Enter to continue...");
    cin.ignore();
    cin.get();
}

// 从文件加载数据
bool Library::loadFromFile() {
    try {
        cout << endl;
        Color::print(Color::BRIGHT_CYAN, "  Loading library data");
        for (int i = 0; i < 3; i++) {
            cout << Color::BRIGHT_YELLOW << "." << Color::RESET;
            cout.flush();
#ifdef _WIN32
            Sleep(300);
#else
            usleep(300000);
#endif
        }
        cout << endl << endl;

        // 加载系统天数
        systemDays = DataManager::loadSystemData();
        BorrowRecord::setSystemDays(systemDays);

        // 加载图书
        bookCount = DataManager::loadBooks(books, bookCapacity);

        // 加载用户
        userCount = DataManager::loadUsers(users, userCapacity);

        // 加载借阅记录
        recordCount = DataManager::loadRecords(records, recordCapacity);

        cout << endl;
        Color::success("Data loaded successfully!");
        cout << Color::CYAN << "  • System Day: " << Color::BRIGHT_WHITE << systemDays << Color::RESET << endl;
        cout << Color::CYAN << "  • Books: " << Color::BRIGHT_WHITE << bookCount << Color::RESET << endl;
        cout << Color::CYAN << "  • Users: " << Color::BRIGHT_WHITE << userCount << Color::RESET << endl;
        cout << Color::CYAN << "  • Records: " << Color::BRIGHT_WHITE << recordCount << Color::RESET << endl;

        return true;
    }
    catch (...) {
        DisplayUtils::showErrorBox("Error loading data from files!");
        return false;
    }
}

// 保存数据到文件
bool Library::saveToFile() {
    try {
        cout << endl;
        Color::print(Color::BRIGHT_CYAN, "  Saving library data");
        for (int i = 0; i < 3; i++) {
            cout << Color::BRIGHT_YELLOW << "." << Color::RESET;
            cout.flush();
#ifdef _WIN32
            Sleep(300);
#else
            usleep(300000);
#endif
        }
        cout << endl << endl;

        // 保存系统天数
        DataManager::saveSystemData(systemDays);

        // 保存图书
        DataManager::saveBooks(books, bookCount);

        // 保存用户
        DataManager::saveUsers(users, userCount);

        // 保存借阅记录
        DataManager::saveRecords(records, recordCount);

        Color::success("Data saved successfully!");

        return true;
    }
    catch (...) {
        DisplayUtils::showErrorBox("Error saving data to files!");
        return false;
    }
}

// 扩容图书数组
void Library::expandBookArray() {
    int newCapacity = bookCapacity * 2;
    Book** newArray = new Book * [newCapacity];

    for (int i = 0; i < bookCount; i++) {
        newArray[i] = books[i];
    }
    for (int i = bookCount; i < newCapacity; i++) {
        newArray[i] = nullptr;
    }

    delete[] books;
    books = newArray;
    bookCapacity = newCapacity;
}

// 扩容用户数组
void Library::expandUserArray() {
    int newCapacity = userCapacity * 2;
    User** newArray = new User * [newCapacity];

    for (int i = 0; i < userCount; i++) {
        newArray[i] = users[i];
    }
    for (int i = userCount; i < newCapacity; i++) {
        newArray[i] = nullptr;
    }

    delete[] users;
    users = newArray;
    userCapacity = newCapacity;
}

// 扩容记录数组
void Library::expandRecordArray() {
    int newCapacity = recordCapacity * 2;
    BorrowRecord* newArray = new BorrowRecord[newCapacity];

    for (int i = 0; i < recordCount; i++) {
        newArray[i] = records[i];
    }

    delete[] records;
    records = newArray;
    recordCapacity = newCapacity;
}

// 清空输入缓冲区
void Library::clearInputBuffer() {
    cin.ignore(1000, '\n');
}

// 显示欢迎动画
void Library::showWelcomeAnimation() {
    DisplayUtils::clearScreen();
    DisplayUtils::showLibraryLogo();

    cout << endl;
    Color::print(Color::BRIGHT_CYAN, "  Initializing Library Management System");
    for (int i = 0; i < 3; i++) {
        cout << Color::BRIGHT_YELLOW << "." << Color::RESET;
        cout.flush();
#ifdef _WIN32
        Sleep(500);
#else
        usleep(500000);
#endif
    }
    cout << endl << endl;

    Color::success("System initialized successfully!");
    Color::info("Press Enter to continue...");
    cin.get();
}

// 显示菜单
void Library::showMenu() const {
    DisplayUtils::clearScreen();
    DisplayUtils::showMenu(systemDays, bookCount, userCount, recordCount);
}

// 运行系统
void Library::run() {
    // 显示欢迎动画
    showWelcomeAnimation();

    // 加载数据
    loadFromFile();

    while (true) {
        showMenu();
        int choice;
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
        case 1: addBook(); break;
        case 2: deleteBook(); break;
        case 3: modifyBook(); break;
        case 4: displayAllBooks(); break;
        case 5: registerUser(); break;
        case 6: modifyUser(); break;
        case 7: displayAllUsers(); break;
        case 8: borrowBook(); break;
        case 9: returnBook(); break;
        case 10: renewBook(); break;
        case 11: displayBorrowRecords(); break;
        case 12: searchBooks(); break;
        case 13: advanceSystemDays(); break;
        case 14: saveToFile(); break;
        case 0:
            saveToFile();
            DisplayUtils::clearScreen();
            DisplayUtils::showMessageBox("THANK YOU",
                "Thank you for using Library Management System!\n"
                "All data has been saved successfully.");
            return;
        default:
            DisplayUtils::showErrorBox("Invalid choice! Please enter 0-14.");
            cout << endl;
            Color::info("Press Enter to continue...");
            cin.get();
        }
    }
}