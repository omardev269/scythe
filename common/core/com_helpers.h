// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/win32_debug.h>
#ifdef SC_WIN32
#define SC_RELEASE_ON_NULL(dToRelease) if ((dToRelease) != NULL) (dToRelease)->Release()
#define SC_RELEASE_ON_NULL_NULLIFY(dToRelease) if ((dToRelease) != NULL) { dToRelease = NULL; (dToRelease)->Release(); }
#endif // SC_WIN32

#define SC_DISMISS_ON_FAILURE(dExpression) if (!(dExpression)) { SC_LOG("(%s) = false", #dExpression); Dismiss(); }
// not Windows-only
#define SC_DISMISS_ON_NULL(dToDismiss) if ((dToDismiss) != NULL) (dToDismiss)->Dismiss()
#define SC_DISMISS_ON_NULL_NULLIFY(dToDismiss) if ((dToDismiss) != NULL) { dToDismiss = NULL; (dToDismiss)->Dismiss(); }

