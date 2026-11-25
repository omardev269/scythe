// BismIllahIRRahmaanIRRaheem
/* IDevice vclass decl */

#ifndef SC_IDEVICE_H
#define SC_IDEVICE_H
#include <graphics/graphicsCore.h>
#include <core/window.h>
namespace scythe {
	struct IDevice {
		virtual void BeginFrame() = 0;
		virtual void EndFrame() = 0;
		virtual void Dismiss() = 0;
	};
	void CreateDevice(IDevice*& oiDevice, scythe::Window* apWindow);
}
#endif // !SC_IDEVICE_H