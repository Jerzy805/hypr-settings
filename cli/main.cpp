#include <hs/sysinfo/os_release.hpp>
#include <hs/sysinfo/memory.hpp>
#include <hs/sysinfo/cpu.hpp>
#include <iostream>

int main()
{
	using hs::sysinfo::OsRelease;

	// const auto fake = OsRelease::from_text(
	// 	"# komentarz\n"
	// 	"NAME=\"Arch Linux\"\n"
	// 	"ID=arch\n"
	// 	"\n"
	// 	"BUILD_ID=rolling\n");

	// std::cout << fake.get_name() << " / " << fake.get_id() << " / "
	//           << fake.get_build_id().value_or("(brak)") << '\n';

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
}