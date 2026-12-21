// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/win32_debug.h>
#ifdef SC_WIN32
#include <core/Windows.h>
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
#endif // SC_WIN32