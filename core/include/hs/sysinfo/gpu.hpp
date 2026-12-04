#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <hs/sysinfo/drm_card.hpp>
#include <hs/sysinfo/drm_device.hpp>
#include <hs/sysinfo/gpu_name.hpp>
#include <hs/sysinfo/pci_ids.hpp>
#include <hs/sysinfo/vram.hpp>

namespace hs::sysinfo
{
	class GpuInfo
	{
		std::string name; // model, np rtx 3060
		std::string vendor; // dostawca, np nvidia
		std::optional<std::uint64_t> vram_bytes;

		GpuInfo(std::string name, std::string vendor, std::optional<std::uint64_t> vram_bytes) :
			name(std::move(name)), vendor(std::move(vendor)), vram_bytes(vram_bytes) {}

		public:
		static std::vector<GpuInfo> from_system() // zwraca wykryte urządzenia gpu
		{
			return from_directory("/sys/class/drm", PciIds::from_system());
		}

		static std::vector<GpuInfo> from_directory(const std::filesystem::path& drm_dir, const PciIds& db) //werwerwr
		{
			std::vector<GpuInfo> results;

			for (const auto& card : list_drm_cards(drm_dir))
			{
				const auto dev = DrmDevice::read_drm_device(drm_dir / card / "device");
				std::string name;
				std::string vendor;

				if (dev.vendor_id && dev.device_id)
				{
					const auto pci_name = db.device_name(*dev.vendor_id, *dev.device_id);
					name = compose_gpu_name(*dev.vendor_id, *dev.device_id, pci_name);
				}
				else if (dev.driver)
				{
					name = *dev.driver;
				}
				else
				{
					continue; // karta bez żadnych danych
				}

				if (dev.vendor_id)
				{
					if (const auto short_name = vendor_short_name(*dev.vendor_id))
					{
						vendor = std::string(*short_name);
					}
				}

				results.push_back(GpuInfo(std::move(name), std::move(vendor), read_vram_bytes(drm_dir/card/"device")));
			}

			return results;
		}

		[[nodiscard]] const std::string& get_name() const noexcept { return name; }
		[[nodiscard]] const std::string& get_vendor() const noexcept { return vendor; }
		[[nodiscard]] std::optional<std::uint64_t> get_vram_bytes() const noexcept { return vram_bytes; }
	};
}