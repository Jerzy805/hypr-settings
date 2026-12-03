#include <catch2/catch_test_macros.hpp>
#include <hs/sysinfo/gpu_name.hpp>

using hs::sysinfo::compose_gpu_name;

TEST_CASE("compose_gpu_name: nazwa z nawiasow kwadratowych")
{
	REQUIRE(compose_gpu_name(0x10de, 0x2503, "GA106 [GeForce RTX 3060]") == "NVIDIA GeForce RTX 3060");
	REQUIRE(compose_gpu_name(0x8086, 0x9a49, "TigerLake-LP GT2 [Iris Xe Graphics]") == "Intel Iris Xe Graphics");
}

TEST_CASE("compose_gpu_name: wpis bez nawiasow")
{
	REQUIRE(compose_gpu_name(0x10de, 0x1234, "GK107") == "NVIDIA GK107");
}

TEST_CASE("compose_gpu_name: znany producent, nieznane urzadzenie")
{
	REQUIRE(compose_gpu_name(0x10de, 0x9999, std::nullopt) == "NVIDIA (0x9999)");
}

TEST_CASE("compose_gpu_name: nieznany producent")
{
	REQUIRE(compose_gpu_name(0x1234, 0x5678, std::nullopt) == "GPU 0x1234:0x5678");
}