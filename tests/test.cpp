#include "pch.h"

#include "test.h"

#pragma warning(push)
#pragma warning(disable : 5051)

static uint64_t num_failed = 0;

struct memleak {};

void test(int n, bool (*f)(void)) {
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);

    bool b = false;
    std::string error;
    [[msvc::maybe_unused]] _CrtMemState begin;
    [[msvc::maybe_unused]] _CrtMemState end;
    [[msvc::maybe_unused]] _CrtMemState diff;
    try {
        _CrtMemCheckpoint(&begin);
        b = f();
        _CrtMemCheckpoint(&end);
        if (_CrtMemDifference(&diff, &begin, &end) != 0) {
            throw memleak{};
        }
        if (!b) error = "FAILED";
    } catch (const std::exception& e) {
        error = typeid(e).name();
        error += ": \"";
        error += e.what();
        error += '\"';
    } catch (memleak) {
        error = "[MEMORY LEAK: ";
        error += std::to_string(diff.lCounts[_NORMAL_BLOCK]);
        error += " block(s); ";
        error += std::to_string(diff.lSizes[_NORMAL_BLOCK]);
        error += " byte(s)]";
        b = false; // b may have been set already to true
    } catch (...) {
        error = "[UNKNOWN ERROR]";
    }

    printf_coloured(console_colour::testcase, "Testcase %d: ", n);

    if (b) {
        puts_coloured(console_colour::passed, "PASSED");
    } else {
        puts_coloured(console_colour::error, error.c_str());
        ++num_failed;
    }
    set_colour(console_colour::white);
}

void end_testcases() {
    HANDLE hResultPipe = nullptr;
    DWORD read;

    if (!ReadFile(GetStdHandle(STD_INPUT_HANDLE), &hResultPipe, sizeof(hResultPipe), &read, NULL)) {
        std::exit(0xb0);
    }

    DWORD written;
    uint64_t results{ num_failed };
    WriteFile(hResultPipe, &results, sizeof(results), &written, NULL);
    if (written != sizeof(results)) {
        std::exit(0xb1);
    }

    CloseHandle(hResultPipe);

    std::exit(0);
}

#pragma warning(pop)
