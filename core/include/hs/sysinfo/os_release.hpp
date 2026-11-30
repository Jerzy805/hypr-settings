#pragma once

#include <fstream>
#include <string>
#include <unordered_map>
#include <optional>
#include <string_view>
#include <sstream>

namespace hs::sysinfo
{
	class OsRelease
	{
		std::string name; // NAME
		std::string pretty_name; // PRETTY_NAME
		std::string id; // ID, system id, eg cachyos
		std::optional<std::string> build_id; // BUILD_ID, rolling for arch based distros

		OsRelease(const std::string& name, const std::string& pretty_name, const std::string& id,
			const std::optional<std::string>& build_id) : name(name), pretty_name(pretty_name), id(id), build_id(build_id) {}

		static std::string unquote(std::string_view text)
		{
			if (text.size() >= 2 &&
				(text.front() == '"' || text.front() == '\'') &&
				text.back() == text.front())
			{
				text.remove_prefix(1);
				text.remove_suffix(1);
			}

			return std::string(text);
		}

		static std::optional<std::string> find_value(const std::unordered_map<std::string, std::string>& values,
			const std::string& key)
		{
			const auto it = values.find(key);
			if (it == values.end())
			{
				return std::nullopt;
			}

			return it->second;
		}

		public:
		static OsRelease from_text(std::string_view text)
		{
			std::unordered_map<std::string, std::string> values;

			std::istringstream stream{std::string(text)};
			std::string line;

			while (std::getline(stream, line))
			{
				if (!line.empty() && line.back() == '\r')
				{
					line.pop_back();
				}

				if (line.empty() || line.front() == '#')
				{
					continue;
				}

				const auto pos = line.find('=');
				if (pos == std::string::npos)
				{
					continue;
				}

				values[line.substr(0, pos)] = unquote(std::string_view(line).substr(pos + 1));
			}

			return OsRelease(
				find_value(values, "NAME").value_or("Linux"),
				find_value(values, "PRETTY_NAME").value_or("Linux"),
				find_value(values, "ID").value_or("linux"),
				find_value(values, "BUILD_ID"));
		}

		// Czyta plik z systemu; nullopt, jeśli żadnego nie ma
		static std::optional<OsRelease> from_system()
		{
			for (const char* path : {"/etc/os-release", "/usr/lib/os-release"})
			{
				std::ifstream file(path);
				if (!file)
				{
					continue;
				}

				std::ostringstream buffer;
				buffer << file.rdbuf();
				return from_text(buffer.str());
			}

			return std::nullopt;
		}

		const std::string& get_name() const { return name; }
		const std::string& get_pretty_name() const { return pretty_name; }
		const std::string& get_id() const { return id; }
		const std::optional<std::string>& get_build_id() const { return build_id; }
	};
}