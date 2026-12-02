#pragma once

#include <string_view>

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
}