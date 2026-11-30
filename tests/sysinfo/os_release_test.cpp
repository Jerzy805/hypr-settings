#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/os_release.hpp>

using hs::sysinfo::OsRelease;

TEST_CASE("OsRelease: pelny plik w stylu Archa")
{
	const auto os = OsRelease::from_text(
		"# komentarz\n"
		"NAME=\"Arch Linux\"\n"
		"PRETTY_NAME=\"Arch Linux\"\n"
		"ID=arch\n"
		"\n"
		"BUILD_ID=rolling\n");

	REQUIRE(os.get_name() == "Arch Linux");
	REQUIRE(os.get_id() == "arch");
	REQUIRE(os.get_build_id().has_value());
	REQUIRE(*os.get_build_id() == "rolling");
}

TEST_CASE("OsRelease: pusty tekst daje wartosci domyslne")
{
	const auto os = OsRelease::from_text("");

	REQUIRE(os.get_name() == "Linux");
	REQUIRE(os.get_id() == "linux");
	REQUIRE_FALSE(os.get_build_id().has_value());
}

TEST_CASE("OsRelease: apostrofy")
{
	const auto os = OsRelease::from_text("ID='x'\n");
	REQUIRE(os.get_id() == "x");
}

TEST_CASE("OsRelease: CRLF")
{
	const auto os = OsRelease::from_text("ID=arch\r\nNAME=\"Arch\"\r\n");
	REQUIRE(os.get_id() == "arch");
	REQUIRE(os.get_name() == "Arch");
}

TEST_CASE("OsRelease: podobny klucz nie nadpisuje wlasciwego")
{
	const auto os = OsRelease::from_text(
		"PRETTY_NAME=\"Dobre\"\n"
		"PRETTY_NAME_X=\"Zle\"\n");
	REQUIRE(os.get_pretty_name() == "Dobre");
}

TEST_CASE("OsRelease: pusta wartosc to nie brak")
{
	const auto os = OsRelease::from_text("BUILD_ID=\n");
	REQUIRE(os.get_build_id().has_value());
	REQUIRE(os.get_build_id()->empty());
}

TEST_CASE("OsRelease: linia bez '=' jest ignorowana")
{
	const auto os = OsRelease::from_text("smieci\nID=arch\n");
	REQUIRE(os.get_id() == "arch");
}