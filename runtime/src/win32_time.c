// BismIllahIRRahmaanIRRaheem
/* high-resolution Windows time implementation */

#include "timeint.h"
#include <core/Windows.h>
#include <core/corertdebug.h>
#include <float.h>

#ifdef SC_WINDOWS
#ifdef SC_64BIT
#define SC_TIME_MAX_SECONDS DBL_MAX
#else
#define SC_TIME_MAX_SECONDS FLT_MAX
#endif

static uint32 sc_time_start_low;
static uint32 sc_time_start_high;
static largefloat sc_time_seconds_per_tick;
static bool sc_time_initialized;

SC_SPECIAL_STATIC largefloat sc_time_ticks_to_float(uint32 aHigh, uint32 aLow)
{
	return (largefloat)aHigh * (largefloat)4294967296.0f + (largefloat)aLow;
}

SC_SPECIAL_STATIC bool sc_time_get_counter(LARGE_INTEGER* apCounter)
{
	if (!QueryPerformanceCounter(apCounter)) {
		SC_SMART_CHECK(false, "QueryPerformanceCounter failed");
		return false;
	}
	return true;
}

SC_SPECIAL_STATIC largefloat sc_time_elapsed_ticks_to_seconds(uint32 aHigh, uint32 aLow)
{
#if defined(SC_64BIT)
	return sc_time_ticks_to_float(aHigh, aLow) * sc_time_seconds_per_tick;
#else
	return (largefloat)aHigh * (largefloat)4294967296.0f * sc_time_seconds_per_tick +
		(largefloat)aLow * sc_time_seconds_per_tick;
#endif
}

bool sc_init_time(void)
{
	LARGE_INTEGER m_Frequency;
	LARGE_INTEGER m_Start;
	largefloat m_FrequencyValue;
	if (sc_time_initialized) {
		return true;
	}
	if (!QueryPerformanceFrequency(&m_Frequency) || m_Frequency.QuadPart <= 0) {
		SC_SMART_CHECK(false, "QueryPerformanceFrequency failed");
		return false;
	}
	if (!sc_time_get_counter(&m_Start)) {
		return false;
	}
	m_FrequencyValue = sc_time_ticks_to_float((uint32)m_Frequency.HighPart, (uint32)m_Frequency.LowPart);
	if (!(m_FrequencyValue > (largefloat)0.0f)) {
		SC_SMART_CHECK(false, "Performance counter frequency is invalid");
		return false;
	}
	sc_time_seconds_per_tick = (largefloat)1.0f / m_FrequencyValue;
	sc_time_start_low = (uint32)m_Start.LowPart;
	sc_time_start_high = (uint32)m_Start.HighPart;
	sc_time_initialized = true;
	return true;
}

void sc_deinit_time(void)
{
	sc_time_initialized = false;
	sc_time_start_low = 0;
	sc_time_start_high = 0;
	sc_time_seconds_per_tick = (largefloat)0.0f;
}

largefloat sc_get_time(void)
{
	LARGE_INTEGER m_Now;
	uint32 m_Low;
	uint32 m_High;
	if (!sc_time_initialized) {
		SC_SMART_CHECK(false, "Time subsystem has not been initialized");
		return (largefloat)0.0f;
	}
	if (!sc_time_get_counter(&m_Now)) {
		return (largefloat)0.0f;
	}
	m_Low = (uint32)m_Now.LowPart - sc_time_start_low;
	m_High = (uint32)m_Now.HighPart - sc_time_start_high - ((uint32)m_Now.LowPart < sc_time_start_low);
	return sc_time_elapsed_ticks_to_seconds(m_High, m_Low);
}

largefloat sc_get_time_not_since_engine_startup(void)
{
#if defined(SC_64BIT)
	LARGE_INTEGER m_Now;
	if (!sc_time_initialized) {
		SC_SMART_CHECK(false, "Time subsystem has not been initialized");
		return (largefloat)0.0f;
	}
	if (!sc_time_get_counter(&m_Now)) {
		return (largefloat)0.0f;
	}
	return sc_time_ticks_to_float((uint32)m_Now.HighPart, (uint32)m_Now.LowPart) * sc_time_seconds_per_tick;
#else
	return sc_get_time();
#endif
}

largefloat sc_get_delta_and_update_time(largefloat* apLastTime, largefloat* apUpdateTime)
{
	largefloat m_CurrentTime;
	largefloat m_Delta;
	if (!apLastTime || !apUpdateTime) {
		SC_SMART_CHECK(false, "Time delta arguments must not be NULL");
		return (largefloat)0.0f;
	}
	m_CurrentTime = *apUpdateTime;
	m_Delta = m_CurrentTime - *apLastTime;
	*apLastTime = m_CurrentTime;
	*apUpdateTime = sc_get_time();
	return m_Delta;
}

void sc_sleep_seconds(largefloat aSeconds)
{
	largefloat m_Milliseconds;
	largeint m_Duration;
	if (!(aSeconds > (largefloat)0.0f) || aSeconds > (largefloat)SC_TIME_MAX_SECONDS) {
		return;
	}
	while (aSeconds >= (largefloat)4096.0f) {
		Sleep(4096000);
		aSeconds -= (largefloat)4096.0f;
	}
	m_Milliseconds = aSeconds * (largefloat)1000.0f;
	m_Duration = (largeint)m_Milliseconds;
	if ((largefloat)m_Duration < m_Milliseconds) {
		++m_Duration;
	}
	if (m_Duration > 0) {
		Sleep((DWORD)m_Duration);
	}
}
#endif // SC_WINDOWS
