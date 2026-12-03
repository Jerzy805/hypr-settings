#pragma once

#include <string_view>

namespace hs::sysinfo
{
	inline bool is_drm_card_name(std::string_view name)
	{
		if (!name.starts_with("card") && name.empty()) return false;

		name.remove_prefix(4);

		if (name.empty()) return false;

		return name.find_first_not_of("0123456789") == std::string_view::npos;
	}
}