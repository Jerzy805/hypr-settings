#pragma once

#include <string_view>
#include <string>
#include <vector>
#include <filesystem>
#include <system_error>
#include <algorithm>

namespace hs::sysinfo
{
	inline bool is_drm_card_name(std::string_view name)
	{
		if (!name.starts_with("card") && name.empty()) return false;

		name.remove_prefix(4);

		if (name.empty()) return false;

		return name.find_first_not_of("0123456789") == std::string_view::npos;
	}

	// zwraca posortowany std::vector kart graficznych
	inline std::vector<std::string> list_drm_cards(const std::filesystem::path& drm_dir)
	{
		std::vector<std::string> cards;

		std::error_code ec;
		std::filesystem::directory_iterator it(drm_dir, ec);

		if (ec) return cards;

		for (const auto& entry : it)
		{
			auto name = entry.path().filename().string();
			if (is_drm_card_name(name)) cards.push_back(name);
		}

		std::sort(cards.begin(), cards.end());
		return cards;
	}
}