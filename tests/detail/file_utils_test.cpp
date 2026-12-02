#include <catch2/catch_test_macros.hpp>
#include <hs/detail/file_utils.hpp>

#include <cstdio>
#include <fstream>

using hs::detail::read_file;

TEST_CASE("read_file: istniejacy plik")
{
	const char* path = "/tmp/hs_read_file_test.txt";

	{
		std::ofstream out(path);
		out << "abc\n123";
	}

	const auto text = read_file(path);
	REQUIRE(text.has_value());
	REQUIRE(*text == "abc\n123");

	std::remove(path);
}

TEST_CASE("read_file: brak pliku")
{
	REQUIRE_FALSE(read_file("/tmp/hs_no_such_file_12345").has_value());
}