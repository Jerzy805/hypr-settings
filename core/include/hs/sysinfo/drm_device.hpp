#pragma once

#include <hs/detail/string_utils.hpp>
#include <hs/detail/file_utils.hpp>
#include <hs/sysinfo/uevent.hpp>
#include <filesystem>
#include <cstdint>
#include <optional>
#include <string>

namespace hs::sysinfo
{
	struct DrmDevice
	{
		std::optional<std::uint16_t> vendor_id;
		std::optional<std::uint16_t> device_id;
		std::optional<std::string> driver;

		static DrmDevice read_drm_device(const std::filesystem::path& device_dir)
		{
			std::optional<std::uint16_t> vendor_id;
			std::optional<std::uint16_t> device_id;
			std::optional<std::string> driver;

			if (const auto vendor_id_text = detail::read_file(device_dir/"vendor"))
			{
				vendor_id = detail::parse_hex_id(*vendor_id_text);
			}
			
			if (const auto device_id_text = detail::read_file(device_dir/"device"))
			{
				device_id = detail::parse_hex_id(*device_id_text);
			}

			if (const auto driver_text = detail::read_file(device_dir/"uevent"))
			{
				driver = parse_uevent_driver(*driver_text);
			}

			return DrmDevice(vendor_id, device_id, driver);
		}

		private:
		explicit DrmDevice(std::optional<std::uint16_t> vendor_id, std::optional<std::uint16_t> device_id,
			std::optional<std::string> driver) : vendor_id(vendor_id), device_id(device_id), driver(driver) {}
	};
}