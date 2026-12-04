#pragma once

#include <optional>
#include <cstdint>
#include <filesystem>
#include <hs/detail/string_utils.hpp>
#include <hs/detail/file_utils.hpp>

namespace hs::sysinfo
{
	inline std::optional<std::uint64_t> read_vram_bytes(const std::filesystem::path& device_dir)
	{
		const auto text = detail::read_file(device_dir/"mem_info_vram_total");

		if (!text) return std::nullopt;

		const auto value = detail::parse_number<std::uint64_t>(*text);

		if (!value || value == 0) return std::nullopt;

		return value;
	}
}