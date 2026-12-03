#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/uevent.hpp>

using hs::sysinfo::parse_uevent_driver;

TEST_CASE("uevent: sterownik")
{
	REQUIRE(parse_uevent_driver("DRIVER=nvidia\nPCI_CLASS=30000\n") == "nvidia");
	REQUIRE(parse_uevent_driver("PCI_ID=10DE:2504\nDRIVER=amdgpu\n") == "amdgpu");
}

TEST_CASE("uevent: brak sterownika")
{
	REQUIRE_FALSE(parse_uevent_driver("").has_value());
	REQUIRE_FALSE(parse_uevent_driver("PCI_CLASS=30000\n").has_value());
	REQUIRE_FALSE(parse_uevent_driver("DRIVER=\n").has_value());
}

TEST_CASE("uevent: podobny klucz nie pasuje")
{
	REQUIRE_FALSE(parse_uevent_driver("DRIVER_X=foo\n").has_value());
}

TEST_CASE("uevent: CRLF")
{
	REQUIRE(parse_uevent_driver("DRIVER=nvidia\r\n") == "nvidia");
}