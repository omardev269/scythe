// BismIllahIRRahmaanIRRaheem
/* d3d11 graphics device impl */

#include <d3d11graphicsdevice.h>
#ifdef SC_ALLOW_D3D11
#include <core/win32debug.h>
#include <core/stdlib.h>
#include <stdio.h>
#include <wchar.h>
#ifdef SC_ALLOW_IMGUI
#include <imgui.h>
#include <backends/imgui_impl_dx11.h>
#include <backends/imgui_impl_sdl3.h>
#endif // SC_ALLOW_IMGUI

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

bool scythe::D3D11GraphicsDevice::Create(Window* apWindow)
{
	h_Window = NULL;
	h_D3D11 = NULL;
	i_Device = NULL;
	i_Context = NULL;
	i_MasterRtv = NULL;
	i_DepthStencilView = NULL;
	i_DepthStencilStateEnabled = NULL;
	i_DepthStencilStateDisabled = NULL;
	i_RasterizerState = NULL;
	i_TransparencyBlendState = NULL;
	i_DxgiDevice = NULL;
	i_DxgiAdapter = NULL;
	i_DxgiFactory = NULL;
	i_DxgiSwapchain = NULL;
	p_Window = apWindow;
	m_FeatureLevel = D3D_FEATURE_LEVEL_1_0_GENERIC;
	m_VramBytes = 0;
	m_AllVramBytes = 0;
	m_GpuName[0] = '\0';
	m_Warp = false;
	m_DepthEnabled = true;
#ifdef SC_ALLOW_IMGUI
	m_ImGuiInitialized = false;
	m_ImGuiFrameStarted = false;
#endif // SC_ALLOW_IMGUI
	m_ClearColor = { 0.4f, 0.6f, 1.0f, 1.0f };
	memset(&m_Viewport, 0, sizeof(m_Viewport));
	memset(&m_OldRect, 0, sizeof(m_OldRect));
	SC_DISMISS_SMART_CHECK(apWindow != NULL, "Window is NULL");
	h_Window = (HWND)apWindow->GetNativeWindow();
	SC_DISMISS_SMART_CHECK(h_Window != NULL, "Window handle is NULL");
	h_D3D11 = LoadLibraryA("d3d11.dll");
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
					SC_LOG("Failed to create D3D11 graphics device");
					Dismiss();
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
			Dismiss();
			return false;
		}
	}
	SC_WIN32_DISMISS_SMART_CHECK(i_Device->QueryInterface(__uuidof(IDXGIDevice) /* we want an IDXGIDevice */, (void**)&i_DxgiDevice), "Failed to get the IDXGIDevice");
	SC_WIN32_DISMISS_SMART_CHECK(i_DxgiDevice->GetParent(__uuidof(IDXGIAdapter), (void**)&i_DxgiAdapter), "Failed to get the IDXGIAdapter");
	{
		DXGI_ADAPTER_DESC m_AdapterDesc;
		SC_WIN32_DISMISS_SMART_CHECK(i_DxgiAdapter->GetDesc(&m_AdapterDesc), "Failed to get the graphics adapter description");
		m_AllVramBytes = m_AdapterDesc.DedicatedVideoMemory + m_AdapterDesc.SharedSystemMemory;
		m_VramBytes = m_AdapterDesc.DedicatedVideoMemory;
		m_Warp = wcscmp(m_AdapterDesc.Description, L"Microsoft Basic Render Driver") == 0;
		sc_to_nstr(m_AdapterDesc.Description, m_GpuName, sizeof(m_GpuName));
		SC_LOG(m_GpuName);
		char m_VramString[256];
		snprintf(m_VramString, sizeof(m_VramString), "VRAM: %lluMB (%lluMiB total)", m_VramBytes / 1024 / 1024, m_AllVramBytes / 1024 / 1024);
		SC_LOG(m_VramString);
	}
	SC_WIN32_DISMISS_SMART_CHECK(i_DxgiAdapter->GetParent(__uuidof(IDXGIFactory), (void**)&i_DxgiFactory), "Failed to get the IDXGIFactory");
	{
		DXGI_SWAP_CHAIN_DESC m_SwapchainDesc;
		memset(&m_SwapchainDesc, 0/* fill the struct with 0 */, sizeof(DXGI_SWAP_CHAIN_DESC));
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
	{
		memset(&m_Viewport, 0, sizeof(D3D11_VIEWPORT));
		m_Viewport.TopLeftX = 0.0f;
		m_Viewport.TopLeftY = 0.0f;
		m_Viewport.MinDepth = 0.0f;
		m_Viewport.MaxDepth = 1.0f;
		// -
		RECT m_Rect;
		SC_WIN32_DISMISS_SMART_CHECK(GetClientRect(h_Window, &m_Rect), "Failed to get the client rect of the window");
		m_Viewport.Width = static_cast<float32>(m_Rect.right - m_Rect.left);
		m_Viewport.Height = static_cast<float32>(m_Rect.bottom - m_Rect.top);
		m_OldRect = m_Rect;
		D3D11_TEXTURE2D_DESC m_DepthTextureDesc;
		memset(&m_DepthTextureDesc, 0, sizeof(m_DepthTextureDesc));
		m_DepthTextureDesc.Width = (uint32)(m_Rect.right - m_Rect.left);
		m_DepthTextureDesc.Height = (uint32)(m_Rect.bottom - m_Rect.top);
		m_DepthTextureDesc.MipLevels = 1;
		m_DepthTextureDesc.ArraySize = 1;
		m_DepthTextureDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		m_DepthTextureDesc.SampleDesc.Count = 1;
		m_DepthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
		ID3D11Texture2D* i_DepthTexture = NULL;
		SC_WIN32_DISMISS_SMART_CHECK(i_Device->CreateTexture2D(&m_DepthTextureDesc, NULL, &i_DepthTexture), "Failed to create the depth texture");
		HRESULT m_DepthStencilResult = i_Device->CreateDepthStencilView(i_DepthTexture, NULL, &i_DepthStencilView);
		i_DepthTexture->Release();
		SC_WIN32_DISMISS_SMART_CHECK(m_DepthStencilResult, "Failed to create the depth stencil view");
	}
	{
		D3D11_DEPTH_STENCIL_DESC m_Desc;
		memset(&m_Desc, 0, sizeof(m_Desc));
		m_Desc.DepthEnable = TRUE;
		m_Desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		m_Desc.DepthFunc = D3D11_COMPARISON_LESS;
		SC_WIN32_DISMISS_SMART_CHECK(i_Device->CreateDepthStencilState(&m_Desc, &i_DepthStencilStateEnabled), "Failed to create the enabled depth stencil state");
		memset(&m_Desc, 0, sizeof(m_Desc));
		SC_WIN32_DISMISS_SMART_CHECK(i_Device->CreateDepthStencilState(&m_Desc, &i_DepthStencilStateDisabled), "Failed to create the disabled depth stencil state");
	}
	{
		D3D11_RASTERIZER_DESC m_Desc;
		memset(&m_Desc, 0, sizeof(m_Desc));
		m_Desc.CullMode = D3D11_CULL_BACK;
		m_Desc.FillMode = D3D11_FILL_SOLID;
		m_Desc.FrontCounterClockwise = TRUE;
		SC_WIN32_DISMISS_SMART_CHECK(i_Device->CreateRasterizerState(&m_Desc, &i_RasterizerState), "Failed to create the rasterizer state");
	}
	{
		D3D11_BLEND_DESC m_Desc;
		memset(&m_Desc, 0, sizeof(m_Desc));
		D3D11_RENDER_TARGET_BLEND_DESC& r_Target = m_Desc.RenderTarget[0];
		r_Target.BlendEnable = TRUE;
		r_Target.SrcBlend = D3D11_BLEND_SRC_ALPHA;
		r_Target.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		r_Target.BlendOp = D3D11_BLEND_OP_ADD;
		r_Target.SrcBlendAlpha = D3D11_BLEND_ONE;
		r_Target.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
		r_Target.BlendOpAlpha = D3D11_BLEND_OP_ADD;
		r_Target.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
		SC_WIN32_DISMISS_SMART_CHECK(i_Device->CreateBlendState(&m_Desc, &i_TransparencyBlendState), "Failed to create the transparency blend state");
	}
	BindDeviceDefaults(i_Context);
#ifdef SC_ALLOW_IMGUI
	ImGui::SetCurrentContext(p_Window->GetImGuiContext());
	if (m_FeatureLevel < D3D_FEATURE_LEVEL_10_0) {
		SC_LOG("ImGui Direct3D 11 backend requires feature level 10.0 or higher");
		Dismiss();
		return false;
	}
	if (!ImGui_ImplDX11_Init(i_Device, i_Context)) {
		SC_LOG("ImGui Direct3D 11 backend initialization failed");
		Dismiss();
		return false;
	}
	m_ImGuiInitialized = true;
	if (!ImGui_ImplDX11_CreateDeviceObjects()) {
		SC_LOG("ImGui Direct3D 11 device object creation failed");
		Dismiss();
		return false;
	}
#endif // SC_ALLOW_IMGUI
	SC_LOG("D3D11 graphics device created");
	return true;
}
uint64 scythe::D3D11GraphicsDevice::GetUint64(::scythe::D3D11_GRAPHICS_DEVICE_UINT64_TO_GET aType) const
{
	switch (aType) {
	case ::scythe::D3D11_GRAPHICS_DEVICE_UINT64_TO_GET::D3D11_GRAPHICS_DEVICE_VRAM_BYTES:
		return m_VramBytes;
	case ::scythe::D3D11_GRAPHICS_DEVICE_UINT64_TO_GET::D3D11_GRAPHICS_DEVICE_ALL_VRAM_BYTES:
		return m_AllVramBytes;
	}
	SC_SMART_CHECK(false, "Invalid D3D11 graphics-device uint64 selector");
	return 0;
}
bool scythe::D3D11GraphicsDevice::GetBool(::scythe::D3D11_GRAPHICS_DEVICE_BOOL_TO_GET aType)
{
	switch (aType) {
	case ::scythe::D3D11_GRAPHICS_DEVICE_BOOL_TO_GET::D3D11_GRAPHICS_DEVICE_WARP:
		return m_Warp;
	case ::scythe::D3D11_GRAPHICS_DEVICE_BOOL_TO_GET::D3D11_GRAPHICS_DEVICE_DEPTH_ENABLED:
		return m_DepthEnabled;
	}
	SC_SMART_CHECK(false, "Invalid D3D11 graphics-device bool selector");
	return false;
}
float4 scythe::D3D11GraphicsDevice::GetFloat4(::scythe::D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET aType) const
{
	switch (aType) {
	case ::scythe::D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET::D3D11_GRAPHICS_DEVICE_CLEAR_COLOR:
		return m_ClearColor;
	}
	SC_SMART_CHECK(false, "Invalid D3D11 graphics-device float4 selector");
	return float4{ 0.0f, 0.0f, 0.0f, 0.0f };
}
SC_SPECIAL_STATIC bool OnWindowResize(HWND ahWindow, uint32 m_Width, uint32 m_Height, IDXGIFactory* aiFactory, ID3D11Device* aiGraphicsDevice, ID3D11RenderTargetView** apiRenderTargetView, ID3D11DepthStencilView** apiDepthStencilView, IDXGISwapChain** apiSwapchain, D3D11_VIEWPORT* apViewport, ID3D11DeviceContext* aiContext)
{
	if (*apiRenderTargetView) {
		(*apiRenderTargetView)->Release();
		*apiRenderTargetView = NULL;
	}
	if (*apiDepthStencilView) {
		(*apiDepthStencilView)->Release();
		*apiDepthStencilView = NULL;
	}
	{
		if (*apiSwapchain) {
			(*apiSwapchain)->Release();
			*apiSwapchain = NULL;
		}
		DXGI_SWAP_CHAIN_DESC m_SwapchainDesc;
		memset(&m_SwapchainDesc, 0, sizeof(DXGI_SWAP_CHAIN_DESC));
		m_SwapchainDesc.BufferCount = 1;
		m_SwapchainDesc.BufferDesc.Width = m_Width;
		m_SwapchainDesc.BufferDesc.Height = m_Height;
		m_SwapchainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		m_SwapchainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		m_SwapchainDesc.OutputWindow = ahWindow;
		m_SwapchainDesc.SampleDesc.Count = 1;
		m_SwapchainDesc.Windowed = TRUE;
		if (FAILED(aiFactory->CreateSwapChain(aiGraphicsDevice, &m_SwapchainDesc, apiSwapchain))) {
			SC_SMART_CHECK(false, "Failed to create the swapchain during resize");
			return false;
		}
	}
	{
		ID3D11Texture2D* i_Backbuffer = NULL;
		if (FAILED((*apiSwapchain)->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&i_Backbuffer))) {
			SC_SMART_CHECK(false, "Failed to get the swapchain backbuffer during resize");
			return false;
		}
		HRESULT m_Result = aiGraphicsDevice->CreateRenderTargetView(i_Backbuffer, NULL, apiRenderTargetView);
		i_Backbuffer->Release();
		if (FAILED(m_Result)) {
			SC_SMART_CHECK(false, "Failed to create the render target view during resize");
			return false;
		}
	}
	{
		D3D11_TEXTURE2D_DESC m_DepthTextureDesc;
		memset(&m_DepthTextureDesc, 0, sizeof(m_DepthTextureDesc));
		m_DepthTextureDesc.Width = m_Width;
		m_DepthTextureDesc.Height = m_Height;
		m_DepthTextureDesc.MipLevels = 1;
		m_DepthTextureDesc.ArraySize = 1;
		m_DepthTextureDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		m_DepthTextureDesc.SampleDesc.Count = 1;
		m_DepthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
		ID3D11Texture2D* i_DepthTexture = NULL;
		if (FAILED(aiGraphicsDevice->CreateTexture2D(&m_DepthTextureDesc, NULL, &i_DepthTexture))) {
			SC_SMART_CHECK(false, "Failed to create the depth texture during resize");
			return false;
		}
		HRESULT m_Result = aiGraphicsDevice->CreateDepthStencilView(i_DepthTexture, NULL, apiDepthStencilView);
		i_DepthTexture->Release();
		if (FAILED(m_Result)) {
			SC_SMART_CHECK(false, "Failed to create the depth stencil view during resize");
			return false;
		}
	}
	{
		// note that topleft + depth stuff is already set, so we just need to do the width and the height
		apViewport->Width = static_cast<float32>(m_Width);
		apViewport->Height = static_cast<float32>(m_Height);
	}
	return true;
}
void scythe::D3D11GraphicsDevice::BindDeviceDefaults(ID3D11DeviceContext* aiContext)
{
	aiContext->OMSetRenderTargets(1, &i_MasterRtv, i_DepthStencilView);
	aiContext->RSSetState(i_RasterizerState);
	aiContext->RSSetViewports(1, &m_Viewport);
	aiContext->OMSetBlendState(i_TransparencyBlendState, NULL, 0xFFFFFFFF);
	aiContext->OMSetDepthStencilState(i_DepthStencilStateEnabled, 0);
}
void* scythe::D3D11GraphicsDevice::GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET aType) {
	switch (aType) {
	case ::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE:
		return i_Device;
	case ::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_MASTER_RTV:
		return i_MasterRtv;
	case ::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_DEPTH_STENCIL_VIEW:
		return i_DepthStencilView;
	}
	return NULL;
}
void scythe::D3D11GraphicsDevice::SetDepth(bool aEnabled)
{
	D3D11Context m_Context = GetContext();
	m_DepthEnabled = aEnabled;
	m_Context.i_Context->OMSetDepthStencilState(m_DepthEnabled ? i_DepthStencilStateEnabled : i_DepthStencilStateDisabled, 0);
}
void scythe::D3D11GraphicsDevice::Reset()
{
	D3D11Context m_Context = GetContext();
	m_Context.i_Context->ClearState();
	m_DepthEnabled = true;
	BindDeviceDefaults(m_Context.i_Context);
}
void scythe::D3D11GraphicsDevice::BeginFrame()
{
	D3D11Context m_Context = GetContext();
	RECT m_WindowRect;
	if (!GetClientRect(h_Window, &m_WindowRect)) {
		SC_SMART_CHECK(false, "Failed to get the client rect");
		return;
	}
	bool m_WindowReportedSizeChange = p_Window->HasSizeChanged();
	if (m_WindowReportedSizeChange || memcmp(&m_WindowRect, &m_OldRect, sizeof(RECT)) != 0) {
		uint32 m_Width = (uint32)(m_WindowRect.right - m_WindowRect.left);
		uint32 m_Height = (uint32)(m_WindowRect.bottom - m_WindowRect.top);
		if (m_Width && m_Height && memcmp(&m_WindowRect, &m_OldRect, sizeof(RECT)) != 0) {
			if (!OnWindowResize(h_Window, m_Width, m_Height, i_DxgiFactory, i_Device, &i_MasterRtv, &i_DepthStencilView, &i_DxgiSwapchain, &m_Viewport, m_Context.i_Context)) {
				return;
			}
			m_OldRect = m_WindowRect;
		}
	}
	BindDeviceDefaults(m_Context.i_Context);
	m_Context.i_Context->ClearRenderTargetView(i_MasterRtv, &m_ClearColor.x);
	m_Context.i_Context->ClearDepthStencilView(i_DepthStencilView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
#ifdef SC_ALLOW_IMGUI
	ImGui::SetCurrentContext(p_Window->GetImGuiContext());
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplSDL3_NewFrame();
	ImGui::NewFrame();
	m_ImGuiFrameStarted = true;
#endif // SC_ALLOW_IMGUI
}
void scythe::D3D11GraphicsDevice::EndFrame()
{
#ifdef SC_ALLOW_IMGUI
	if (m_ImGuiFrameStarted) {
		ImGui::SetCurrentContext(p_Window->GetImGuiContext());
		ImGui::Render();
		m_ImGuiFrameStarted = false;
		D3D11Context m_Context = GetContext();
		m_Context.i_Context->OMSetRenderTargets(1, &i_MasterRtv, NULL);
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}
#endif // SC_ALLOW_IMGUI
	SC_WIN32_SMART_CHECK(i_DxgiSwapchain->Present(0, 0), "Failed to present to the window");
}
void scythe::D3D11GraphicsDevice::Dismiss()
{
#ifdef SC_ALLOW_IMGUI
	if (m_ImGuiInitialized) {
		ImGui::SetCurrentContext(p_Window->GetImGuiContext());
		if (m_ImGuiFrameStarted) {
			ImGui::EndFrame();
			m_ImGuiFrameStarted = false;
		}
		ImGui_ImplDX11_Shutdown();
		m_ImGuiInitialized = false;
	}
#endif // SC_ALLOW_IMGUI
	SC_WIN32_RELEASE(i_MasterRtv);
	SC_WIN32_RELEASE(i_DepthStencilView);
	SC_WIN32_RELEASE(i_DepthStencilStateEnabled);
	SC_WIN32_RELEASE(i_DepthStencilStateDisabled);
	SC_WIN32_RELEASE(i_RasterizerState);
	SC_WIN32_RELEASE(i_TransparencyBlendState);
	SC_WIN32_RELEASE(i_DxgiSwapchain);
	SC_WIN32_RELEASE(i_DxgiFactory);
	SC_WIN32_RELEASE(i_DxgiAdapter);
	SC_WIN32_RELEASE(i_DxgiDevice);
	SC_WIN32_RELEASE(i_Context);
	SC_WIN32_RELEASE(i_Device);
	if (h_D3D11) {
		FreeLibrary(h_D3D11);
		h_D3D11 = NULL;
	}
	delete this;
}
#endif // SC_ALLOW_D3D11