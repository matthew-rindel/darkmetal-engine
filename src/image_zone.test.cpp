#define DP_FUNC_PURE
extern "C"
{
#include "qtypes.h"
#include "quakedef.h"
#include "zone.h"
}

#ifdef _MSC_VER
import std;
#else // gcc can't mix import std and includes yet
#include <cstdlib>
#endif

extern "C"
{
	mempool_t* tempmempool = reinterpret_cast<mempool_t*>(1);
	void* _Mem_Alloc(mempool_t*, void* data, size_t size, size_t, const char*, int) {
		return data ? std::realloc(data, size) : std::malloc(size);
	}
	void _Mem_Free(void* data, const char*, int) 
	{ 
		std::free(data); 
	}
}