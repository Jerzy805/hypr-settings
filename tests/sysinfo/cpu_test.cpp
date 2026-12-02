#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/cpu.hpp>

using hs::sysinfo::CpuInfo;

TEST_CASE("CpuInfo: 2 rdzenie, 4 watki")
{
	const auto cpu = CpuInfo::from_text(
		"processor\t: 0\nmodel name\t: Test CPU\nphysical id\t: 0\ncore id\t\t: 0\n\n"
		"processor\t: 1\nmodel name\t: Test CPU\nphysical id\t: 0\ncore id\t\t: 1\n\n"
		"processor\t: 2\nmodel name\t: Test CPU\nphysical id\t: 0\ncore id\t\t: 0\n\n"
		"processor\t: 3\nmodel name\t: Test CPU\nphysical id\t: 0\ncore id\t\t: 1\n");
	REQUIRE(cpu.has_value());
	REQUIRE(cpu->get_threads() == 4);
	REQUIRE(cpu->get_cores() == 2);
	REQUIRE(cpu->get_model() == "Test CPU");
}

TEST_CASE("CpuInfo: pusty tekst")
{
	REQUIRE_FALSE(CpuInfo::from_text("").has_value());
}