#pragma once

#include <cstdio>
#include <vector>
#include <string>

#include "bhavesh_basic.h"
#include "test.h"

#ifdef BHAVESH_CXX17
#include <filesystem>
namespace filesystem {
	using namespace std::filesystem;
}
#else
#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING
#include <experimental/filesystem>
namespace filesystem {
	using namespace std::experimental::filesystem;
}
#endif

#define WINDOWS_LEAN_AND_MEAN
#include <Windows.h>

uint64_t run(const filesystem::path& path);
