// BismIllahIRRahmaanIRRaheem
/* d3d11 graphics device decl */

#ifndef SC_D3D11GRAPHICSDEVICE_H
#define SC_D3D11GRAPHICSDEVICE_H
#include <graphics/IGraphicsDevice.h>D3D11_GRAPHICS_DEVIC
#ifdef SC_ALLOW_D3D11
#include <core/Windows.h>
#include <d3d11.h>
#include <mutex>
namespace scythe {
	struct D3D11Context {
		std::unique_lock<std::mutex> h_Lock;
		ID3D11DeviceContext* i_Context;
	};
	enum class D3D11_GRAPHICS_DEVICE_POINTER_TO_GET {
		D3D11_GRAPHICS_DEVICE_CONTEXT
	};
	enum class D3D11_GRAPHICS_DEVICE_UINT64_TO_GET {
		D3D11_GRAPHICS_DEVICE_VRAM_BYTES,
		D3D11_GRAPHICS_DEVICE_ALL_VRAM_BYTES
	};
	enum class D3D11_GRAPHICS_DEVICE_BOOL_TO_GET {
		D3D11_GRAPHICS_DEVICE_WARP,
		D3D11_GRAPHICS_DEVICE_DEPTH_ENABLED
	};
	enum class D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET {
		D3D11_GRAPHICS_DEVICE_CLEAR_COLOR
	};
	class D3D11GraphicsDevice : public IGraphicsDevice {
		// -win32
		HWND h_Window;
		HMODULE h_D3D11;
		// -scythe variables
		Window* p_Window;
		// -d3d11 interfaces
		ID3D11Device* i_Device;
		ID3D11DeviceContext* i_Context;
		ID3D11RenderTargetView* i_MasterRtv;
		ID3D11DepthStencilView* i_DepthStencilView;
		ID3D11DepthStencilState* i_DepthStencilStateEnabled;
		ID3D11DepthStencilState* i_DepthStencilStateDisabled;
		ID3D11RasterizerState* i_RasterizerState;
		ID3D11BlendState* i_TransparencyBlendState;
		// -other d3d11 variables
		D3D11_VIEWPORT m_Viewport;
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
		std::mutex h_ContextMutex; /* the immediate context is not thread safe */
		float4 m_ClearColor;
		RECT m_OldRect;
		bool m_Warp;
		bool m_DepthEnabled;
		void BindDeviceDefaults(ID3D11DeviceContext* aiContext);
		D3D11Context GetContext() { return D3D11Context{ std::unique_lock<std::mutex>(h_ContextMutex), i_Context }; }
	public:
		bool Create(Window* apWindow);
		void Reset();
		void BeginFrame() override;
		void EndFrame() override;
		void Dismiss() override;
		// -non-virtual functions
		ID3D11Device* GetGraphicsDevice() { return i_Device; }
		uint64 GetUint64(::scythe::D3D11_GRAPHICS_DEVICE_UINT64_TO_GET aType) const;
		bool GetBool(::scythe::D3D11_GRAPHICS_DEVICE_BOOL_TO_GET aType);
		float4 GetFloat4(::scythe::D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET aType) const;
		D3D11_VIEWPORT GetViewport() const { return m_Viewport; }
		ID3D11RenderTargetView* GetMasterRenderTargetView() const { return i_MasterRtv; }
		ID3D11DepthStencilView* GetDepthStencilView() const { return i_DepthStencilView; }
		D3D11Context GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET aType);
		void DisarmContext(D3D11Context& aContext) { aContext.h_Lock.unlock(); aContext.i_Context = NULL; }
		void SetDepth(bool aEnabled);
		bool IsWarp() const { return m_Warp; }
		D3D_FEATURE_LEVEL GetFeatureLevel() const { return m_FeatureLevel; }
	};
}
#endif // SC_ALLOW_D3D11
#endif // !SC_D3D11GRAPHICSDEVICE_H
