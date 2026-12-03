#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <sstream>
#include <hs/detail/string_utils.hpp>
#include <hs/detail/file_utils.hpp>

namespace hs::sysinfo
{
	class PciIds
	{
		std::unordered_map<std::uint32_t, std::string> devices;

		static constexpr std::uint32_t make_key(std::uint16_t vendor, std::uint16_t device)
		{
			return (std::uint32_t{vendor} << 16) | device;
		}

		public:
		static PciIds from_text(std::string_view text)
		{
			PciIds db;
			std::optional<std::uint16_t> current_vendor;

			std::istringstream stream{std::string(text)};
			std::string line;

			while (std::getline(stream, line))
			{
				if (!line.empty() && line.back() == '\r') line.pop_back();

				if (line.starts_with('#')) continue; // nie czytamy zakomentowanych linijek

				auto tabs = line.find_first_not_of('\t');

				if (tabs == std::string::npos)
				{
					continue;
				}
				else if (tabs == 0)
				{
					current_vendor = detail::parse_hex(line.substr(0, 4));
				}
				else if (tabs == 1)
				{
					if (current_vendor)
					{
						const std::string_view rest = std::string_view(line).substr(1);
						const auto id = detail::parse_hex(rest.substr(0, 4));
						
						if (id)
						{
							const auto name = detail::trim(rest.substr(4));
							db.devices[make_key(*current_vendor, *id)] = std::string(name);
						}
					}
				}
			}

			return db;
		}

		static PciIds from_system()
		{
			for (const char* path : {"/usr/share/hwdata/pci.ids", "/usr/share/misc/pci.ids", 
				"/usr/share/pci.ids"})
			{
				if (auto text = detail::read_file(path))
				{
					return from_text(*text);
				}
			}

			return PciIds{};
		}

		std::optional<std::string> device_name(std::uint16_t vendor, std::uint16_t device) const
		{
			auto it = devices.find(make_key(vendor, device));

			if (it == devices.end()) return std::nullopt;
			return it->second;
		}
	};
}