#pragma once

#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <filesystem>

namespace hs::detail
{
	inline std::optional<std::string> read_file(const std::filesystem::path& path)
	{
		std::ifstream file(path);

		if (!file) return std::nullopt;

		std::ostringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}
}