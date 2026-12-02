#pragma once

#include <fstream>
#include <optional>
#include <sstream>
#include <string>

namespace hs::detail
{
	inline std::optional<std::string> read_file(const char* path)
	{
		std::ifstream file(path);

		if (!file) return std::nullopt;

		std::ostringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}
}