// BismIllahIRRahmaanIRRaheem
/* IGraphicsDevice vclass decl */

#ifndef SC_IGRAPHICSDEVICE_H
#define SC_IGRAPHICSDEVICE_H
#include <graphics/graphicsCore.h>
#include <core/window.h>
namespace scythe {
	struct IGraphicsDevice {
		virtual void BeginFrame() = 0;
		virtual void EndFrame() = 0;
		virtual void Dismiss() = 0;
	};
	void CreateGraphicsDevice(IGraphicsDevice*& oiGraphicsDevice, scythe::Window* apWindow);
}
#endif // !SC_IGRAPHICSDEVICE_H
