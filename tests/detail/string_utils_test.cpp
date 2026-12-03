#include <catch2/catch_test_macros.hpp>
#include <hs/detail/string_utils.hpp>
#include <cstdint>

using hs::detail::trim;
using hs::detail::parse_number;
using hs::detail::parse_hex;
using hs::detail::parse_hex_id;

// ---------- trim ----------

TEST_CASE("trim: obcina z obu stron")
{
	REQUIRE(trim("  abc \t") == "abc");
}

TEST_CASE("trim: pusty string")
{
	REQUIRE(trim("").empty());
}

TEST_CASE("trim: same biale znaki")
{
	REQUIRE(trim("  \t\r\n ").empty());
}

TEST_CASE("trim: brak bialych znakow")
{
	REQUIRE(trim("abc") == "abc");
}

TEST_CASE("trim: spacje w srodku zostaja")
{
	REQUIRE(trim(" a b ") == "a b");
}

TEST_CASE("trim: CRLF na koncu")
{
	REQUIRE(trim("abc\r\n") == "abc");
}

// ---------- parse_number ----------

TEST_CASE("parse_number: zwykla liczba")
{
	REQUIRE(parse_number<std::uint32_t>("2600000") == 2600000);
}

TEST_CASE("parse_number: biale znaki wokol liczby")
{
	REQUIRE(parse_number<std::uint32_t>("2600000\n") == 2600000);
	REQUIRE(parse_number<std::uint32_t>("  42  ") == 42);
}

TEST_CASE("parse_number: smieci i puste wejscie")
{
	REQUIRE_FALSE(parse_number<std::uint32_t>("").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("   ").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("abc").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("12abc").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("-5").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("+5").has_value());
}

TEST_CASE("parse_number: przepelnienie typu")
{
	REQUIRE(parse_number<std::uint32_t>("4294967295") == 4294967295u);
	REQUIRE_FALSE(parse_number<std::uint32_t>("4294967296").has_value());
}

TEST_CASE("parse_number: liczby ujemne dla typu ze znakiem")
{
	REQUIRE(parse_number<int>("-5") == -5);
}

// ---------- parse_hex (format pci.ids: 4 cyfry, bez prefiksu) ----------

TEST_CASE("parse_hex: poprawne 4 cyfry")
{
	REQUIRE(parse_hex("10de") == 0x10de);
	REQUIRE(parse_hex("0000") == 0x0000);
	REQUIRE(parse_hex("ffff") == 0xffff);
}

TEST_CASE("parse_hex: wielkie litery")
{
	REQUIRE(parse_hex("10DE") == 0x10de);
}

TEST_CASE("parse_hex: zla dlugosc")
{
	REQUIRE_FALSE(parse_hex("").has_value());
	REQUIRE_FALSE(parse_hex("10d").has_value());
	REQUIRE_FALSE(parse_hex("10dee").has_value());
}

TEST_CASE("parse_hex: smieci")
{
	REQUIRE_FALSE(parse_hex("zzzz").has_value());
	REQUIRE_FALSE(parse_hex("C 00").has_value());   // wiersz klasy z pci.ids
	REQUIRE_FALSE(parse_hex("0x10").has_value());   // prefiks nie jest tu dozwolony
}

// ---------- parse_hex_id (format sysfs: 0x..., moze miec \n) ----------

TEST_CASE("parse_hex_id: format z sysfs")
{
	REQUIRE(parse_hex_id("0x10de\n") == 0x10de);
	REQUIRE(parse_hex_id("0x2504") == 0x2504);
	REQUIRE(parse_hex_id("0x0000") == 0x0000);
}

TEST_CASE("parse_hex_id: krotsze zapisy i wielkie litery")
{
	REQUIRE(parse_hex_id("0x1") == 0x1);
	REQUIRE(parse_hex_id("0x10DE") == 0x10de);
}

TEST_CASE("parse_hex_id: biale znaki wokol")
{
	REQUIRE(parse_hex_id("  0x10de \n") == 0x10de);
}

TEST_CASE("parse_hex_id: smieci")
{
	REQUIRE_FALSE(parse_hex_id("").has_value());
	REQUIRE_FALSE(parse_hex_id("10de").has_value());     // brak prefiksu
	REQUIRE_FALSE(parse_hex_id("0x").has_value());       // sam prefiks
	REQUIRE_FALSE(parse_hex_id("0xzzzz").has_value());
	REQUIRE_FALSE(parse_hex_id("0x10dezz").has_value()); // smieci po liczbie
}

TEST_CASE("parse_hex_id: za duza liczba na uint16")
{
	REQUIRE(parse_hex_id("0xffff") == 0xffff);
	REQUIRE_FALSE(parse_hex_id("0x12345").has_value());
	REQUIRE_FALSE(parse_hex_id("0x10000").has_value());
}