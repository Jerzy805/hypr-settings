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

using hs::sysinfo::list_drm_cards;

TEST_CASE("list_drm_cards: filtruje i sortuje")
{
	namespace fs = std::filesystem;
	const fs::path dir = fs::temp_directory_path() / "hs_drm_test";
	fs::remove_all(dir);
	fs::create_directories(dir);

	for (const char* name : {"card1", "card0", "card1-DP-1", "renderD128", "version"})
	{
		fs::create_directory(dir / name);
	}

	const auto cards = list_drm_cards(dir);
	REQUIRE(cards.size() == 2);
	REQUIRE(cards[0] == "card0");
	REQUIRE(cards[1] == "card1");

	fs::remove_all(dir);
}

TEST_CASE("list_drm_cards: brak katalogu")
{
	REQUIRE(list_drm_cards("/tmp/hs_no_such_dir_12345").empty());
}