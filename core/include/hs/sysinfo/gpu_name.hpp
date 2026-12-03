#pragma once

#include <string>
#include <optional>
#include <cstdint>
#include <string_view>
#include <format>

namespace hs::sysinfo
{
    inline std::optional<std::string_view> vendor_short_name(std::uint16_t hex)
    {
        switch (hex)
        {
            case 0x10de:return "NVIDIA";
            case 0x1002: return "AMD";
            case 0x8086: return "Intel";
            default: return std::nullopt;
        }
    }

    inline std::string_view bracket_text(std::string_view text)
    {
        const auto open = text.find('[');
        const auto close = text.rfind(']');

        if (open == std::string_view::npos || close == std::string_view::npos
            || close < open) return text;

        return text.substr(open + 1, close - open - 1);
    }

    inline std::string compose_gpu_name(std::uint16_t vendor_id,
        std::uint16_t device_id, const std::optional<std::string>& pci_name)
    {
        const auto vendor = vendor_short_name(vendor_id);

        if (!vendor)
		{
			return std::format("GPU 0x{:04x}:0x{:04x}", vendor_id, device_id);
		}

		if (!pci_name)
		{
			return std::format("{} (0x{:04x})", *vendor, device_id);
		}

		return std::format("{} {}", *vendor, bracket_text(*pci_name));
    }
}