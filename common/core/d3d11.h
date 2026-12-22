// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/coredef.h>
#ifdef SC_WIN32
// D3D11 auto-includes Windows.h
#ifdef WINVER
#undef WINVER
#endif // WINVER
#ifdef _WIN32_WINNT
#undef _WIN32_WINNT
#endif // _WIN32_WINNT
#define WINVER 0x0501
#define _WIN32_WINNT 0x0501
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif // WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif // NOMINMAX
#include <d3d11.h>
#endif // SC_WIN32