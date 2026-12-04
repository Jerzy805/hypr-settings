#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/gpu.hpp>

#include <filesystem>
#include <fstream>

using hs::sysinfo::GpuInfo;
using hs::sysinfo::PciIds;
namespace fs = std::filesystem;

static void write_file(const fs::path& path, const char* content)
{
	std::ofstream out(path);
	out << content;
}

TEST_CASE("GpuInfo: karta NVIDIA z bazy")
{
	const fs::path dir = fs::temp_directory_path() / "hs_gpu_test";
	fs::remove_all(dir);
	fs::create_directories(dir / "card0" / "device");
	fs::create_directories(dir / "card0-DP-1");   // zlacze, ma byc pominiete

	write_file(dir / "card0" / "device" / "vendor", "0x10de\n");
	write_file(dir / "card0" / "device" / "device", "0x2503\n");
	write_file(dir / "card0" / "device" / "uevent", "DRIVER=nvidia\n");

	const auto db = PciIds::from_text("10de  NVIDIA Corporation\n\t2503  GA106 [GeForce RTX 3060]\n");
	const auto gpus = GpuInfo::from_directory(dir, db);

	REQUIRE(gpus.size() == 1);
	REQUIRE(gpus[0].get_name() == "NVIDIA GeForce RTX 3060");
	REQUIRE(gpus[0].get_vendor() == "NVIDIA");
	REQUIRE_FALSE(gpus[0].get_vram_bytes().has_value());

	fs::remove_all(dir);
}

TEST_CASE("GpuInfo: brak katalogu daje pusta liste")
{
	REQUIRE(GpuInfo::from_directory("/tmp/hs_no_such_dir_12345", PciIds{}).empty());
}

TEST_CASE("GpuInfo: karta bez pci id, tylko sterownik (styl ARM)")
{
	const fs::path dir = fs::temp_directory_path() / "hs_gpu_test2";
	fs::remove_all(dir);
	fs::create_directories(dir / "card0" / "device");
	write_file(dir / "card0" / "device" / "uevent", "DRIVER=v3d\n");

	const auto gpus = GpuInfo::from_directory(dir, PciIds{});

	REQUIRE(gpus.size() == 1);
	REQUIRE(gpus[0].get_name() == "v3d");

	fs::remove_all(dir);
}

TEST_CASE("GpuInfo: karta AMD z VRAM")
{
	const fs::path dir = fs::temp_directory_path() / "hs_gpu_test3";
	fs::remove_all(dir);
	fs::create_directories(dir / "card0" / "device");

	write_file(dir / "card0" / "device" / "vendor", "0x1002\n");
	write_file(dir / "card0" / "device" / "device", "0x73ff\n");
	write_file(dir / "card0" / "device" / "uevent", "DRIVER=amdgpu\n");
	write_file(dir / "card0" / "device" / "mem_info_vram_total", "8573157376\n");

	const auto db = PciIds::from_text("1002  AMD\n\t73ff  Navi 23 [Radeon RX 6600 XT]\n");
	const auto gpus = GpuInfo::from_directory(dir, db);

	REQUIRE(gpus.size() == 1);
	REQUIRE(gpus[0].get_name() == "AMD Radeon RX 6600 XT");
	REQUIRE(gpus[0].get_vram_bytes() == 8573157376ULL);

	fs::remove_all(dir);
}