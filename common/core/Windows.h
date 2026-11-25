// BismIllahIRRahmaanIRRaheem
/* wrapper over including Windows.h */

#ifndef SC_WINDOWS_H
#define SC_WINDOWS_H
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif // !WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif // !NOMINMAX
#include <Windows.h>
#endif // _WIN32
#endif // !SC_WINDOWS_H