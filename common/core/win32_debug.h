// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/coredef.h>
#ifdef SC_WIN32
#include <core/debug.h>
SC_C_CODE_START
void sc_log_win32_status();
#ifdef SC_DEBUG
void sc_assert_win32_special(const char* aExpression, const char* aNote, uint64 aLine, const char* aFile, const char* aFunction, long aErrorCode);
#endif // SC_DEBUG
SC_C_CODE_STOP
// Checks that the expression is true, when false logs info about the last reported Win32 error on the current thread
#define SC_WIN32_ASSERT0(dExpression) SC_ASSERT2((dExpression), "", sc_log_win32_status)
// Checks that the expression is true, when false logs info about the last reported Win32 error on the current thread, and also sends a specific message on failure to the same output as the string #-thing of the expression
#define SC_WIN32_ASSERT1(dExpression, dMessageOnFailure) SC_ASSERT2((dExpression), dMessageOnFailure, sc_log_win32_status)
// Same as SC_ASSERT0 but checks success according to the Win32 error format
#define SC_WIN32_ASSERT2(dHresult) SC_ASSERT0(((long)(dHresult) >= 0))
// Same as SC_ASSERT1 but checks success according to the Win32 error format
#define SC_WIN32_ASSERT3(dHresult, dMessageOnFailure) SC_ASSERT1(((long)(dHresult) >= 0), dMessageOnFailure)
// Same as SC_WIN32_ASSERT0 but checks success according to the Win32 error format
#define SC_WIN32_ASSERT4(dHresult) SC_WIN32_ASSERT0(((long)(dHresult) >= 0))
// Same as SC_WIN32_ASSERT1 but checks success according to the Win32 error format
#define SC_WIN32_ASSERT5(dHresult, dMessageOnFailure) SC_WIN32_ASSERT1(((long)(dHresult) >= 0), dMessageOnFailure)
#ifdef SC_DEBUG
// Same as SC_WIN32_ASSERT2 but logs info about the HRESULT's data (not false / true state only on newer platforms) on failure (NOTE: this is very good for using APIs that are not normally going to be using SetLastError)
#define SC_WIN32_ASSERT6(dHresult) do { if (!((long)(dHresult) >= 0)) { dFunctionOnFailure(); sc_assert_win32_special(#dHresult, "", __LINE__, __FILE__, __func__, dHresult); } } while(0)
// Same as SC_WIN32_ASSERT3 but logs info about the HRESULT's data (not false / true state only on newer platforms) on failure (NOTE: this is very good for using APIs that are not normally going to be using SetLastError)
#define SC_WIN32_ASSERT7(dHresult, dMessageOnFailure) do { if (!((long)(dHresult) >= 0)) { dFunctionOnFailure(); sc_assert_win32_special(#dHresult, dMessageOnFailure, __LINE__, __FILE__, __func__, dHresult); } } while(0)
#else
// Same as SC_WIN32_ASSERT2 but logs info about the HRESULT's data (not false / true state only on newer platforms) on failure (NOTE: this is very good for using APIs that are not normally going to be using SetLastError)
#define SC_WIN32_ASSERT6(dHresult) do {} while(0)
// Same as SC_WIN32_ASSERT3 but logs info about the HRESULT's data (not false / true state only on newer platforms) on failure (NOTE: this is very good for using APIs that are not normally going to be using SetLastError)
#define SC_WIN32_ASSERT7(dHresult, dMessageOnFailure) do {} while(0)
#endif // SC_DEBUG
#endif // SC_WIN32