#pragma once

#include <filesystem>
#include <string>
#include <optional>
#include <utility>

namespace hs::sysinfo
{
	class DeviceInfo
	{
		std::optional<std::string> board_model;
		std::optional<std::string> device_model;

		DeviceInfo(std::optional<std::string> board_model, std::optional<std::string> device_model) :
			board_model(std::move(board_model)), device_model(std::move(device_model)) {}

		public:
		static DeviceInfo from_directory(const std::filesystem::path& dmi_dir)
		{
			return DeviceInfo(std::nullopt, std::nullopt);
		}

		static DeviceInfo from_system()
		{
			return from_directory("/sys/class/dmi/id");
		}

		const std::optional<std::string>& get_board_model() const { return board_model; }
		const std::optional<std::string>& get_device_model() const { return device_model; }
	}
}