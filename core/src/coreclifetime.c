// BismIllahIRRahmaanIRRaheem
/* engine C lifetime */

#include <core/core.h>

void sc_allocator_start();

void sc_allocator_end();

void sc_windowing_start();

void sc_windowing_end();

void sc_engine_start()
{
	sc_allocator_start();
	sc_windowing_start();
}

void sc_engine_end()
{
	sc_windowing_end();
	sc_allocator_end();
}