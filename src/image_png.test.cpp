#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
extern "C"
{
#define DP_FUNC_PURE
#include "qtypes.h"
#include "zone.h"
#include "image_png.h"
}

#ifdef _MSC_VER
import std;
#else // gcc can't mix import std and includes yet
#include <cstdint>
#include <string_view>
#include <vector>
#include <fstream>
#include <spanstream>
#include <filesystem>
#endif

struct bgra
{
	std::uint8_t b;
	std::uint8_t g;
	std::uint8_t r;
	std::uint8_t a;
	auto operator<=>(const bgra&) const = default;
};

namespace
{
	std::vector<std::uint8_t> load_image(std::string_view);
}

extern "C"
{
	int image_width = 0;
	int image_height = 0;
}

TEST_CASE("png loading")
{
	SECTION("nothing returned if not init")
	{
		int mip_level = 8;
		auto data = load_image("blue_32x32_rgb.png");
		auto result = PNG_LoadImage_BGRA(data.data(), static_cast<int>(data.size()), &mip_level);

		REQUIRE_FALSE(result);
	}

	SECTION("nothing returned with null data if library loaded")
	{
		qboolean opened = PNG_OpenLibrary();
		REQUIRE(opened);

		int mip_level = 8;
		auto result = PNG_LoadImage_BGRA(nullptr, 0, &mip_level);

		REQUIRE_FALSE(result);
		PNG_CloseLibrary();
	}

	SECTION("nothing returned with empty data if library loaded")
	{
		qboolean opened = PNG_OpenLibrary();
		REQUIRE(opened);

		std::array<std::uint8_t, 0> data{};
		int mip_level = 8;
		auto result = PNG_LoadImage_BGRA(data.data(), static_cast<int>(data.size()), &mip_level);

		REQUIRE_FALSE(result);
		PNG_CloseLibrary();
	}

	SECTION("each png image and channel loads correctly")
	{
		const auto [file, expected_colour] = GENERATE(table<const char*, bgra>({
		  { "blue_32x32_rgb.png",  bgra{ .b = 255, .a = 255 } },
		  { "green_32x32_rgb.png", bgra{ .g = 255, .a = 255 } },
		  { "red_32x32_rgb.png",   bgra{ .r = 255, .a = 255 } },
		}));

		REQUIRE(PNG_OpenLibrary());

		auto data = load_image(file);
		int mip_level = 8;
		auto result = PNG_LoadImage_BGRA(data.data(), static_cast<int>(data.size()), &mip_level);

		REQUIRE(result);
		std::ispanstream reader{ std::span{ reinterpret_cast<char*>(result), 32 * 32 * 4 } };

		bgra temp{};

		REQUIRE(reader.good());
		for (auto w = 0; w < 32; ++w)
		{
			for (auto h = 0; h < 32; ++h)
			{
				reader.read(reinterpret_cast<char*>(&temp), sizeof(temp));
				REQUIRE(reader.good());
				REQUIRE(temp == expected_colour);
			}
		}

		Mem_Free(result);
		PNG_CloseLibrary();
	}
}


namespace
{
	std::vector<std::uint8_t> load_image(std::string_view filename)
	{
		namespace fs = std::filesystem;
		std::vector<std::uint8_t> data;

		auto path = fs::path{ "images" } / filename;
		std::ifstream image(path, std::ios::binary);
		data.resize(fs::file_size(path));
		image.read(reinterpret_cast<char*>(data.data()), data.size());
		REQUIRE(image.good());
		return data;
	}
}