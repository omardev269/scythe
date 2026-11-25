// BismIllahIRRahmaanIRRaheem
/* allocation system */

#include <core/core.h>
#include <core/stdlib.h>
#include <core/Windows.h>

#ifdef SC_WINDOWS
HANDLE g_hHeap = NULL;
#endif // SC_WINDOWS

SC_SPECIAL_STATIC void sc_heap_error()
{
#ifdef SC_WINDOWS
	MessageBoxA(NULL, "Core Error!", "Fatal", MB_ICONERROR | MB_OK);
#else
	puts("Fatal\nCore Error!");
#endif // SC_WINDOWS
	exit(0xACAE);
}

void sc_allocator_start()
{
#ifdef SC_WINDOWS
	g_hHeap = HeapCreate(HEAP_GENERATE_EXCEPTIONS, 0, 0);
	if (!g_hHeap) {
		sc_heap_error();
	}
#endif // SC_WINDOWS
}

void sc_allocator_end()
{
#ifdef SC_WINDOWS
	HeapDestroy(g_hHeap);
#endif // SC_WINDOWS
}

void* sc_alloc(size_t aSize)
{
#ifdef SC_WINDOWS
	return HeapAlloc(g_hHeap, 0, aSize);
#else
	return malloc(aSize);
#endif // SC_WINDOWS
}

void sc_free(void* aPtr)
{
#ifdef SC_WINDOWS
	HeapFree(g_hHeap, 0, aPtr);
#else
	free(aPtr);
#endif // SC_WINDOWS
}