// BismIllahIRRahmaanIRRaheem
/* SDL3 window class implementation */

#include <core/window.h>
#include <SDL3/SDL.h>
#include <core/corertdebug.h>
#include <core/threading.h>
#ifdef SC_ALLOW_IMGUI
#include <imgui.h>
#include <backends/imgui_impl_sdl3.h>
#endif // SC_ALLOW_IMGUI

struct InternalWindowPackage {
	SC_MUTEX h_Mutex; /* locked by every write to the package, never by reads */
#ifdef SC_WINDOWS
	void* p_NativeWindowsWindow;
#endif // SC_WINDOWS
	SDL_Window* p_SdlWindow;
	bool m_ShouldClose;
	bool m_SizeChanged;
#ifdef SC_ALLOW_IMGUI
	ImGuiContext* p_ImGuiContext;
#endif // SC_ALLOW_IMGUI
};

bool scythe::Window::Create(const char* aTitle, uint32 aWidth, uint32 aHeight)
{
	
	p_Package = sc_alloc(sizeof(InternalWindowPackage));
	if (!p_Package) {
		SC_LOG("Window package allocation failed");
		return false;
	}
	
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	SC_MUTEX_CREATE(&p_Iwp->h_Mutex);
	SC_WRITE_LOCK(p_Iwp->h_Mutex);
	p_Iwp->m_ShouldClose = false;
	p_Iwp->m_SizeChanged = false;
#ifdef SC_ALLOW_IMGUI
	p_Iwp->p_ImGuiContext = NULL;
#endif // SC_ALLOW_IMGUI
	p_Iwp->p_SdlWindow = SDL_CreateWindow(aTitle, aWidth, aHeight, SDL_WINDOW_RESIZABLE);
	if (!p_Iwp->p_SdlWindow) {
		SC_LOG("Window creation failed");
		SC_LOG(SDL_GetError());
		return false;
	}
#ifdef SC_ALLOW_IMGUI
	p_Iwp->p_ImGuiContext = ImGui::CreateContext();
	if (!p_Iwp->p_ImGuiContext) {
		SC_LOG("ImGui context creation failed");
		return false;
	}
	ImGui::SetCurrentContext(p_Iwp->p_ImGuiContext);
	if (!ImGui_ImplSDL3_InitForD3D(p_Iwp->p_SdlWindow)) {
		SC_LOG("ImGui SDL3 backend initialization failed");
		ImGui::DestroyContext(p_Iwp->p_ImGuiContext);
		p_Iwp->p_ImGuiContext = NULL;
		return false;
	}
#endif // SC_ALLOW_IMGUI
#ifdef SC_WINDOWS
	p_Iwp->p_NativeWindowsWindow = SDL_GetPointerProperty(SDL_GetWindowProperties(p_Iwp->p_SdlWindow), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#else
	p_Iwp->p_NativeWindowsWindow = NULL;
#endif // SC_WINDOWS
	return true;
}

void scythe::Window::BeginFrame()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	{
		SC_WRITE_LOCK(p_Iwp->h_Mutex);
		p_Iwp->m_ShouldClose = false;
		p_Iwp->m_SizeChanged = false;
	}
	SDL_Event m_Event;
	while (SDL_PollEvent(&m_Event)) {
#ifdef SC_ALLOW_IMGUI
		ImGui::SetCurrentContext(p_Iwp->p_ImGuiContext);
		ImGui_ImplSDL3_ProcessEvent(&m_Event);
#endif // SC_ALLOW_IMGUI
		if (m_Event.type == SDL_EVENT_QUIT) {
			SC_WRITE_LOCK(p_Iwp->h_Mutex);
			p_Iwp->m_ShouldClose = true;
		}
		else if (m_Event.type == SDL_EVENT_WINDOW_RESIZED) {
			int32 m_Width;
			int32 m_Height;
			SDL_GetWindowSizeInPixels(p_Iwp->p_SdlWindow, &m_Width, &m_Height);
			if (m_Width != 0 && m_Height != 0) { /* sometimes (0,0) means minimized, so in this case the size technically didn't change */
				SC_WRITE_LOCK(p_Iwp->h_Mutex);
				p_Iwp->m_SizeChanged = true;
			}
		}
	}
}

void scythe::Window::EndFrame()
{
}

bool scythe::Window::ShouldClose()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp->m_ShouldClose;
}

#ifdef SC_ALLOW_IMGUI
ImGuiContext* scythe::Window::GetImGuiContext()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp ? p_Iwp->p_ImGuiContext : NULL;
}
#endif // SC_ALLOW_IMGUI

bool scythe::Window::HasSizeChanged()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp->m_SizeChanged;
}

bool scythe::Window::GetKey(Key aKey)
{
	SDL_Scancode m_Scancode = SDL_SCANCODE_UNKNOWN;
	switch (aKey) {
	case Key::Escape: m_Scancode = SDL_SCANCODE_ESCAPE; break;
	case Key::LeftControl: m_Scancode = SDL_SCANCODE_LCTRL; break;
	case Key::W: m_Scancode = SDL_SCANCODE_W; break;
	case Key::S: m_Scancode = SDL_SCANCODE_S; break;
	case Key::A: m_Scancode = SDL_SCANCODE_A; break;
	case Key::D: m_Scancode = SDL_SCANCODE_D; break;
	case Key::Space: m_Scancode = SDL_SCANCODE_SPACE; break;
	case Key::LeftShift: m_Scancode = SDL_SCANCODE_LSHIFT; break;
	}
	const bool* p_KeyState = SDL_GetKeyboardState(NULL);
	return p_KeyState && p_KeyState[m_Scancode];
}

void scythe::Window::GetMouseDelta(float2& oDelta)
{
	float m_X, m_Y;
	SDL_GetRelativeMouseState(&m_X, &m_Y);
	oDelta = { m_X, m_Y };
}

bool scythe::Window::ConcentrateMouse(bool aConcentrate)
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	if (!p_Iwp || !p_Iwp->p_SdlWindow) {
		SC_LOG("Cannot change mouse capture without a valid window");
		return false;
	}
	if (!SDL_SetWindowRelativeMouseMode(p_Iwp->p_SdlWindow, aConcentrate)) {
		SC_LOG(SDL_GetError());
		return false;
	}
	return true;
}

bool scythe::Window::GetSize(uint2& oSize)
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	int m_Width, m_Height;
	if (!p_Iwp || !p_Iwp->p_SdlWindow || !SDL_GetWindowSizeInPixels(p_Iwp->p_SdlWindow, &m_Width, &m_Height)) {
		SC_LOG(SDL_GetError());
		return false;
	}
	oSize = { static_cast<uint32>(m_Width), static_cast<uint32>(m_Height) };
	return true;
}

void* scythe::Window::GetNativeWindow()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp->p_NativeWindowsWindow;
}

void scythe::Window::Dismiss()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	if (p_Iwp) {
		{
			SC_WRITE_LOCK(p_Iwp->h_Mutex);
#ifdef SC_ALLOW_IMGUI
			if (p_Iwp->p_ImGuiContext) {
				ImGui::SetCurrentContext(p_Iwp->p_ImGuiContext);
				ImGui_ImplSDL3_Shutdown();
				ImGui::DestroyContext(p_Iwp->p_ImGuiContext);
				p_Iwp->p_ImGuiContext = NULL;
			}
#endif // SC_ALLOW_IMGUI
			if (p_Iwp->p_SdlWindow) {
				SDL_DestroyWindow(p_Iwp->p_SdlWindow);
				p_Iwp->p_SdlWindow = NULL;
			}
		}
		SC_MUTEX_DESTROY(&p_Iwp->h_Mutex);
		sc_free(p_Iwp);
		p_Package = NULL;
	}
	sc_free(this);
}
