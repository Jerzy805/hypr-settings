#pragma once

#include <filesystem>
#include <string>
#include <optional>
#include <utility>

#include <hs/detail/file_utils.hpp>
#include <hs/detail/string_utils.hpp>
#include <hs/sysinfo/dmi.hpp>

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
			auto board_name = detail::read_file(dmi_dir/"board_name");

			// obiekty które będziemy przekazywali jako parametry konstruktora
			std::optional<std::string> board, device;
			
			if (board_name)
			{
				board = clean_dmi_value(*board_name);
			}

			auto chassis_type = detail::read_file(dmi_dir/"chassis_type");

			if (chassis_type)
			{
				auto number = detail::parse_number<int>(*chassis_type);

				if (number)
				{
					if (has_device_model_chassis(*number))
					{
						auto product = detail::read_file(dmi_dir/"product_name");

						if (product)
						{
							device = clean_dmi_value(*product);
						}
					}
				}
			}

			return DeviceInfo(board, device);
		}

		static DeviceInfo from_system()
		{
			return from_directory("/sys/class/dmi/id");
		}

		const std::optional<std::string>& get_board_model() const { return board_model; }
		const std::optional<std::string>& get_device_model() const { return device_model; }
	};
}