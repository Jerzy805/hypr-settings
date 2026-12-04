#pragma once

#include <optional>
#include <string_view>
#include <string>
#include <algorithm>
#include <cctype>
#include <hs/detail/string_utils.hpp>

namespace hs::sysinfo
{
	// oczyszcza podany tekst źródłowy, odrzucając generyczne informacje i zwracając wartość jedynie dla faktycznych informacji
	inline std::optional<std::string> clean_dmi_value(std::string_view text)
	{
		const auto trimmed = detail::trim(text);

		if (trimmed.empty()) return std::nullopt;

		std::string lower(trimmed);

		std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c)
		{
			return static_cast<char>(std::tolower(c));
		});

		for (const std::string_view trash : {"default string", "to be filled by o.e.m.", "system product name",
			"system manufacturer", "system version", "not specified", "none", "n/a"})
		{
			if (lower == trash) return std::nullopt;
		}

		return std::string(trimmed); // chyba nie trzbea przekazywać trimmed.begin i end?
	}

	
	// decyduje czy urządzenie ma określony model, czyli w praktyce odsiewa urządzenia customowe od produkowanych,
	// true dla urządzeń z określonym modelem i false dla takiego bez
	inline bool has_device_model_chassis(int chassis_type)
	{
		switch(chassis_type)
		{
			case 8: case 9: case 10: case 13: case 14: case 31: case 32: return true;
			default: return false;
		}
	}
}