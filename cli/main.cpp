#include <hs/sysinfo/os_release.hpp>
#include <iostream>

int main()
{
	using hs::sysinfo::OsRelease;

	const auto fake = OsRelease::fromText(
		"# komentarz\n"
		"NAME=\"Arch Linux\"\n"
		"ID=arch\n"
		"\n"
		"BUILD_ID=rolling\n");

	std::cout << fake.get_name() << " / " << fake.get_id() << " / "
	          << fake.get_build_id().value_or("(brak)") << '\n';

	if (const auto real = OsRelease::fromSystem())
	{
		std::cout << real->get_pretty_name() << '\n';
	}
	else
	{
		std::cout << "nie znaleziono os-release\n";
	}
}