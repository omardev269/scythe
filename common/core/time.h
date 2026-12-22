// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/coredef.h>
SC_C_CODE_START
float64 sc_get_time_not_since_engine_startup(SC_PARAMS_ZERO);

float64 sc_get_time_since_engine_startup(SC_PARAMS_ZERO);

void sc_sleep(float32 aSeconds);
SC_C_CODE_STOP