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
		// -win32
		HWND h_Window;
		HMODULE h_D3D11;
		// -d3d11 interfaces
		ID3D11Device* i_Device;
		ID3D11DeviceContext* i_Context;
		ID3D11RenderTargetView* i_MasterRtv;
		// -dxgi interfaces
		IDXGIDevice* i_DxgiDevice;
		IDXGIAdapter* i_DxgiAdapter;
		IDXGIFactory* i_DxgiFactory;
		IDXGISwapChain* i_DxgiSwapchain;
		// -plain variables
		D3D_FEATURE_LEVEL m_FeatureLevel;
		uint64 m_VramBytes; // no shared memory
		uint64 m_AllVramBytes; // shared memory included
		char m_GpuName[1024];
	public:
		bool Create(Window* apWindow);
		void BeginFrame() override;
		void EndFrame() override;
		void Dismiss() override;
	};
}
#endif // SC_ALLOW_D3D11
#endif // !SC_D3D11DEVICE_H