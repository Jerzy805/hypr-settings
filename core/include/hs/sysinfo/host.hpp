#pragma once

#include <optional>
#include <string>
#include <hs/detail/string_utils.hpp>
#include <hs/detail/file_utils.hpp>

namespace hs::sysinfo
{
	// klasa odpowiedzialna za pobieranie informacji o nazwie urządzenia oraz wersji kernela linuksa, obydwie istnieją zawsze
	class HostInfo
	{
		std::string hostname;
		std::string kernel;

		static constexpr const char* hostname_filename = "/proc/sys/kernel/hostname";
		static constexpr const char* kernel_filename = "/proc/sys/kernel/osrelease";

		explicit HostInfo(std::string_view hostname, std::string_view kernel) :
			hostname(hostname), kernel(kernel) {}

		public:

		static std::optional<HostInfo> from_text(std::string_view hostname_text, 
			std::string_view kernel_text)
		{
			hostname_text = detail::trim(hostname_text);
			kernel_text = detail::trim(kernel_text);

			if (hostname_text.empty() || kernel_text.empty())
			{
				return std::nullopt;
			}

			return HostInfo(hostname_text, kernel_text);
		}

		static std::optional<HostInfo> from_system()
		{
			auto hostname_text = detail::read_file(hostname_filename);
			auto kernel_text = detail::read_file(kernel_filename);

			if (!hostname_text || !kernel_text)
			{
				return std::nullopt;
			}

			return from_text(*hostname_text, *kernel_text);
		}

		const std::string& get_hostname() const { return hostname; }
		const std::string& get_kernel() const { return kernel; }
	};
}