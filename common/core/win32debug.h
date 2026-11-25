// BismIllahIRRahmaanIRRaheem
/* win32 debug header */

#ifndef SC_CORE_WIN32DEBUG_H
#define SC_CORE_WIN32DEBUG_H
#include <core/core.h>
#ifdef SC_WINDOWS
#include <core/corertdebug.h>
#define SC_WIN32_SMART_CHECK(aHres, aMessage) SC_SMART_CHECK((aHres) >= 0, aMessage)
#define SC_WIN32_CHECK(aHres, aMessage) SC_CHECK((aHres) >= 0, aMessage)
#define SC_WIN32_ASSERT(aHres) SC_ASSERT((aHres) >= 0)
#define SC_WIN32_RET_SMART_CHECK(aHres, aMessage) SC_RET_SMART_CHECK((aHres) >= 0, aMessage)
#define SC_WIN32_DISMISS_SMART_CHECK(aHres, aMessage) SC_DISMISS_SMART_CHECK((aHres) >= 0, aMessage)
#define SC_WIN32_RELEASE(aPtr) if (aPtr) aPtr->Release()
#else
#define SC_WIN32_SMART_CHECK(aHres, aMessage) (aHres)(aMessage)
#define SC_WIN32_CHECK(aHres, aMessage) (aHres)(aMessage)
#define SC_WIN32_ASSERT(aHres) (aHres)
#define SC_WIN32_RET_SMART_CHECK(aHres, aMessage) (aHres)(aMessage)
#define SC_WIN32_DISMISS_SMART_CHECK(aHres, aMessage) (aHres)(aMessage)
#define SC_WIN32_RELEASE(aPtr) (aPtr)
#endif // SC_WINDOWS
#endif // !SC_CORE_WIN32DEBUG_H