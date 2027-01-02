// In God's Name
#pragma once
#include <core/time.h>
#ifdef SC_WIN32
#include <core/Windows.h>
#include <core/win32_debug.h>
static float64 g_StartTime;
static LARGE_INTEGER g_Frequency; /* ticks per second */

void sc_time_start()
{
	/* https://learn.microsoft.com/en-us/windows/win32/api/profileapi/nf-profileapi-queryperformancefrequency?devlangs=cpp&f1url=%3FappId%3DDev16IDEF1%26l%3DEN-US%26k%3Dk(PROFILEAPI%2FQueryPerformanceFrequency);k(QueryPerformanceFrequency);k(SolutionItemsProject);k(DevLang-C%2B%2B);k(TargetOS-Windows)%26rd%3Dtrue */
	/* If the installed hardware supports a high-resolution performance counter, the return value is nonzero. */
	BOOL m_Result = QueryPerformanceFrequency(&g_Frequency);
	SC_WIN32_ASSERT0(m_Result != 0);
	LARGE_INTEGER m_LargeIntegerStartTime;
	
	/* https://learn.microsoft.com/en-us/windows/win32/api/profileapi/nf-profileapi-queryperformancecounter?devlangs=cpp&f1url=%3FappId%3DDev16IDEF1%26l%3DEN-US%26k%3Dk(PROFILEAPI%2FQueryPerformanceCounter);k(QueryPerformanceCounter);k(SolutionItemsProject);k(DevLang-C%2B%2B);k(TargetOS-Windows)%26rd%3Dtrue */
	/* If the function succeeds, the return value is nonzero */
	m_Result = QueryPerformanceCounter(&m_LargeIntegerStartTime);
	SC_WIN32_ASSERT0(m_Result != 0);

	g_StartTime = m_LargeIntegerStartTime.QuadPart;
	g_StartTime /= g_Frequency.QuadPart; 
}

float64 sc_get_time_not_since_engine_startup(SC_PARAMS_ZERO)
{
	LARGE_INTEGER m_CurrentTimeInTicks;
	// no need to assert anything now because QPC and QPF already succeeded during startup - any possible error would be because of invalid params which aren't much of a problem here
	QueryPerformanceCounter(&m_CurrentTimeInTicks);
	return (float64)m_CurrentTimeInTicks.QuadPart / g_Frequency.QuadPart;
}

float64 /* float64's are used to prevent overflows */ sc_get_time_since_engine_startup(SC_PARAMS_ZERO)
{
	LARGE_INTEGER m_CurrentTimeInTicks;
	// no need to assert anything now because QPC and QPF already succeeded during startup - any possible error would be because of invalid params which aren't much of a problem here
	QueryPerformanceCounter(&m_CurrentTimeInTicks);
	return ((float64)m_CurrentTimeInTicks.QuadPart / g_Frequency.QuadPart) - g_StartTime;
}

void sc_sleep(float32 /* why 64?*/ aSeconds)
{
	Sleep(aSeconds * 1000); /* Sleep makes this thread sleep, not hang */
}

void sc_time_end()
{
	// nothing allocated on the heap yet
}
#endif // SC_WIN32