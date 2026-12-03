#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/drm_device.hpp>

#include <filesystem>
#include <fstream>

using hs::sysinfo::DrmDevice;

namespace fs = std::filesystem;

static void write_file(const fs::path& path, const char* content)
{
	std::ofstream out(path);
	out << content;
}

TEST_CASE("DrmDevice: pelne dane")
{
	const fs::path dir = fs::temp_directory_path() / "hs_drm_dev_test";
	fs::remove_all(dir);
	fs::create_directories(dir);

	write_file(dir / "vendor", "0x10de\n");
	write_file(dir / "device", "0x2504\n");
	write_file(dir / "uevent", "DRIVER=nvidia\nPCI_CLASS=30000\n");

	const auto dev = DrmDevice::read_drm_device(dir);
	REQUIRE(dev.vendor_id == 0x10de);
	REQUIRE(dev.device_id == 0x2504);
	REQUIRE(dev.driver == "nvidia");

	fs::remove_all(dir);
}

TEST_CASE("DrmDevice: brak plikow")
{
	const auto dev = DrmDevice::read_drm_device("/tmp/hs_no_such_dir_12345");
	REQUIRE_FALSE(dev.vendor_id.has_value());
	REQUIRE_FALSE(dev.device_id.has_value());
	REQUIRE_FALSE(dev.driver.has_value());
}

TEST_CASE("DrmDevice: czesciowe dane (styl ARM)")
{
	const fs::path dir = fs::temp_directory_path() / "hs_drm_dev_test2";
	fs::remove_all(dir);
	fs::create_directories(dir);

	write_file(dir / "uevent", "DRIVER=v3d\n");

	const auto dev = DrmDevice::read_drm_device(dir);
	REQUIRE_FALSE(dev.vendor_id.has_value());
	REQUIRE(dev.driver == "v3d");

	fs::remove_all(dir);
}