#pragma once

#include <string>
#include <optional>
#include <string_view>
#include <fstream>
#include <set>
#include <utility> // dla std::pair
#include <sstream>
#include <hs/detail/string_utils.hpp>
#include <charconv>
#include <cstdint>
#include <system_error>

namespace hs::sysinfo
{
	class CpuInfo
	{
		std::string model;
		std::uint32_t threads;
		std::optional<std::uint32_t> cores;
		std::optional<std::uint32_t> base_freq_khz;
		std::optional<std::uint32_t> max_freq_khz;

		CpuInfo(std::string model, std::uint32_t threads, std::optional<std::uint32_t> cores) :
			model(std::move(model)), threads(threads), cores(cores) {}

		static std::optional<int> parse_int(std::string_view text)
		{
			int value = 0;
			auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
			if (ec != std::errc{} || ptr != text.data() + text.size())
			{
				return std::nullopt;
			}
			return value;
		}

		public:
		static std::optional<CpuInfo> from_text(std::string_view cpuinfo_text)
		{
			std::set<std::pair<int, int>> phycisal_cores;

			std::istringstream stream{std::string(cpuinfo_text)};
			std::string line;

			std::string model = "";

			std::uint32_t threads = 0;
			
			std::set<std::pair<int, int>> unique_cores;
			std::optional<int> physical_id;
			std::optional<int> core_id;		

			while (std::getline(stream, line))
			{
				const auto trimmed = detail::trim(line);

				if (trimmed.empty())
				{
					if (physical_id && core_id)
					{
						unique_cores.insert({*physical_id, *core_id});
					}

					physical_id.reset();
					core_id.reset();
					continue;
				}

				const auto pos = trimmed.find(':');
				if (pos == std::string_view::npos)
				{
					continue;
				}

				const auto key = detail::trim(trimmed.substr(0, pos));
				const auto value = detail::trim(trimmed.substr(pos + 1));

				if (key == "processor")
				{
					threads++;
				}
				else if (key == "model name")
				{
					if (model.empty()) model = std::string(value);
				}
				else if (key == "physical id")
				{
					physical_id = parse_int(value);
				}
				else if (key == "core id")
				{
					core_id = parse_int(value);
				}
			}

			if (physical_id && core_id)
			{
				unique_cores.insert({*physical_id, *core_id});
			}

			if (threads == 0)
			{
				return std::nullopt;
			}

			std::optional<std::uint32_t> cores_count;
			if (!unique_cores.empty())
			{
				cores_count = static_cast<std::uint32_t>(unique_cores.size());
			}

			return CpuInfo(std::move(model), threads, cores_count);
		}

		static std::optional<CpuInfo> from_system()
		{
			std::ifstream file("/proc/cpuinfo");

			if (!file)
			{
				return std::nullopt;
			}

			std::ostringstream buffer;
			buffer << file.rdbuf();
			return from_text(buffer.str());
		}

		// do implementacji
		const std::string& get_model() const { return model; }
		std::uint32_t get_threads() const { return threads; }
		std::optional<std::uint32_t> get_cores() const { return cores; }
		std::optional<std::uint32_t> get_base_freq_khz() const { return base_freq_khz; }
		std::optional<std::uint32_t> get_max_freq_khz() const { return max_freq_khz; }
	};
}