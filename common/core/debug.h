// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/coredef.h>
SC_C_CODE_START
#ifdef SC_DEBUG
void sc_assert(const char* aExpression, const char* aNote, uint64 aLine, const char* aFile, const char* aFunction);
void sc_log(uint64 aLine, const char* aFile, const char* aFunction, const char* fmt, ...);
#endif // SC_DEBUG
SC_C_CODE_STOP

#ifdef SC_DEBUG
// No special message on failure nor is there a special function called on failure
#define SC_ASSERT0(dExpression) do { if (!(dExpression)) { sc_assert(#dExpression, "", __LINE__, __FILE__, __func__); } } while(0)
// Special message on failure but no special function to be ran on failure
#define SC_ASSERT1(dExpression, dMessageOnFailure) do { if (!(dExpression)) { sc_assert(#dExpression, dMessageOnFailure, __LINE__, __FILE__, __func__); } } while(0)
// Special message on failure and a special function ran on failure (BEFORE the error throw)
#define SC_ASSERT2(dExpression, dMessageOnFailure, dFunctionOnFailure) do { if (!(dExpression)) { dFunctionOnFailure(); sc_assert(#dExpression, dMessageOnFailure, __LINE__, __FILE__, __func__); } } while(0)
// Print to the native debug output for the OS a formatted string
#define SC_LOG(fmt, ...) sc_log(__LINE__, __FILE__, __func__, (fmt), __VA_ARGS__)
#else
// No special message on failure nor is there a special function called on failure
#define SC_ASSERT0(dExpression) do {} while(0)
// Special message on failure but no special function to be ran on failure
#define SC_ASSERT1(dExpression, dMessageOnFailure) do {} while(0)
// Special message on failure and a special function ran on failure (BEFORE the error throw)
#define SC_ASSERT2(dExpression, dMessageOnFailure, dFunctionOnFailure) do {} while(0)
// Print to the native debug output for the OS a formatted string
#define SC_LOG(fmt, ...)
#endif // SC_DEBUG