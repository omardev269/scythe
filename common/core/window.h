// BismIllahIRRahmaanIRRaheem
/* window class decl */

#ifndef SC_WINDOW_H
#define SC_WINDOW_H
#include <core/core.h>
namespace scythe {
	class Window {
		void* p_Package;
	public:
		bool Create(const char* aTitle, uint32 aWidth, uint32 aHeight);
		void BeginFrame();
		void EndFrame();
		bool ShouldClose();
		bool HasSizeChanged();
		void* GetNativeWindow();
		void Dismiss();
	};
}
#endif // !SC_WINDOW_H