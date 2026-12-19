/*
	Copyright (C) 2006  Serge "(515)" Ziryukin, Forest "LordHavoc" Hale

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
#include "image_png.h"
#include <png.h>
#include <stdint.h>

static qboolean is_init = false;

qboolean PNG_OpenLibrary (void)
{
	is_init = true;
	return is_init;
}

void PNG_CloseLibrary (void)
{
	is_init = false;
}
// TODO put this in a struct instead
extern int image_width;
extern int image_height;
unsigned char* PNG_LoadImage_BGRA (const unsigned char *raw, int filesize, int *miplevel)
{
	if (!is_init)
	{
		return NULL;
	}
	png_image image = { .version = PNG_IMAGE_VERSION };

	if (!png_image_begin_read_from_memory(&image, raw, filesize)) {
		return NULL;
	}

	image.format = PNG_FORMAT_BGRA;
	image_width = image.width;
	image_height = image.height;

	uint8_t* pixels = Mem_Alloc(tempmempool, PNG_IMAGE_SIZE(image));
	if (!pixels) 
	{
		png_image_free(&image);
		return NULL;
	}

	if (!png_image_finish_read(&image, NULL, pixels, 0, NULL)) 
	{
		Mem_Free(pixels);
		return NULL;
	}

	return pixels;
}

qboolean PNG_SaveImage_preflipped (const char *filename, int width, int height, qboolean has_alpha, unsigned char *data)
{
	return false;
}
