// BismIllahIRRahmaanIRRaheem
/* core runtime debug stuff */

#include <core/corertdebug.h>
#include <core/Windows.h>
#include <core/stdlib.h>
#include <stdio.h>

#ifdef SC_WINDOWS
#define SC_LOG_INTERNAL_OPERATION(aMessage) OutputDebugStringA(aMessage)
#else
#define SC_LOG_INTERNAL_OPERATION(aMessage) printf("%s", aMessage)
#endif // SC_WINDOWS
#define SC_EXIT_ASSERT 0xA
#define SC_EXIT_CHECK 0xC

#ifdef SC_DEBUG
SC_SPECIAL_STATIC void sc_debug_break()
{
#if defined(SC_WINDOWS) && defined(_MSC_VER)
	if (IsDebuggerPresent()) {
		__debugbreak();
	}
#endif // defined(SC_WINDOWS) && defined(_MSC_VER)
}
#endif // SC_DEBUG

SC_SPECIAL_STATIC void Fatality(const char* aMessage, int aExitCode) {
#ifdef SC_DEBUG
	sc_debug_break();
#endif // SC_DEBUG
#ifdef SC_WINDOWS
	MessageBoxA(NULL, aMessage, "Error", MB_OK | MB_ICONERROR);
#else
	printf("Error\n%s\n", aMessage);
#endif // SC_WINDOWS
	exit(aExitCode);
}

#ifdef SC_DEBUG
void sc_log(const char* aMessage, uint32 aLine, const char* aFile, const char* aFunction)
{
	char m_Buffer[1024];
	snprintf(m_Buffer, sizeof(m_Buffer), "[%s:%u] %s: %s\n", aFile, aLine, aFunction, aMessage);
	SC_LOG_INTERNAL_OPERATION(m_Buffer);
}
void sc_assert(const char* aExpression, uint32 aLine, const char* aFile, const char* aFunction)
{
	char m_Buffer[1024];
	snprintf(m_Buffer, sizeof(m_Buffer), "[%s:%u] %s:\nAssertion failed:\n%s", aFile, aLine, aFunction, aExpression);
	Fatality(m_Buffer, SC_EXIT_ASSERT);
}
#else
void sc_check(const char* aMessage)
{
	Fatality(aMessage, SC_EXIT_CHECK);
}
#endif // SC_DEBUG