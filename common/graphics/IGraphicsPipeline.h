// BismIllahIRRahmaanIRRaheem
/* graphics pipeline vclass decl */

#ifndef SC_COREGFXPIPELINE_H
#define SC_COREGFXPIPELINE_H
#include <graphics/IGraphicsDevice.h>

namespace scythe {
	struct IGraphicsPipeline {
		virtual bool Create(IGraphicsDevice* aiRegistoire) = 0;
		virtual void Update() = 0;
		virtual void Dismiss() = 0;
	};
	void CreateAlbedoGraphicsPipeline(IGraphicsPipeline*& oiPipeline, IGraphicsDevice* aiRegistoire);
	void CreatePhongGraphicsPipeline(IGraphicsPipeline*& oiPipeline, IGraphicsDevice* aiRegistoire);
}

#endif // !SC_COREGFXPIPELINE_H