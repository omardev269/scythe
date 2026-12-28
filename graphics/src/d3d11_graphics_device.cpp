// BismIllahIRRahmaanIRRaheem
#include "d3d11_graphics_device.h"
#ifdef SC_ALLOW_D3D11
#include <core/win32_debug.h>
#include <core/com_helpers.h>
bool scythe::D3D11GraphicsDevice::Create(SC_HWINDOW ahWindow)
{
	SC_DISMISS_ON_FAILURE(ahWindow.ptr != NULL);
	// loading the Direct3D11 DLL
	h_Direct3d11 = LoadLibraryA("d3d11.dll");
	SC_DISMISS_ON_FAILURE_STANDARD_WIN32(h_Direct3d11 != NULL);
	// creating the device and context
#ifdef SC_DEBUG
	if (FAILED())
	{
		SC_LOG
#endif

#ifdef SC_DEBUG
	}
#endif
	return true; /* succeeded */
}

void scythe::D3D11GraphicsDevice::BeginFrame()
{
}

void scythe::D3D11GraphicsDevice::EndFrame()
{
}

void scythe::D3D11GraphicsDevice::Dismiss()
{
	if (h_Direct3d11)
	{
		FreeLibrary(h_Direct3d11);
	}
	delete this;
}
#endif // SC_ALLOW_D3D11