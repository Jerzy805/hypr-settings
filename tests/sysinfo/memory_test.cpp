#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/memory.hpp>

using hs::sysinfo::MemoryInfo;

TEST_CASE("MemoryInfo: from_system zwraca sensowna wartosc")
{
	const auto mem = MemoryInfo::from_system();
	REQUIRE(mem.has_value());
	REQUIRE(mem->get_total_kib() > 0);
}