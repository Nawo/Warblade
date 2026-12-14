// Platform headers first: the game headers use `using namespace std;`, which clashes with
// <windows.h> (std::byte vs. byte) when the order is reversed.
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#elif defined(__APPLE__)
#include <climits>
#include <cstdint>
#include <mach-o/dyld.h>
#endif

#include <filesystem>
#include <system_error>

#include "GameSystem.h"

namespace
{
	// Directory of the running executable, so the game can be started from anywhere.
	std::filesystem::path executableDir(const char* argv0)
	{
		std::error_code ec;
#if defined(_WIN32)
		wchar_t buffer[MAX_PATH];
		const DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
		if (length > 0 && length < MAX_PATH)
			return std::filesystem::path(buffer).parent_path();
#elif defined(__APPLE__)
		char buffer[PATH_MAX];
		uint32_t size = sizeof(buffer);
		if (_NSGetExecutablePath(buffer, &size) == 0)
		{
			const auto path = std::filesystem::canonical(buffer, ec);
			if (!ec)
				return path.parent_path();
		}
#elif defined(__linux__)
		const auto path = std::filesystem::read_symlink("/proc/self/exe", ec);
		if (!ec)
			return path.parent_path();
#endif
		return std::filesystem::absolute(argv0, ec).parent_path();
	}

	// Folder that holds Textures/, Sounds/ and Fonts/:
	//   macOS bundle:     Warblade.app/Contents/MacOS/<exe>  ->  Contents/Resources
	//   build / package:  <root>/bin/<exe>                   ->  <root>
	std::filesystem::path assetRoot(const std::filesystem::path& exeDir)
	{
		std::error_code ec;
		for (const auto& candidate : { exeDir / ".." / "Resources", exeDir / "..", exeDir })
			if (std::filesystem::is_directory(candidate / "Textures", ec))
				return candidate;
		return exeDir;
	}
}

int main(int, char* argv[])
{
	// Assets are loaded with relative paths (Textures/..., Sounds/..., Fonts/...).
	std::error_code ec;
	std::filesystem::current_path(assetRoot(executableDir(argv[0])), ec);

	GameSystem game;
	game.run();

	return 0;
}
