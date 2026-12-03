// The original translation unit of the object 0x00868140..0x008681B0 (tools/tu_map.py), functions in exe order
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

// FUNCTION: 0x00868140
Graphics::GraphicsDriver::~GraphicsDriver()
{
}

// FUNCTION: 0x00868150
bool Graphics::GraphicsDriver::LoadMeshFromXFile(int, int, int, int, int, int, int)
{
    return false;
}

// From src/Rendering/0x00868180_Graphics_SwapChain_SwapChain.cpp
// FUNCTION: 0x00868180
Graphics::SwapChain::~SwapChain()
{
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Graphics::GraphicsDriver::ResetDevice()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool Graphics::GraphicsDriver::SetDisplayMode(int *,int *,bool)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Graphics::GraphicsDriver::ToggleFullscreen()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
Graphics::GraphicsDriver * Graphics::GraphicsDriver::GetWrappedDriver()
{
    return this;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int Graphics::GraphicsDriver::GetMaxAnisotropy()
{
    return 1;
}
