#include <catch2/catch_test_macros.hpp>
#include <hs/detail/string_utils.hpp>
#include <cstdint>

using hs::detail::trim;
using hs::detail::parse_number;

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

TEST_CASE("parse_number: zwykla liczba")
{
	REQUIRE(parse_number<std::uint32_t>("2600000") == 2600000);
}

TEST_CASE("parse_number: biale znaki wokol liczby")
{
	REQUIRE(parse_number<std::uint32_t>("2600000\n") == 2600000);
}

TEST_CASE("parse_number: smieci i puste wejscie")
{
	REQUIRE_FALSE(parse_number<std::uint32_t>("").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("abc").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("12abc").has_value());
	REQUIRE_FALSE(parse_number<std::uint32_t>("-5").has_value());
}