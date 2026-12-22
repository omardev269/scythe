// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/coredef.h>

SC_C_CODE_START
// requires: time subsystem
void sc_profiler_start();
// if < 1 second was the time since engine startup then this should return 0
uint32 sc_get_frames_per_second();
// an end_frame call for this subsystem must have happened for this function to not return 0.0f
float64 sc_get_delta_time();
// cheaper version of sc_get_frames_per_second for 32-bit devices
float32 sc_get_delta_time_32bit();
// must be the LAST subsystem function call in the frame
void sc_profiler_end_frame();
// requires: continuation of the time subsystem
void sc_profiler_end();
SC_C_CODE_STOP