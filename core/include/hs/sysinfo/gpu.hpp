#pragma once

#include <string>
#include <optional>
#include <cstdint>
#include <vector>
#include <utility>

namespace hs::sysinfo
{
	class GpuInfo
	{
		std::string name;
		std::string vendor;
		std::optional<std::uint64_t> vram_bytes;
		
		GpuInfo(std::string name, std::string vendor, std::optional<std::uint64_t> vram_bytes) : 
			name(std::move(name)), vendor(std::move(vendor)), vram_bytes(vram_bytes) {}

		public:
		static std::vector<GpuInfo> from_system()
		{
			
		}

		[[nodiscard]] const std::string& get_name() const noexcept { return name; } // gettery, nawet stringów chyba mogą być noexcept?
		[[nodiscard]] const std::string& get_vendor() const noexcept { return vendor; }
		[[nodiscard]] std::optional<std::uint64_t> get_vram_bytes() const noexcept { return vram_bytes; }
	};
}