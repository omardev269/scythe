// BismIllahIRRahmaanIRRaheem
#include <core/memory.h>
#include <core/Windows.h>
#include <core/stdlib.h>

/*
* the reason HeapAlloc is preferred is because HeapAlloc doesn't play funny with the memory
* and fill it with special characters which ultimately destroys performance in most scenarios
*/

#ifdef SC_WIN32
HANDLE g_hHeap;
#endif // SC_WIN32

void sc_alloc_c_start() {
#ifdef SC_WIN32
	g_hHeap = HeapCreate(HEAP_GENERATE_EXCEPTIONS, 0, 0);
#endif // SC_WIN32
}

void sc_alloc_c_end() {
#ifdef SC_WIN32
	HeapDestroy(g_hHeap);
#endif // SC_WIN32
}

void sc_zero_memory(void* apMemory, size_t aByteSize)
{
	memset(apMemory, 0, aByteSize);
}

void* sc_alloc(size_t aByteSize) {
#ifdef SC_WIN32
	return HeapAlloc(g_hHeap, 0, aByteSize);
#else
	return malloc(aByteSize);
#endif // SC_WIN32
}

void sc_free(void* apMemory)
{
#ifdef SC_WIN32
	HeapFree(g_hHeap, 0, apMemory);
#else
	free(apMemory);
#endif // SC_WIN32
}