#pragma once

#include <string_view>
#include <charconv>
#include <optional>
#include <system_error>

namespace hs::detail
{
	inline std::string_view trim(std::string_view text) // usuwa białe znaki z krańców tekstu
	{
		auto first = text.find_first_not_of(" \t\r\n");
		auto last = text.find_last_not_of(" \t\r\n");

		if (first == std::string_view::npos) // jeżeli ten warunek jest spełniony, to jest też prawdziwy dla last
		{
			return {}; // analogicznie jak dla pustego
		}

		return text.substr(first, last - first + 1);
	}

	template <typename T>
	inline std::optional<T> parse_number(std::string_view text)
	{
		text = trim(text);
		T value{};

		const auto begin = text.data();
		const auto end = text.data() + text.size();

		const auto [ptr, ec] = std::from_chars(begin, end, value);

		if (ec != std::errc{} || ptr != end)
		{
			return std::nullopt;
		}

		return value;
	}
}