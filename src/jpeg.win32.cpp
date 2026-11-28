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

cvar_t sv_writepicture_quality = {.flags = CVAR_SAVE, .name ="sv_writepicture_quality",.string = "10",.description = "WritePicture quality offset (higher means better quality, but slower)"};
cvar_t r_texture_jpeg_fastpicmip = {CVAR_SAVE, "r_texture_jpeg_fastpicmip", "1", "perform gl_picmip during decompression for JPEG files (faster)"};

std::uint32_t WIC_OpenLibrary() noexcept;
std::uint32_t WIC_CloseLibrary() noexcept;
unsigned char* WIC_LoadImage_BGRA(GUID container_guid, const unsigned char* data, int filesize, int* miplevel) noexcept;

qboolean JPEG_OpenLibrary (void) {
    return WIC_OpenLibrary() > 0;
}
void JPEG_CloseLibrary (void) {
    WIC_CloseLibrary();
}
unsigned char* JPEG_LoadImage_BGRA (const unsigned char *data, int filesize, int *miplevel) {
    return WIC_LoadImage_BGRA(GUID_ContainerFormatJpeg, data, filesize, miplevel);
}

qboolean JPEG_SaveImage_preflipped (const char *filename, int width, int height, unsigned char *data)
{
    return false;
}

size_t JPEG_SaveImage_to_Buffer (char *jpegbuf, size_t jpegsize, int width, int height, unsigned char *data)
{
    return false;
}

qboolean Image_Compress(const char *imagename, size_t maxsize, void **buf, size_t *size)
{
    return false;
}


}
