// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/win32_debug.h>
#ifdef SC_WIN32
#include <core/Windows.h>
#include <core/stdio.h>
#include <core/stdlib.h>
void sc_log_win32_status() {
	DWORD m_LastError = GetLastError();
	if (m_LastError != 0)
	{
		SC_LOG("Win32 Error Status: %d", m_LastError);
		char m_DescriptionBuffer[1024];
		DWORD m_DescriptionBufferLength = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, m_LastError, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), m_DescriptionBuffer, 1024, NULL);
		SC_ASSERT0(m_DescriptionBufferLength != 0);
		while (m_DescriptionBuffer[m_DescriptionBufferLength - 1] == '\r' || m_DescriptionBuffer[m_DescriptionBufferLength - 1] == '\n' || m_DescriptionBuffer[m_DescriptionBufferLength - 1] == ' ')
		{
			m_DescriptionBuffer[m_DescriptionBufferLength - 1] = '\0';
		}
		SC_LOG("Win32 Last Error Description: %s", m_DescriptionBuffer);
	}
	else
	{
		SC_LOG("No Win32 errors reported");
	}
}
#ifdef SC_DEBUG
void sc_assert_win32_special(const char* aExpression, const char* aNote, uint64 aLine, const char* aFile, const char* aFunction, long aErrorCode)
{
	char m_CompleteExpressionWithResult[1024];
	{
		char m_DescriptionBuffer[1024];
		DWORD m_DescriptionBufferLength = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, aErrorCode, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), m_DescriptionBuffer, 1024, NULL);
		SC_ASSERT0(m_DescriptionBufferLength != 0);
		while (m_DescriptionBuffer[m_DescriptionBufferLength - 1] == '\r' || m_DescriptionBuffer[m_DescriptionBufferLength - 1] == '\n' || m_DescriptionBuffer[m_DescriptionBufferLength - 1] == ' ')
		{
			m_DescriptionBuffer[m_DescriptionBufferLength - 1] = '\0';
		}
		snprintf(m_CompleteExpressionWithResult, 1024, "Expression (%s) is evaluated as error code %d (%s)", aExpression, aErrorCode, m_DescriptionBuffer);
	}
	char m_FullOutputString[2048];
	if (aNote[0] != '\0') {
		snprintf(m_FullOutputString, 2048, "Assertion failed!\n%s\nFrom:\n%s in %s:%s:%llu\nPress OK to debug", aNote, m_CompleteExpressionWithResult, aFile, aFunction, aLine);
	}
	else {
		snprintf(m_FullOutputString, 2048, "Assertion failed!\n%s\n@\n%s:%s:%llu\nPress OK to debug", m_CompleteExpressionWithResult, aFile, aFunction, aLine);
	}
	if (MessageBoxA(NULL, m_FullOutputString, "Fatal Error", MB_OKCANCEL) == IDOK) {
#ifdef SC_MSVC
		__debugbreak();
#endif // SC_MSVC
	}
	exit(aErrorCode);
}
#endif // SC_DEBUG
#endif // SC_WIN32