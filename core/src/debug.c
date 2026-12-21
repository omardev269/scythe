// BismIllahIRRahmaanIRRaheem
#include <core/debug.h>
#include <core/stdio.h>
#include <core/stdlib.h>
#ifdef SC_WIN32
#include <core/Windows.h>
#endif // SC_WIN32

#define SC_EXIT_ASSERT 3

#ifdef SC_DEBUG
void sc_assert(const char* aExpression, const char* aNote, uint64 aLine, const char* aFile, const char* aFunction) {
	char m_FullOutputString[1024];
	if (aNote[0] != '\0') {
#ifdef SC_WIN32
		snprintf(m_FullOutputString, 1024, "Assertion failed!\n%s\nFrom:\n%s in %s:%s:%llu\nPress OK to debug", aNote, aExpression, aFile, aFunction, aLine);
#else
		snprintf(m_FullOutputString, 1024, "Assertion failed!\n%s\nFrom:\n%s in %s:%s:%d", aNote, aExpression, aFile, aFunction, aLine);
#endif // SC_WIN32
	}
	else {
#ifdef SC_WIN32
		snprintf(m_FullOutputString, 1024, "Assertion failed!\n%s\n@\n%s:%s:%llu\nPress OK to debug", aExpression, aFile, aFunction, aLine);
#else
		snprintf(m_FullOutputString, 1024, "Assertion failed!\n%s\n@\n%s:%s:%llu", aExpression, aFile, aFunction, aLine);
#endif // SC_WIN32
	}
#ifdef SC_WIN32
	if (MessageBoxA(NULL, m_FullOutputString, "Fatal Error", MB_OKCANCEL) == IDOK) {
#ifdef SC_MSVC
 		__debugbreak();
#endif // SC_MSVC
	}
#else
	printf("Fatal Error\n%s\n", m_FullOutputString);
#endif // SC_WIN32
	exit(SC_EXIT_ASSERT);
}
void sc_log(uint64 aLine, const char* aFile, const char* aFunction, const char* fmt, ...)
{
	char m_FinalTextBuffer[4096];
	// fmt-ed string decoding
	{
		char m_Buffer[2048];
		va_list ap;
		va_start(ap, fmt);
		vsnprintf(m_Buffer, 2048, fmt, ap);
		va_end(ap);
		snprintf(m_FinalTextBuffer, 4096, "[%s:%s:%llu] %s\n", aFile, aFunction, aLine, m_Buffer);
	}
#ifdef SC_WIN32
	OutputDebugStringA(m_FinalTextBuffer);
#else
	printf("%s", m_FinalTextBuffer);
#endif // SC_WIN32
}
#endif // SC_DEBUG