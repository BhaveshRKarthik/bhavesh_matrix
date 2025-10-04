# pragma once

#pragma warning(disable: 4710 4711 4127 4464)

#define TEST(n) do {bool test_##n(void); test(n, test_##n); } while(0)

#define END_TESTCASES() do { end_testcases(); } while(0)

void test(int n, bool (*f)(void));

[[noreturn]] void end_testcases();

enum class console_colour : int {
    error    = 0x4f,
    passed   = 0x0a,
    white    = 0x0f,
    testset  = 0x09,
    testcase = 0x0e,
    testfile = 0x0b
};

void puts_coloured(console_colour c, const char*);
void printf_coloured(console_colour c, const char*, ...);
void set_colour(console_colour c);

