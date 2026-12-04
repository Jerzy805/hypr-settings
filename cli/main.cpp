#include <hs/sysinfo/sysinfo.hpp>
#include <iostream>

int main()
{
	using hs::sysinfo::OsRelease;

	if (const auto real = OsRelease::from_system())
	{
		std::cout << real->get_pretty_name() << '\n';
		std::cout << real->get_name() << '\n';
		std::cout << *real->get_build_id() << '\n';
		std::cout << real->get_id() << '\n';
	}
	else
	{
		std::cout << "nie znaleziono os-release\n";
	}

	if (const auto mem = hs::sysinfo::MemoryInfo::from_system())
	{
		std::cout << mem->get_total_kib() / 1024.0 / 1024.0 << " GiB\n";
	}

	const auto cpu = hs::sysinfo::CpuInfo::from_system();

	if (cpu)
	{
		std::cout << cpu->get_model() << '\n'
				<< cpu->get_threads() << " watkow\n";

		if (const auto cores = cpu->get_cores())
		{
			std::cout << *cores << " rdzeni\n";
		}
	}
	else
	{
		std::cout << "nie udalo sie odczytac cpu\n";
	}

	if (const auto base = cpu->get_base_freq_khz())
	{
		std::cout << "baza: " << *base / 1000.0 << " MHz\n";
	}

	if (const auto max = cpu->get_max_freq_khz())
	{
		std::cout << "max: " << *max / 1000.0 << " MHz\n";
	}

	if (const auto up = hs::sysinfo::Uptime::from_system())
	{
		std::cout << "uptime: " << up->get_days() << " d "
				<< up->get_hours() << " h "
				<< up->get_minutes() << " min\n";
	}
	else
	{
		std::cout << "nie udalo sie odczytac uptime\n";
	}

	for (const auto& gpu : hs::sysinfo::GpuInfo::from_system())
	{
		std::cout << "gpu: " << gpu.get_name() << '\n';
	}
}