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

static std::shared_ptr<IWICImagingFactory> wic_factory;
static std::atomic<std::int32_t> usage_count;

extern "C" {
	std::uint32_t WIC_OpenLibrary() noexcept
	{
		if (wic_factory) {
			return ++usage_count;
		}

		auto result = ::CoInitializeEx(nullptr, COINIT_MULTITHREADED);

		if (!(result == S_OK || result == S_FALSE || result == RPC_E_CHANGED_MODE)) {
			return 0;
		}

		IWICImagingFactory* factory = nullptr;
		result = ::CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));

		if (!(result == S_OK || result == S_FALSE)) {
			::CoUninitialize();
			return 0;
		}

		wic_factory = std::shared_ptr<IWICImagingFactory>(factory, [](auto* factory) {
			factory->Release();
			::CoUninitialize();
			});

		return ++usage_count;
	}

	std::uint32_t WIC_CloseLibrary(void) noexcept {
		if (!wic_factory)
		{
			return 0;
		}
		
		if (usage_count == 0)
		{
			wic_factory = nullptr;
			return 0;
		}

		if (--usage_count == 0)
		{
			wic_factory = nullptr;
		}
		return usage_count;
	}

	// TODO put this in a struct instead
	extern int image_width;
	extern int image_height;
	unsigned char* WIC_LoadImage_BGRA(GUID container_guid, const unsigned char* data, int filesize, int* miplevel) noexcept 
	{
		if (!wic_factory) {
			return nullptr;
		}

		if (!data) {
			return nullptr;
		}

		if (filesize <= 0)
		{
			return nullptr;
		}

		IWICStream* stream = nullptr;
		IWICBitmapDecoder* decoder = nullptr;
		IWICBitmapFrameDecode* decoded_frame = nullptr;
		IWICFormatConverter* converter = nullptr;

		std::shared_ptr<void> _ = {
			nullptr,[&](...) {
				if (stream)
				{
					stream->Release();
				}

				if (decoder)
				{
					decoder->Release();
				}

				if (decoded_frame)
				{
					decoded_frame->Release();
				}

				if (converter)
				{
					converter->Release();
				}
			}
		};

		if (wic_factory->CreateStream(&stream) != S_OK)
		{
			return nullptr;
		}

		if (wic_factory->CreateDecoder(container_guid, &GUID_VendorMicrosoftBuiltIn, &decoder) != S_OK)
		{
			return nullptr;
		}

		if (wic_factory->CreateFormatConverter(&converter) != S_OK)
		{
			return nullptr;
		}

		if (stream->InitializeFromMemory(const_cast<BYTE*>(data), static_cast<UINT>(filesize)) != S_OK)
		{
			return nullptr;
		}

		if (decoder->Initialize(stream, WICDecodeMetadataCacheOnLoad) != S_OK)
		{
			return nullptr;
		}

		UINT frame_count = 0;
		decoder->GetFrameCount(&frame_count);

		if (frame_count == 0)
		{
			return nullptr;
		}

		UINT width = 0;
		UINT height = 0;

		decoder->GetFrame(0, &decoded_frame);

		if (decoded_frame)
		{
			decoded_frame->GetSize(&width, &height);
		}

		if (width == 0 || height == 0)
		{
			return nullptr;
		}

		if (converter->Initialize(decoded_frame, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom) != S_OK)
		{
			return nullptr;
		}

		std::uint8_t* result = reinterpret_cast<std::uint8_t*>(Mem_Alloc(tempmempool, width * height * 4));

		if (!result)
		{
			return nullptr;
		}

		if (converter->CopyPixels(nullptr, width * 4, width * height * 4, result) != S_OK)
		{
			Mem_Free(result);
			return nullptr;
		}

		image_width = static_cast<int>(width);
		image_height = static_cast<int>(height);

		return result;
	}
}

