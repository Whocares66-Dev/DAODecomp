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
inline Graphics::GraphicsDriver::~GraphicsDriver()
{
}

// FUNCTION: 0x00868150
bool Graphics::GraphicsDriver::LoadMeshFromXFile(int, int, int, int, int, int, int)
{
    return false;
}

// From src/Rendering/0x00868180_Graphics_SwapChain_SwapChain.cpp
// FUNCTION: 0x00868180
inline Graphics::SwapChain::~SwapChain()
{
}

#pragma inline_depth(0)
void EmitGraphicsDriverDestructors(Graphics::GraphicsDriver *driver, Graphics::SwapChain *swapChain)
{
    driver->Graphics::GraphicsDriver::~GraphicsDriver();
    swapChain->Graphics::SwapChain::~SwapChain();
}
#pragma inline_depth()

// the exe folds this body with vfunction72 (0x0053A870)
int Graphics::GraphicsDriver::vfunction70(
    void *object, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    typedef int(__thiscall * ObjectOperation)(
        void *, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &);
    ObjectOperation *operations = *static_cast<ObjectOperation **>(object);
    return operations[2](object, name);
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
void *Graphics::GraphicsDriver::GetDevice()
{
    return 0;
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
void *Graphics::GraphicsDriver::GetUmbraRenderer()
{
    return 0;
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void Graphics::GraphicsDriver::DestroyUmbraRenderer(void *)
{
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void Graphics::GraphicsDriver::SetMaxAnisotropy(int)
{
}

// the exe folds this trivial body with bytes c20c00cccccc (0x0048D0A0)
void Graphics::GraphicsDriver::SetGammaRamp(int const *, int const *, int const *)
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::FlushUmbraLines()
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::vfunction8()
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::vfunction9()
{
}

// the exe folds this trivial body with bytes b001c3cccccc (0x004137C0)
bool Graphics::GraphicsDriver::ResetDevice()
{
    return 1;
}

// the exe folds this trivial body with bytes 32c0c20c00cc (0x004137D0)
bool Graphics::GraphicsDriver::SetDisplayMode(int *, int *, bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool Graphics::GraphicsDriver::ToggleFullscreen()
{
    return 0;
}

// the exe folds this trivial body with bytes 8bc1c3cccccc (0x0079AF30)
Graphics::GraphicsDriver *Graphics::GraphicsDriver::GetWrappedDriver()
{
    return this;
}

// the exe folds this trivial body with bytes b801000000c3 (0x0079B310)
int Graphics::GraphicsDriver::GetMaxAnisotropy()
{
    return 1;
}

// the exe folds this trivial body with GFxSpriteDef::GetWidth (0x0096BDE0)
float Graphics::GraphicsDriver::GetAspectCorrection()
{
    return 1.0f;
}
