#pragma once

#include <string>
#include <optional>
#include <string_view>
#include <set>
#include <utility>
#include <sstream>
#include <hs/detail/string_utils.hpp>
#include <hs/detail/file_utils.hpp>
#include <charconv>
#include <cstdint>
#include <system_error>
#include <filesystem>

namespace hs::sysinfo
{
	class CpuInfo
	{
		std::string model;
		std::uint32_t threads;
		std::optional<std::uint32_t> cores;
		std::optional<std::uint32_t> base_freq_khz;
		std::optional<std::uint32_t> max_freq_khz;

		static constexpr const char* base_freq_path = "/sys/devices/system/cpu/cpu0/cpufreq/base_frequency";
		static constexpr const char* max_freq_path  = "/sys/devices/system/cpu/cpu0/cpufreq/cpuinfo_max_freq";

		CpuInfo(std::string model, std::uint32_t threads, std::optional<std::uint32_t> cores,
        	std::optional<std::uint32_t> base_freq_khz, std::optional<std::uint32_t> max_freq_khz) : 
			model(std::move(model)), threads(threads), cores(cores), base_freq_khz(base_freq_khz), 
			max_freq_khz(max_freq_khz) {}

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

		static std::optional<std::uint32_t> read_khz(const std::filesystem::path& path)
		{
			const auto text = detail::read_file(path);

			if (!text) return std::nullopt;

			return detail::parse_number<std::uint32_t>(*text);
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

			return CpuInfo(std::move(model), threads, cores_count, std::nullopt, std::nullopt);
		}

		static std::optional<CpuInfo> from_system()
		{
			const auto text = detail::read_file("/proc/cpuinfo");

			if (!text)
			{
				return std::nullopt;
			}

			auto cpu = from_text(*text);

			if (!cpu) return std::nullopt;

			cpu->base_freq_khz = read_khz(base_freq_path);
			cpu->max_freq_khz = read_khz(max_freq_path);

			return cpu;
		}

		// do implementacji
		const std::string& get_model() const { return model; }
		std::uint32_t get_threads() const { return threads; }
		std::optional<std::uint32_t> get_cores() const { return cores; }
		std::optional<std::uint32_t> get_base_freq_khz() const { return base_freq_khz; }
		std::optional<std::uint32_t> get_max_freq_khz() const { return max_freq_khz; }
	};
}