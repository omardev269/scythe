// BismIllahIRRahmaanIRRaheem
/* device factory */

#include <graphics/IDevice.h>
#ifdef SC_ALLOW_D3D11
#include <d3d11device.h>
#endif // SC_ALLOW_D3D11

void scythe::CreateDevice(IDevice*& oiDevice, scythe::Window* apWindow)
{
	oiDevice = NULL;
#ifdef SC_ALLOW_D3D11
	oiDevice = new D3D11Device;
	if (!((D3D11Device*)oiDevice)->Create(apWindow)) {
		delete oiDevice;
		oiDevice = NULL;
	}
#endif // SC_ALLOW_D3D11
}
