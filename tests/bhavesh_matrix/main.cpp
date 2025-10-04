#pragma warning(disable: 4464)
#include "../test.h"
#include <cstdlib>
#include <ctime>

int main() {
    std::srand((unsigned int)std::time(nullptr));

    puts_coloured(console_colour::testset, "`static_assert`s");
    TEST(0);

    puts_coloured(console_colour::testset, "\nbasic constructors");
    TEST(1);
    TEST(2);

    puts_coloured(console_colour::testset, "\nconstruction from sized range [std::vector]");
    TEST(3);
    TEST(4);
    TEST(5);
    TEST(6);
    TEST(7);

    puts_coloured(console_colour::testset, "\nconstruction from non-sized range [std::list]");
    TEST(8);
    TEST(9);
    TEST(10);
    TEST(11);
    TEST(12);

    puts_coloured(console_colour::testset, "\nconstruction-time exception checks");
    TEST(13);
    TEST(14);

    puts_coloured(console_colour::testset, "\ncopy constructor checks");
    TEST(15);
    TEST(16);

    END_TESTCASES();
}