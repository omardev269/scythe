// BismIllahIRRahmaanIRRaheem
#pragma once
#include <stdint.h>
#include <stdbool.h>
#ifdef _MSC_VER
#pragma region Compiler Platform Declarations
#endif // _MSC_VER
#if defined(_DEBUG) || defined (DEBUG)
#define SC_DEBUG 1
#else
#define SC_RELEASE 1
#endif // defined(_DEBUG) || defined (DEBUG)
#if defined(_WIN32) && !defined(_WIN32_WCE)
#define SC_WIN32 1
#endif // defined(_WIN32) && !defined(_WIN32_WCE)
#if defined(__MSDOS__) || defined(_MSDOS) || defined(MSDOS) || defined(__DOS__)
#define SC_DOS 1
#endif // defined(__MSDOS__) || defined(_MSDOS) || defined(MSDOS) || defined(__DOS__)
#if defined(__APPLE__) && defined(__MACH__)
#include <TargetConditionals.h>
#if !TARGET_OS_IPHONE
#define SC_MACX 1
#endif // !TARGET_OS_IPHONE
#endif // defined(__APPLE__) && defined(__MACH__)
#if (defined(macintosh) || defined(Macintosh)) && !defined(__MACH__)
#define SC_MACO 1
#endif // (defined(macintosh) || defined(Macintosh)) && !defined(__MACH__)
#if defined(SC_MACX) || defined(SC_MACO)
#define SC_MAC 1
#endif // defined(SC_MACX) || defined(SC_MACO)
#ifdef __linux__
#define SC_LINUX 1
#endif // __linux__
#if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__) || defined(__DragonFly__)
#define SC_BSD 1
#endif // defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__) || defined(__DragonFly__)
#if !defined(SC_WIN32) && !defined(SC_DOS) && !defined(SC_MAC) && !defined(SC_LINUX) && !defined(SC_BSD)
#define SC_BUILD_OS_UNKNOWN_OR_UNAVAILABLE 1
#endif // !defined(SC_WIN32) && !defined(SC_DOS) && !defined(SC_MAC) && !defined(SC_LINUX) && !defined(SC_BSD)
#ifdef __INTEL_LLVM_COMPILER
#define SC_INTELX 1
#endif // __INTEL_LLVM_COMPILER
#ifdef __INTEL_COMPILER
#define SC_INTELO 1
#endif // __INTEL_COMPILER
#if defined(SC_INTELX) || defined(SC_INTELO)
#define SC_INTEL 1
#endif // defined(SC_INTELX) || defined(SC_INTELO)
#ifdef __TINYC__
#define SC_TINYC 1
#endif // __TINYC__
#if defined(__clang__) && !defined(SC_INTEL)
#define SC_CLANG 1
#endif // defined(__clang__) && !defined(SC_INTEL)
#if defined(__GNUC__) && !defined(__clang__) && !defined(SC_INTEL) && !defined(SC_TINYC)
#define SC_GCC 1
#endif // defined(__GNUC__) && !defined(__clang__) && !defined(SC_INTEL) && !defined(SC_TINYC)
#if defined(_MSC_VER) && !defined(__clang__) && !defined(SC_INTEL) && !defined(SC_TINYC)
#define SC_MSVC
#endif // defined(_MSC_VER) && !defined(__clang__) && !defined(SC_INTEL) && !defined(SC_TINYC)
#if !defined(SC_INTEL) && !defined(SC_TINYC) && !defined(SC_CLANG) && !defined(SC_GCC) && !defined(SC_MSVC)
#define SC_COMPILER_UNKNOWN 1
#endif // !defined(SC_INTEL) && !defined(SC_TINYC) && !defined(SC_CLANG) && !defined(SC_GCC) && !defined(SC_MSVC)
#if defined(_M_ARM64) || defined(_M_ARM64EC) || defined(__aarch64__)
#define SC_ARM64 1
#endif // defined(_M_ARM64) || defined(_M_ARM64EC) || defined(__aarch64__)
#if (defined(_M_X64) || defined(__x86_64__)) && !defined(SC_ARM64)
#define SC_X64 1
#endif // (defined(_M_X64) || defined(__x86_64__)) && !defined(SC_ARM64)
#if defined(_M_ARM) || defined(__arm__)
#define SC_ARM32 1
#endif // defined(_M_ARM) || defined(__arm__)
#if (defined(_M_IX86) && !defined(_M_I86)) || defined(__i386__) || defined(__386__)
#define SC_X86_32 1
#endif // (defined(_M_IX86) && !defined(_M_I86)) || defined(__i386__) || defined(__386__)
#if defined(__powerpc__) || defined(__ppc__) || defined(__PPC__) || defined(__POWERPC__) || defined(_M_PPC)
#define SC_POWERPC 1
#endif // defined(__powerpc__) || defined(__ppc__) || defined(__PPC__) || defined(__POWERPC__) || defined(_M_PPC)
#if defined(SC_X64) || defined(SC_X86_32)
#define SC_X86 1
#endif // defined(SC_X64) || defined(SC_X86_32)
#if defined(SC_ARM64) || defined(SC_ARM32)
#define SC_ARM 1
#endif // defined(SC_ARM64) || defined(SC_ARM32)
#if defined(SC_X64) || defined(SC_ARM64) || defined(__powerpc64__) || defined(__ppc64__)
#define SC_64BIT 1
#endif // defined(SC_X64) || defined(SC_ARM64) || defined(__powerpc64__) || defined(__ppc64__)
#if !defined(SC_X86) && !defined(SC_ARM) && !defined(SC_POWERPC)
#define SC_ARCHITECTURE_UNKNOWN 1
#endif // !defined(SC_X86) && !defined(SC_ARM) && !defined(SC_POWERPC)
#ifdef SC_MSVC
#pragma endregion
#endif // SC_MSVC
#ifdef SC_MSVC
#pragma region Core Types
#endif // SC_MSVC
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned long uint32;
typedef unsigned long long uint64;
typedef signed char int8;
typedef short int16;
typedef long int32;
typedef long long int64;
typedef float float32;
typedef double float64;
#ifdef SC_MSVC
#pragma endregion
#endif // SC_MSVC
#ifdef SC_MSVC
#define SC_INLINEFUNCHELPER __forceinline
#else
#define SC_INLINEFUNCHELPER inline
#endif // SC_MSVC
#ifdef SC_DEBUG
#define SC_SPECIALSTATIC static
#define SC_INLINEFUNC inline
#else
#define SC_SPECIALSTATIC static SC_INLINEFUNCHELPER
#define SC_INLINEFUNC SC_INLINEFUNCHELPER
#endif // SC_DEBUG
#ifdef __cplusplus
#define SC_C_CODE_START extern "C" {
#define SC_C_CODE_STOP }
#define SC_PARAMS_ZERO
#else
#define SC_C_CODE_START
#define SC_C_CODE_STOP
#define SC_PARAMS_ZERO void
#endif // __cplusplus