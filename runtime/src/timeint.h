// BismIllahIRRahmaanIRRaheem
/* internal engine time lifecycle API */

#ifndef SC_RUNTIME_TIMEINT_H
#define SC_RUNTIME_TIMEINT_H
#include <runtime/time.h>
#ifdef __cplusplus
extern "C" {
#endif
bool sc_init_time(void);
void sc_deinit_time(void);
#ifdef __cplusplus
}
#endif
#endif // !SC_RUNTIME_TIMEINT_H
