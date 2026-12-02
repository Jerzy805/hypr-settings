#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/uptime.hpp>

using hs::sysinfo::Uptime;

TEST_CASE("Uptime: skladowe czasu")
{
	const auto up = Uptime::from_text("90061.50 1.0\n");
	REQUIRE(up.has_value());
	REQUIRE(up->get_total_seconds() == 90061);
	REQUIRE(up->get_days() == 1);
	REQUIRE(up->get_hours() == 1);
	REQUIRE(up->get_minutes() == 1);
}

TEST_CASE("Uptime: smieci")
{
	REQUIRE_FALSE(Uptime::from_text("").has_value());
	REQUIRE_FALSE(Uptime::from_text("abc 1.0").has_value());
}

TEST_CASE("Uptime: from_system zwraca sensowna wartosc")
{
	const auto up = Uptime::from_system();
	REQUIRE(up.has_value());
	REQUIRE(up->get_total_seconds() > 0);
}