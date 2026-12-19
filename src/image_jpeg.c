/*
	Copyright (C) 2002  Mathieu Olivier

	This program is free software; you can redistribute it and/or
	modify it under the terms of the GNU General Public License
	as published by the Free Software Foundation; either version 2
	of the License, or (at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

	See the GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program; if not, write to:

		Free Software Foundation, Inc.
		59 Temple Place - Suite 330
		Boston, MA  02111-1307, USA

*/


#include "quakedef.h"
#include "image.h"
#include "image_jpeg.h"
#include <stdint.h>
#include <turbojpeg.h>

cvar_t sv_writepicture_quality = {CVAR_SAVE, "sv_writepicture_quality", "10", "WritePicture quality offset (higher means better quality, but slower)"};
cvar_t r_texture_jpeg_fastpicmip = {CVAR_SAVE, "r_texture_jpeg_fastpicmip", "1", "perform gl_picmip during decompression for JPEG files (faster)"};

static qboolean is_init = false;

qboolean JPEG_OpenLibrary (void)
{
	is_init = true;
	return is_init;
}


void JPEG_CloseLibrary (void)
{
	is_init = false;
}

extern int image_width;
extern int image_height;
unsigned char* JPEG_LoadImage_BGRA (const unsigned char *data, int filesize, int *miplevel)
{
	if (!is_init)
	{
		return NULL;
	}

	tjhandle handle = tj3Init(TJINIT_DECOMPRESS);

	if (tj3DecompressHeader(handle, data, filesize) < 0) {
		tj3Destroy(handle);
		return NULL;
	}

	image_width = tj3Get(handle, TJPARAM_JPEGWIDTH);
	image_height = tj3Get(handle, TJPARAM_JPEGHEIGHT);
	size_t out_size = image_width * image_height * tjPixelSize[TJPF_BGRA];

	uint8_t* pixels = Mem_Alloc(tempmempool, out_size);
	if (!pixels)
	{
		tj3Destroy(handle);
		return NULL;
	}

	if (tj3Decompress8(handle, data, filesize, pixels, 0, TJPF_BGRA) < 0) {
		Mem_Free(pixels);
		tj3Destroy(handle);
		return NULL;
	}

	tj3Destroy(handle);
	return pixels;
}


qboolean JPEG_SaveImage_preflipped (const char *filename, int width, int height, unsigned char *data)
{
	return false;
}

qboolean Image_Compress(const char *imagename, size_t maxsize, void **buf, size_t *size)
{
	return false;
}
