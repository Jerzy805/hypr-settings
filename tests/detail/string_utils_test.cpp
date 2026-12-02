#include <catch2/catch_test_macros.hpp>
#include <hs/detail/string_utils.hpp>

using hs::detail::trim;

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