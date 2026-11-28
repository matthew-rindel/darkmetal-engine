extern "C"
{
#include "qtypes.h"
#include "quakedef.h"
#include "zone.h"
}

#include <cassert>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincodec.h>
import std;

extern "C" {
	std::uint32_t WIC_OpenLibrary() noexcept;
	std::uint32_t WIC_CloseLibrary() noexcept;
	unsigned char* WIC_LoadImage_BGRA(GUID container_guid, const unsigned char* data, int filesize, int* miplevel) noexcept;
	
	qboolean PNG_OpenLibrary() noexcept
	{
		return WIC_OpenLibrary() > 0;
	}

	void PNG_CloseLibrary(void) noexcept {
		WIC_CloseLibrary();
	}

	unsigned char* PNG_LoadImage_BGRA(const unsigned char* data, int filesize, int* miplevel)  noexcept {
		return WIC_LoadImage_BGRA(GUID_ContainerFormatPng, data, filesize, miplevel);
	}

	qboolean PNG_SaveImage_preflipped(const char* filename, int width, int height, qboolean has_alpha, unsigned char* data)  noexcept {
		return false;
	}
}

