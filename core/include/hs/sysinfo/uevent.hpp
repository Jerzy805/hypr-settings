#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <sstream>
#include <hs/detail/string_utils.hpp>

namespace hs::sysinfo
{
	inline std::optional<std::string> parse_uevent_driver(std::string_view text)
	{
		std::istringstream stream{std::string(text)};
		std::string line;

		while (std::getline(stream, line))
		{
			if (!line.empty() && line.back() == '\r') line.pop_back(); // usuwamy końcowe \r

			const auto pos = line.find('=');
			if (pos == std::string::npos) continue;

			if (line.substr(0, pos) == "DRIVER")
			{
				const auto result = detail::trim(line.substr(pos + 1));
				if (result.empty()) return std::nullopt;
				return std::string(result);
			}
		}

		return std::nullopt;
	}
}