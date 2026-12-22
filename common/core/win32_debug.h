// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/coredef.h>
#ifdef SC_WIN32
#include <core/debug.h>
SC_C_CODE_START
void sc_log_win32_status();
SC_C_CODE_STOP
#define SC_WIN32_ASSERT0(dExpression) SC_ASSERT2((dExpression), "", sc_log_win32_status)
#define SC_WIN32_ASSERT1(dExpression, dMessageOnFailure) SC_ASSERT2((dExpression), dMessageOnFailure, sc_log_win32_status)
#define SC_WIN32_ASSERT2(dHresult) SC_ASSERT0(((dHresult) >= 0))
#define SC_WIN32_ASSERT3(dHresult, dMessageOnFailure) SC_ASSERT1(((dHresult) >= 0), dMessageOnFailure)
#define SC_WIN32_ASSERT4(dHresult) SC_WIN32_ASSERT0(((dHresult) >= 0))
#define SC_WIN32_ASSERT5(dHresult, dMessageOnFailure) SC_WIN32_ASSERT1(((dHresult) >= 0), dMessageOnFailure)
#endif // SC_WIN32