// BismIllahIRRahmaanIRRaheem
/* d3d11 device impl */

#include <d3d11device.h>
#ifdef SC_ALLOW_D3D11
bool scythe::D3D11Device::Create(Window* apWindow)
{
	h_Window = (HWND)apWindow->GetNativeWindow();
	OutputDebugStringA("AlhamdullIllah!\n");
	return true;
}
void scythe::D3D11Device::BeginFrame()
{

}
void scythe::D3D11Device::EndFrame()
{

}
void scythe::D3D11Device::Dismiss()
{

}
#endif // SC_ALLOW_D3D11