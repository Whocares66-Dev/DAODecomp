// The original translation unit of the object 0x0086FE10..0x0086FED0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DViewport.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "General/Token.h"
#include "SmartData/TokenManager.h"

// FUNCTION: 0x0086FE10
void D3DDriver::D3DViewport::Apply()
{
    D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
    D3DGraphicsDriver *w = static_cast<D3DGraphicsDriver *>(drv->GetWrappedDriver());
    w->device->SetViewport(&viewport);
}

// FUNCTION: 0x0086FE50
void D3DDriver::D3DViewport::Set(int x, int y, int width, int height, float minZ, float maxZ)
{
    viewport.MinZ = minZ;
    viewport.X = x;
    viewport.MaxZ = maxZ;
    viewport.Y = y;
    viewport.Width = width;
    viewport.Height = height;
}

// FUNCTION: 0x0086FE80
D3DDriver::D3DViewport::D3DViewport()
{
    memset(&viewport, 0, sizeof(viewport));
}

Graphics::IViewport::~IViewport()
{
}

// folded in the exe with Stub::GetDword_0x8 (0x007B51E0)
int D3DDriver::D3DViewport::GetTop()
{
    return viewport.Y;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
int D3DDriver::D3DViewport::GetLeft()
{
    return viewport.X;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
int D3DDriver::D3DViewport::GetWidth()
{
    return viewport.Width;
}

// folded in the exe with GMatrix2D::GetY (0x00977C30)
float D3DDriver::D3DViewport::GetY()
{
    return viewport.MinZ;
}

// folded in the exe with Graphics::MaterialArtFloat::GetMax (0x0050F1E0)
float D3DDriver::D3DViewport::GetMax()
{
    return viewport.MaxZ;
}

// FUNCTION: 0x0086FEA0 General::Token::~Token

// Force emission of the inline destructor for the per-file byte verifier.
// Disabling inlining here also emits the scalar deleting destructor/vftable.
