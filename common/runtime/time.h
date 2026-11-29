// BismIllahIRRahmaanIRRaheem
/* engine time system API */

#ifndef SC_RUNTIME_TIME_H
#define SC_RUNTIME_TIME_H
#include <core/core.h>
#ifdef __cplusplus
extern "C" {
#endif
largefloat sc_get_time(void);
largefloat sc_get_time_not_since_engine_startup(void);
largefloat sc_get_delta_and_update_time(largefloat* apLastTime, largefloat* apUpdateTime);
void sc_sleep_seconds(largefloat aSeconds);
#ifdef __cplusplus
}
#endif
#endif // !SC_RUNTIME_TIME_H
