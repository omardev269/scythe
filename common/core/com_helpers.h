// In God's Name
#pragma once
#include <core/debug.h>
#ifdef SC_WIN32
#include <core/win32_debug.h>
#include <core/Windows.h>
#define SC_RELEASE_ON_NON_NULL(dToRelease) if ((dToRelease) != NULL) (dToRelease)->Release()
#define SC_RELEASE_ON_NON_NULL_NULLIFY(dToRelease) if ((dToRelease) != NULL) { (dToRelease)->Release(); dToRelease = NULL; }
#define SC_DISMISS_ON_FAILURE_STANDARD_WIN32(dExpression) if (!(dExpression)) { sc_log_win32_status(); SC_LOG("(%s) = false", #dExpression); Dismiss(); return SC_RETURN_ON_FAILURE; }
#define SC_DISMISS_ON_FAILURE_HRESULT(dHresult) if (!((long)(dHresult) >= 0)) { SetLastError(dHresult); sc_log_win32_status(); SC_LOG("FAILED(%s)", #dHresult); Dismiss(); return SC_RETURN_ON_FAILURE; }
#endif // SC_WIN32

#define SC_RETURN_ON_FAILURE false
#define SC_DISMISS_ON_FAILURE(dExpression) if (!(dExpression)) { SC_LOG("(%s) = false", #dExpression); Dismiss(); return SC_RETURN_ON_FAILURE; }
// not Windows-only
#define SC_DISMISS_ON_NULL(dToDismiss) if ((dToDismiss) != NULL) (dToDismiss)->Dismiss()
#define SC_DISMISS_ON_NULL_NULLIFY(dToDismiss) if ((dToDismiss) != NULL) { (dToDismiss)->Dismiss(); dToDismiss = NULL; }

