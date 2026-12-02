#pragma once

#include <optional>
#include <cstdint>
#include <string_view>
#include <hs/detail/string_utils.hpp>
#include <hs/detail/file_utils.hpp>

namespace hs::sysinfo
{
	class Uptime
	{
		std::uint64_t total_seconds;

		explicit Uptime(std::uint64_t total_seconds) : total_seconds(total_seconds) {}

		public:

		static std::optional<Uptime> from_text(std::string_view text)
		{
			text = detail::trim(text);
			const auto pos = text.find('.');
			text = text.substr(0, pos);

			auto arg = detail::parse_number<std::uint64_t>(text);

			if (!arg) return std::nullopt;

			return Uptime(*arg);
		}

		static std::optional<Uptime> from_system()
		{
			const auto text = detail::read_file("/proc/uptime");

			if (!text) return std::nullopt;

			return from_text(*text);
		}

		std::uint64_t get_total_seconds() const { return total_seconds; }
		std::uint64_t get_days() const { return total_seconds / 86400; }
		std::uint32_t get_hours() const { return static_cast<std::uint32_t>((total_seconds % 86400) / 3600); }
		std::uint32_t get_minutes() const { return static_cast<std::uint32_t>((total_seconds % 3600) / 60); }
	};
}