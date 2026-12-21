// BismIllahIRRahmaanIRRaheem
#pragma once
#include <core/coredef.h>
SC_C_CODE_START
void sc_zero_memory(void* apMemory, size_t aByteSize);
void* sc_alloc(size_t aByteSize);
void sc_free(void* apMemory);
SC_C_CODE_STOP