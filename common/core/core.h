// BismIllahIRRahmaanIRRaheem
/* core game header */

#ifndef SC_CORE_H
#define SC_CORE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef int8_t int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;
typedef float float32;
typedef double float64;
typedef struct matrix4x4 {
	float32 m[16];
} matrix4x4;
typedef struct float2 {
	float32 x, y;
} float2;
typedef struct float3 {
	float32 x, y, z;
} float3;
#if defined(_MSC_VER)
typedef struct __declspec(align(16)) float4 {
#elif defined(__GNUC__) || defined(__clang__) || defined(__TINYC__)
typedef struct __attribute__((aligned(16))) float4 {
#else
#error A 16-byte struct alignment attribute is required for float4
#endif
	float32 x, y, z, w;
} float4;
typedef struct int2 {
	int32 x, y;
} int2;
typedef struct int3 {
	int32 x, y, z;
} int3;
typedef struct int4 {
	int32 x, y, z, w;
} int4;
typedef struct uint2 {
	uint32 x, y;
} uint2;
typedef struct uint3 {
	uint32 x, y, z;
} uint3;
typedef struct uint4 {
	uint32 x, y, z, w;
} uint4;
#if defined(_M_X64) || defined(__x86_64__) || defined(__ppc64__) || defined(__aarch64__) || defined(_M_AMD64) || defined(_M_IA64) || defined(__ARM_ARCH_ISA_A64) || defined(_M_ARM64)
#define SC_64BIT
typedef uint64 ulargeint;
typedef int64 largeint;
typedef float64 largefloat;
#else
#define SC_32BIT
typedef uint32 ulargeint;
typedef int32 largeint;
typedef float32 largefloat;
#endif // defined(_M_X64) || defined(__x86_64__) || defined(__ppc64__) || defined(__aarch64__) || defined(_M_AMD64) || defined(_M_IA64) || defined(__ARM_ARCH_ISA_A64) || defined(_M_ARM64)
#if defined(_M_X64) || defined(__x86_64__) || defined(_M_AMD64)
#define SC_X64
#endif // defined(_M_X64) || defined(__x86_64__) || defined(_M_AMD64)
#ifdef __cplusplus
#define SC_CPP
#else
#define SC_C
#endif // __cplusplus
#ifdef _WIN32
#define SC_WINDOWS
#endif // _WIN32
#if defined(_DEBUG) || defined(DEBUG)
#define SC_DEBUG
#else
#define SC_RELEASE
#endif // defined(_DEBUG) || defined(DEBUG)
#ifdef SC_DEBUG
#define SC_INLINEFUNC 
#else
#ifdef _MSC_VER
#define SC_INLINEFUNC __forceinline
#else
#define SC_INLINEFUNC inline
#endif // _MSC_VER
#endif // SC_DEBUG
#ifdef SC_DEBUG
#define SC_SPECIAL_STATIC static
#else
#define SC_SPECIAL_STATIC static SC_INLINEFUNC
#endif // SC_DEBUG
#ifdef SC_CPP
extern "C" {
#endif // SC_CPP
void sc_engine_start();
void sc_engine_end();
void* sc_alloc(size_t aSize);
void sc_free(void* aPtr);
#ifdef SC_CPP
}
#endif // SC_CPP
#endif // !SC_CORE_H