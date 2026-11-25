// BismIllahIRRahmaanIRRaheem
/* core runtime debug header */

#ifndef SC_CORE_RTDEBUG_H
#define SC_CORE_RTDEBUG_H
#include <core/core.h>
#ifdef SC_CPP
extern "C" {
#endif // SC_CPP
#ifdef SC_DEBUG
void sc_log(const char* aMessage, uint32 aLine, const char* aFile, const char* aFunction);
void sc_assert(const char* aExpression, uint32 aLine, const char* aFile, const char* aFunction);
#else
void sc_check(const char* aMessage);
#endif // SC_DEBUG
#ifdef SC_CPP
}
#endif // SC_CPP
#ifdef SC_DEBUG
#define SC_ASSERT(aExpression) if (!(aExpression)) sc_assert(#aExpression, __LINE__, __FILE__, __FUNCTION__)
#define SC_CHECK(aExpression, aMessage) (aExpression) (aMessage)
#define SC_LOG(aMessage) sc_log(aMessage, __LINE__, __FILE__, __FUNCTION__)
#define SC_SMART_CHECK(aExpression, aMessage) SC_ASSERT(aExpression)
#else
#define SC_LOG(aMessage) (aMessage)
#define SC_CHECK(aExpression, aMessage) if (!(aExpression)) sc_check(aMessage)
#define SC_ASSERT(aExpression) (aExpression)
#define SC_SMART_CHECK(aExpression, aMessage) SC_CHECK(aExpression, aMessage)
#endif // SC_DEBUG
#define SC_RETURN_ON_FAILURE false
#define SC_RET_SMART_CHECK(aExpression, aMessage) if (!(aExpression)) { SC_LOG(aMessage); return SC_RETURN_ON_FAILURE; }
#define SC_DISMISS_SMART_CHECK(aExpression, aMessage) if (!(aExpression)) { SC_LOG(aMessage); this->Dismiss(); return SC_RETURN_ON_FAILURE; }
#endif // SC_CORE_RTDEBUG_H