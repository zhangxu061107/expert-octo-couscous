#include "Library.h"
#include "ColorUtils.h"

int main() {
    // 初始化颜色系统
    Color::init();

    Library library;
    library.run();

    return 0;
}