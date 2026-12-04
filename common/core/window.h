// BismIllahIRRahmaanIRRaheem
/* window class decl */

#ifndef SC_WINDOW_H
#define SC_WINDOW_H
#include <graphics/graphicsCore.h>
#ifdef SC_ALLOW_IMGUI
struct ImGuiContext;
#endif // SC_ALLOW_IMGUI
namespace scythe {
	enum class Key {
		Escape,
		LeftControl,
		W,
		S,
		A,
		D,
		Space,
		LeftShift
	};
	class Window {
		void* p_Package;
	public:
		bool Create(const char* aTitle, uint32 aWidth, uint32 aHeight);
		void BeginFrame();
		void EndFrame();
		bool ShouldClose();
		bool HasSizeChanged();
		bool GetKey(Key aKey);
		void GetMouseDelta(float2& oDelta);
		bool ConcentrateMouse(bool aConcentrate);
		bool GetSize(uint2& oSize);
	#ifdef SC_ALLOW_IMGUI
		ImGuiContext* GetImGuiContext();
	#endif // SC_ALLOW_IMGUI
		void* GetNativeWindow();
		void Dismiss();
	};
}
#endif // !SC_WINDOW_H