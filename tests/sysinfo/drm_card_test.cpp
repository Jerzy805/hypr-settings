#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/drm_card.hpp>

using hs::sysinfo::is_drm_card_name;

TEST_CASE("is_drm_card_name: prawdziwe karty")
{
	REQUIRE(is_drm_card_name("card0"));
	REQUIRE(is_drm_card_name("card1"));
	REQUIRE(is_drm_card_name("card12"));
}

TEST_CASE("is_drm_card_name: zlacza i inne wpisy")
{
	REQUIRE_FALSE(is_drm_card_name("card1-DP-1"));
	REQUIRE_FALSE(is_drm_card_name("card1-HDMI-A-1"));
	REQUIRE_FALSE(is_drm_card_name("renderD128"));
	REQUIRE_FALSE(is_drm_card_name("version"));
}

TEST_CASE("is_drm_card_name: brzegowe")
{
	REQUIRE_FALSE(is_drm_card_name(""));
	REQUIRE_FALSE(is_drm_card_name("card"));
	REQUIRE_FALSE(is_drm_card_name("card1a"));
	REQUIRE_FALSE(is_drm_card_name("xcard1"));
}