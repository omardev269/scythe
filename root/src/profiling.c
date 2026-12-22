// BismIllahIRRahmaanIRRaheem
#include <root/profiling.h>
#include <core/time.h>

uint32 g_AmountOfFramesRanSinceLastPoll = 0;
uint32 g_ActualFramesPerSecond = 0;
float64 g_LastSecondForFramePolling = 0.0f;

float64 g_LastSecondForDeltaTimePolling = 0.0f;
float64 g_DeltaTime = 0.0f;

void sc_profiler_start()
{
	// nothing much to do here
}

uint32 sc_get_frames_per_second()
{
	return g_ActualFramesPerSecond;
}

float64 sc_get_delta_time()
{
	return g_DeltaTime;
}

float32 sc_get_delta_time_32bit()
{
	return (float32)g_DeltaTime;
}

void sc_profiler_end_frame()
{
	// delta between frames
	{
		// because of easy initialization in the global field I use the since_startup versions because they naturally start with 0
		float64 m_Time = sc_get_time_since_engine_startup();
		g_DeltaTime = m_Time - g_LastSecondForDeltaTimePolling;
		g_LastSecondForDeltaTimePolling = m_Time;
	}
	// FPS calculation
	{
		float64 m_Time = sc_get_time_since_engine_startup();
		if (m_Time - g_LastSecondForFramePolling >= 1.0f)
		{
			g_ActualFramesPerSecond = g_AmountOfFramesRanSinceLastPoll;
			g_AmountOfFramesRanSinceLastPoll = 0;
			g_LastSecondForFramePolling = m_Time;
		}
	}
	// a new frame just ended!! yay!!
	g_AmountOfFramesRanSinceLastPoll += 1;
}

void sc_profiler_end()
{
	// nothing much to do here
}
