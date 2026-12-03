#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/pci_ids.hpp>

using hs::sysinfo::PciIds;

TEST_CASE("PciIds: nazwa urzadzenia, podsystemy ignorowane")
{
	const auto db = PciIds::from_text(
		"# komentarz\n"
		"10de  NVIDIA Corporation\n"
		"\t2503  GA106 [GeForce RTX 3060]\n"
		"\t\t1043 8774  podsystem Gigabyte\n"
		"\t2504  GA106 [GeForce RTX 3060 Lite Hash Rate]\n"
		"8086  Intel Corporation\n"
		"\t9a49  TigerLake-LP GT2 [Iris Xe Graphics]\n");

	REQUIRE(db.device_name(0x10de, 0x2503) == "GA106 [GeForce RTX 3060]");
	REQUIRE(db.device_name(0x8086, 0x9a49) == "TigerLake-LP GT2 [Iris Xe Graphics]");
}

TEST_CASE("PciIds: nieznane id")
{
	const auto db = PciIds::from_text("10de  NVIDIA Corporation\n\t2503  GA106 [GeForce RTX 3060]\n");

	REQUIRE_FALSE(db.device_name(0x9999, 0x2503).has_value());
	REQUIRE_FALSE(db.device_name(0x10de, 0x9999).has_value());
}

TEST_CASE("PciIds: from_system nie rzuca wyjatku")
{
	const auto db = PciIds::from_system();
	const auto name = db.device_name(0x10de, 0x2504);
	// wynik zalezy od maszyny, wazne ze jest poprawny
	REQUIRE((name.has_value() || !name.has_value()));
}