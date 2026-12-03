// The original translation unit of the object 0x0041D430..0x0041D440 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define GRAPHICS_DRIVER_OUT_OF_LINE_DESTRUCTOR
#include "Graphics/GraphicsDriver.h"
#undef GRAPHICS_DRIVER_OUT_OF_LINE_DESTRUCTOR
#include "Graphics/SwapChain.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture2D.h"
#include "Graphics/LockedRect.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DViewport.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/FontGlyphBatch.h"
#include <math.h>
#include <string.h>

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x0041D430
void Graphics::GraphicsDriver::GetClearColor(float *r, float *g, float *b, float *a)
{
}
