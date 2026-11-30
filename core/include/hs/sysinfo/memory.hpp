#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <fstream>
#include <sstream>
#include <charconv>
#include <system_error>

namespace hs::sysinfo
{
	class MemoryInfo
	{
		std::uint64_t total_kib;

		explicit MemoryInfo(std::uint64_t total_kib) : total_kib(total_kib) {}

		public:
		static std::optional<MemoryInfo> from_system()
		{
			std::ifstream file("/proc/meminfo");

			if (!file)
			{
				return std::nullopt;
			}

			std::string line;

			while (std::getline(file, line))
			{
				if (line.starts_with("MemTotal:"))
				{
					std::stringstream ss(line);
					std::string buffer;

					ss >> buffer >> buffer;

					// specjalny scope żeby zmienna test żyła możliwie jak najkrócej
					{
						std::string test; // specjalna zmienna tymczasowa do sprawdzenia czy jest na końcu "kB"
						if (!(ss >> test) || test != "kB")
						{
							return std::nullopt;
						}
					}

					std::uint64_t total = 0;
					const char* begin = buffer.data();
					const char* end = buffer.data() + buffer.size();

					auto [ptr, ec] = std::from_chars(begin, end, total);

					if (ec != std::errc{} || ptr != end)
					{
						return std::nullopt;
					}

					return MemoryInfo(total);
				}
			}

			// jakimś cudem nie znalazło tej informacji, zwracamy std::nullopt
			return std::nullopt;
		}

		std::uint64_t get_total_kib() const
		{
			return total_kib;
		}
	};
}