#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/vram.hpp>

#include <filesystem>
#include <fstream>

using hs::sysinfo::read_vram_bytes;
namespace fs = std::filesystem;

static void write_file(const fs::path& path, const char* content)
{
	std::ofstream out(path);
	out << content;
}

TEST_CASE("read_vram_bytes: poprawna wartosc")
{
	const fs::path dir = fs::temp_directory_path() / "hs_vram_test";
	fs::remove_all(dir);
	fs::create_directories(dir);
	write_file(dir / "mem_info_vram_total", "8589934592\n");

	REQUIRE(read_vram_bytes(dir) == 8589934592ULL);

	fs::remove_all(dir);
}

TEST_CASE("read_vram_bytes: brak pliku")
{
	REQUIRE_FALSE(read_vram_bytes("/tmp/hs_no_such_dir_12345").has_value());
}

TEST_CASE("read_vram_bytes: smieci i zero")
{
	const fs::path dir = fs::temp_directory_path() / "hs_vram_test2";
	fs::remove_all(dir);
	fs::create_directories(dir);

	write_file(dir / "mem_info_vram_total", "abc\n");
	REQUIRE_FALSE(read_vram_bytes(dir).has_value());

	write_file(dir / "mem_info_vram_total", "0\n");
	REQUIRE_FALSE(read_vram_bytes(dir).has_value());

	fs::remove_all(dir);
}