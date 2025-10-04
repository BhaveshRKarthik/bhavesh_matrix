#include "tests.h"

int main() {
	uint64_t num_failed = 0;

	auto dir = filesystem::current_path();
	for (auto& entry : filesystem::directory_iterator(dir)) {
		if (entry.status().type() != filesystem::file_type::regular) continue;

		filesystem::path path = entry.path();
		if (path.extension() == ".exe" && path.filename() != "RunTests.exe") {
			num_failed += run(path);
		}
	}

	if (num_failed != 0) {
        printf_coloured(console_colour::error, "Result: ");;
		if (num_failed != 1) printf_coloured(console_colour::error, "%llu testcases FAILED\n", num_failed);
		else puts_coloured(console_colour::error, "1 testcase FAILED");
	}
	else {
        printf_coloured(console_colour::white, "Result: ");
        puts_coloured(console_colour::passed, "PASSED");
	}
	set_colour(console_colour::white);
}
