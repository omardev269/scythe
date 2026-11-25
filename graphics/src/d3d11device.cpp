// BismIllahIRRahmaanIRRaheem
/* d3d11 device impl */

#include <d3d11device.h>
#ifdef SC_ALLOW_D3D11
#include <core/win32debug.h>
#include <core/stdlib.h>
#include <stdio.h>

SC_SPECIAL_STATIC void sc_to_nstr(const WCHAR* aString, char* aOutString, size_t aOutStringSize) {
	SC_SMART_CHECK(aOutStringSize > 0, "Output string size must be greater than 0");
	size_t m_Index = 0;
	while (m_Index < aOutStringSize - 1 && aString[m_Index] != L'\0') {
		if (aString[m_Index] > 127) {
			aOutString[m_Index] = '?'; 
		}
		else {
			aOutString[m_Index] = (char)aString[m_Index];
		}
		m_Index++;
	}
	if (m_Index < aOutStringSize - 1) {
		aOutString[m_Index] = '\0';
	}
}

bool scythe::D3D11Device::Create(Window* apWindow)
{
	h_Window = (HWND)apWindow->GetNativeWindow();
	SC_DISMISS_SMART_CHECK(h_Window, "Window handle is NULL");
	i_Device = NULL;
	i_Context = NULL;
	m_FeatureLevel = D3D_FEATURE_LEVEL_1_0_GENERIC;
	h_D3D11 = NULL;
	h_D3D11 = LoadLibraryA("d3d11.dll");
	i_MasterRtv = NULL;
	i_DxgiAdapter = NULL;
	i_DxgiDevice = NULL;
	i_DxgiFactory = NULL;
	i_DxgiSwapchain = NULL;
	SC_DISMISS_SMART_CHECK(h_D3D11 != NULL, "Failed to load d3d11.dll");
	{
		PFN_D3D11_CREATE_DEVICE p_D3D11CreateDevice = (PFN_D3D11_CREATE_DEVICE)GetProcAddress(h_D3D11, "D3D11CreateDevice");
		SC_DISMISS_SMART_CHECK(p_D3D11CreateDevice != NULL, "Failed to get the address of D3D11CreateDevice from d3d11.dll");
#ifdef SC_DEBUG
		if (FAILED(p_D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, D3D11_CREATE_DEVICE_DEBUG, NULL, 0, D3D11_SDK_VERSION, &i_Device, &m_FeatureLevel, &i_Context))) {
			SC_LOG("Debug layer unavailable");
#endif // SC_DEBUG
			/* some devices have hw acceleration but not the SDK layer */
			if (FAILED(p_D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &i_Device, &m_FeatureLevel, &i_Context))) {
				SC_LOG("Hardware acceleration disabled");
				if (FAILED(p_D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_WARP /* software rendering, using the CPU instead of the GPU */, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &i_Device, &m_FeatureLevel, &i_Context))) {
					SC_LOG("Failed to create D3D11 device"); /* as long as d3d11.dll exists there must be a WARP backend - so this shouldn't technically happen NGL */
					return false;
				}
			}
#ifdef SC_DEBUG
		}
#endif // SC_DEBUG
	}
	{
		if (m_FeatureLevel >= /* D3D feature levels increase in value when they increase in version number thankfully */ D3D_FEATURE_LEVEL_12_0) {
			SC_LOG("Feature level: >= 12.0");
		}
		else if (m_FeatureLevel == D3D_FEATURE_LEVEL_11_1) {
			SC_LOG("Feature level: 11.1");
		}
		else if (m_FeatureLevel == D3D_FEATURE_LEVEL_11_0) {
			SC_LOG("Feature level: 11.0");
		}
		else if (m_FeatureLevel == D3D_FEATURE_LEVEL_10_1) {
			SC_LOG("Feature level: 10.1");
		}
		else if (m_FeatureLevel == D3D_FEATURE_LEVEL_10_0) {
			SC_LOG("Feature level: 10.0");
		}
		else if (m_FeatureLevel == D3D_FEATURE_LEVEL_9_3) {
			SC_LOG("Feature level: 9.3");
		}
		else if (m_FeatureLevel == D3D_FEATURE_LEVEL_9_2) {
			SC_LOG("Feature level: 9.2");
		}
		else if (m_FeatureLevel == D3D_FEATURE_LEVEL_9_1) {
			SC_LOG("Feature level: 9.1");
		}
		else {
			SC_LOG("Feature level: unknown");
			return false;
		}
	}
	SC_WIN32_DISMISS_SMART_CHECK(i_Device->QueryInterface(__uuidof(IDXGIDevice) /* we want an IDXGIDevice */, (void**)&i_DxgiDevice), "Failed to get the IDXGIDevice");
	SC_WIN32_DISMISS_SMART_CHECK(i_DxgiDevice->GetParent(__uuidof(IDXGIAdapter), (void**)&i_DxgiAdapter), "Failed to get the IDXGIAdapter");
	{
		DXGI_ADAPTER_DESC m_AdapterDesc;
		i_DxgiAdapter->GetDesc(&m_AdapterDesc);
		m_AllVramBytes = m_AdapterDesc.DedicatedVideoMemory + m_AdapterDesc.SharedSystemMemory;
		m_VramBytes = m_AdapterDesc.DedicatedVideoMemory;
		sc_to_nstr(m_AdapterDesc.Description, m_GpuName, sizeof(m_GpuName));
		SC_LOG(m_GpuName);
		char m_VramString[256];
		snprintf(m_VramString, sizeof(m_VramString), "VRAM: %lluMB (%lluMiB total)", m_VramBytes / 1024 / 1024, m_AllVramBytes / 1024 / 1024);
		SC_LOG(m_VramString);
	}
	SC_WIN32_DISMISS_SMART_CHECK(i_DxgiAdapter->GetParent(__uuidof(IDXGIFactory), (void**)&i_DxgiFactory), "Failed to get the IDXGIFactory");
	{
		DXGI_SWAP_CHAIN_DESC m_SwapchainDesc;
		memset(&m_SwapchainDesc, 0, sizeof(DXGI_SWAP_CHAIN_DESC));
		// we've zeroed out the struct
		m_SwapchainDesc.BufferCount = 1;
		m_SwapchainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		// some flags are left as default (0) like the width and height, which is DXGI's job to retrieve
		m_SwapchainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; /* used for rendering */
		m_SwapchainDesc.OutputWindow = h_Window;
		m_SwapchainDesc.SampleDesc.Count = 1; /* multisampling through the swapchain is useless since deferred rendering exists - and because of flip-model rendering (which I actually want) */
		m_SwapchainDesc.Windowed = TRUE; /* not fullscreen */
		SC_WIN32_DISMISS_SMART_CHECK(i_DxgiFactory->CreateSwapChain(i_Device, &m_SwapchainDesc, &i_DxgiSwapchain), "Failed to create the swap chain");
	}
	{
		// the RTV is technically a view of the backbuffer owned by the swapchain
		ID3D11Texture2D* i_Backbuffer; /* don't need to NULL it since an error should be indicated by the HRESULT returned by GetBuffer */
		SC_WIN32_DISMISS_SMART_CHECK(i_DxgiSwapchain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&i_Backbuffer), "Failed to get the backbuffer from the swapchain");
		SC_WIN32_DISMISS_SMART_CHECK(i_Device->CreateRenderTargetView(i_Backbuffer, NULL, &i_MasterRtv), "Failed to create the main render target view for the swapchain's backbuffer");
		i_Backbuffer->Release(); /* plain release since it shouldn't be invalid because of our HRESULT check*/
	}
	SC_LOG("D3D11 device created - thankfully");
	return true;
}
void scythe::D3D11Device::BeginFrame()
{
	const float m_ClearColor[4] = { 0.0f, 1.0f, 0.0f, 1.0f };
	i_Context->ClearRenderTargetView(i_MasterRtv, m_ClearColor);
}
void scythe::D3D11Device::EndFrame()
{
	SC_WIN32_SMART_CHECK(i_DxgiSwapchain->Present(0, 0), "Failed to present to the window");
}
void scythe::D3D11Device::Dismiss()
{
	SC_WIN32_RELEASE(i_MasterRtv);
	SC_WIN32_RELEASE(i_DxgiSwapchain);
	SC_WIN32_RELEASE(i_DxgiFactory);
	SC_WIN32_RELEASE(i_DxgiAdapter);
	if (h_D3D11) {
		FreeLibrary(h_D3D11);
	}
	delete this;
}
#endif // SC_ALLOW_D3D11