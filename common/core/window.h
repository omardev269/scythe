// BismIllahIRRahmaanIRRaheem

#pragma once
#include <core/coredef.h>
struct SC_HWINDOW_ {
	void* ptr;
};
#ifndef __cplusplus
#define SC_HWINDOW struct SC_HWINDOW_
#else
#define SC_HWINDOW SC_HWINDOW_
#endif // !__cplusplus
struct SC_WINDOW_DESC {
	uint32 Width;
	uint32 Height;
	bool Resizable;
	bool Borderless;
	const char* Title;
};
SC_C_CODE_START
SC_HWINDOW sc_window_create(struct SC_WINDOW_DESC* apWindowDesc);
void sc_window_begin_frame(SC_HWINDOW ahWindow);
bool sc_window_should_close(SC_HWINDOW ahWindow);
void* sc_window_get_native_handle(SC_HWINDOW ahWindow);
void* sc_window_get_backend_handle(SC_HWINDOW ahWindow);
void sc_window_destroy(SC_HWINDOW ahWindow);
SC_C_CODE_STOP