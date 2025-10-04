#include "pch.h"
#include "test.h"

void set_colour(console_colour c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)c);
}

void puts_coloured(console_colour c, const char* str) {
    set_colour(c);
    std::fputs(str, stdout);
    set_colour(console_colour::white);
    std::putchar('\n');
}

void printf_coloured(console_colour c, const char* str, ...) {
    set_colour(c);
    va_list vli;
    va_start(vli, str);
    std::vprintf(str, vli);
    va_end(vli);
}