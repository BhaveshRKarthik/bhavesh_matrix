#include "tests.h"

uint64_t run(const filesystem::path& path) {
    printf_coloured(console_colour::testfile, "Test File %ls: \n\n", path.filename().c_str());

	SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
	HANDLE hControlRead, hControlWrite;
	HANDLE hResultRead, hResultWrite;

	if (!CreatePipe(&hControlRead, &hControlWrite, &sa, 0)) std::exit(0xb1); // parent -> chilld
	SetHandleInformation(hControlWrite, HANDLE_FLAG_INHERIT, 0);

	if (!CreatePipe(&hResultRead, &hResultWrite, &sa, 0)) std::exit(0xb2); // child -> parent
	SetHandleInformation(hResultRead, HANDLE_FLAG_INHERIT, 0);

	STARTUPINFOW si = { sizeof(STARTUPINFOW) };
	si.hStdInput = hControlRead;                     // child stdin = control pipe
	si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE); // console
	si.hStdError = GetStdHandle(STD_ERROR_HANDLE);  // console
	si.dwFlags |= STARTF_USESTDHANDLES;

	PROCESS_INFORMATION pi = {};
	CreateProcessW(path.c_str(), NULL, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi);

	// Write the raw HANDLE value to child's stdin
	DWORD written;
	WriteFile(hControlWrite, &hResultWrite, sizeof(hResultWrite), &written, NULL);
	if (written != sizeof(hResultWrite)) {
		std::exit(0xb3);
	}
	CloseHandle(hControlWrite);

	WaitForSingleObject(pi.hProcess, INFINITE);

	uint64_t num_failed{};
	DWORD bytesRead;
	if (!ReadFile(hResultRead, &num_failed, sizeof(num_failed), &bytesRead, NULL)) {
		std::exit(0xb4);
	}
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	CloseHandle(hResultRead);
	
	printf_coloured(console_colour::white, "\n");
	return num_failed;
}
