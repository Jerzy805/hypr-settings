#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/dmi.hpp>

using hs::sysinfo::clean_dmi_value;

TEST_CASE("clean_dmi_value: poprawna wartosc")
{
	REQUIRE(clean_dmi_value("B560M DS3H V2\n") == "B560M DS3H V2");
	REQUIRE(clean_dmi_value("  ThinkPad X1 Carbon  ") == "ThinkPad X1 Carbon");
}

TEST_CASE("clean_dmi_value: smieci")
{
	REQUIRE_FALSE(clean_dmi_value("").has_value());
	REQUIRE_FALSE(clean_dmi_value("  \n").has_value());
	REQUIRE_FALSE(clean_dmi_value("Default string\n").has_value());
	REQUIRE_FALSE(clean_dmi_value("To Be Filled By O.E.M.").has_value());
	REQUIRE_FALSE(clean_dmi_value("System Product Name").has_value());
	REQUIRE_FALSE(clean_dmi_value("Not Specified").has_value());
	REQUIRE_FALSE(clean_dmi_value("None").has_value());
	REQUIRE_FALSE(clean_dmi_value("N/A").has_value());
}

TEST_CASE("clean_dmi_value: wielkosc liter nie ma znaczenia")
{
	REQUIRE_FALSE(clean_dmi_value("DEFAULT STRING").has_value());
	REQUIRE_FALSE(clean_dmi_value("to be filled by o.e.m.").has_value());
}

using hs::sysinfo::has_device_model_chassis;

TEST_CASE("has_device_model_chassis: laptopy i all-in-one")
{
	for (const int type : {8, 9, 10, 13, 14, 31, 32})
	{
		REQUIRE(has_device_model_chassis(type));
	}
}

TEST_CASE("has_device_model_chassis: reszta")
{
	for (const int type : {0, 1, 2, 3, 4, 6, 7, 11, 12, 15, 30, 33, 255, -1})
	{
		REQUIRE_FALSE(has_device_model_chassis(type));
	}
}