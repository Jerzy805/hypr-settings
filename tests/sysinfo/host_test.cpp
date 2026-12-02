#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/host.hpp>

using hs::sysinfo::HostInfo;

TEST_CASE("HostInfo: poprawne parsowanie")
{
	const auto host = HostInfo::from_text("my-computer\n", "6.12.1-arch1-1\n");

	REQUIRE(host.has_value());
	REQUIRE(host->get_hostname() == "my-computer");
	REQUIRE(host->get_kernel() == "6.12.1-arch1-1");
}

TEST_CASE("HostInfo: usuwanie bialych znakow")
{
	const auto host = HostInfo::from_text(" \tmy-computer \n", "\n 6.12.1-arch1-1\t ");

	REQUIRE(host.has_value());
	REQUIRE(host->get_hostname() == "my-computer");
	REQUIRE(host->get_kernel() == "6.12.1-arch1-1");
}

TEST_CASE("HostInfo: puste dane")
{
	REQUIRE_FALSE(HostInfo::from_text("", "6.12.1").has_value());
	REQUIRE_FALSE(HostInfo::from_text("my-computer", "").has_value());
	REQUIRE_FALSE(HostInfo::from_text("", "").has_value());
}

TEST_CASE("HostInfo: dane skladajace sie tylko z bialych znakow")
{
	REQUIRE_FALSE(HostInfo::from_text(" \t\n", "6.12.1").has_value());
	REQUIRE_FALSE(HostInfo::from_text("my-computer", " \t\n").has_value());
}