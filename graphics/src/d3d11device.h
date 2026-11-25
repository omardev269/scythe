// BismIllahIRRahmaanIRRaheem
/* d3d11 device decl */

#ifndef SC_D3D11DEVICE_H
#define SC_D3D11DEVICE_H
#include <graphics/IDevice.h>
#ifdef SC_ALLOW_D3D11
#include <core/Windows.h>
#include <d3d11.h>
namespace scythe {
	class D3D11Device : public IDevice {
		ID3D11Device* i_Device;
		ID3D11DeviceContext* i_Context;
		HWND h_Window;
	public:
		bool Create(Window* apWindow);
		void BeginFrame() override;
		void EndFrame() override;
		void Dismiss() override;
	};
}
#endif // SC_ALLOW_D3D11
#endif // !SC_D3D11DEVICE_H