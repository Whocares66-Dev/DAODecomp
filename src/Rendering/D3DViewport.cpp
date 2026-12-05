// The original translation unit of the object 0x0086FE10..0x0086FED0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DViewport.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "General/Token.h"
#include "SmartData/TokenManager.h"

// From src/Rendering/0x0086FE10_D3DDriver_D3DViewport_Apply.cpp
// FUNCTION: 0x0086FE10
void D3DDriver::D3DViewport::Apply()
{
    D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
    D3DGraphicsDriver *w = (D3DGraphicsDriver *)drv->GetWrappedDriver();
    w->device->SetViewport((const D3DVIEWPORT9 *)&left);
}

// From src/Rendering/0x0086FE50_D3DDriver_D3DViewport_Set.cpp
// FUNCTION: 0x0086FE50
void D3DDriver::D3DViewport::Set(int x, int y, int width, int height, float minZ, float maxZ)
{
    minDepth = minZ;
    left = x;
    maxDepth = maxZ;
    top = y;
    this->width = width;
    this->height = height;
}

// From src/Rendering/0x0086FE80_D3DDriver_D3DViewport_D3DViewport.cpp
// FUNCTION: 0x0086FE80
D3DDriver::D3DViewport::D3DViewport()
{
    left = 0;
    top = 0;
    width = 0;
    height = 0;
    minDepth = 0;
    maxDepth = 0;
}

Graphics::IViewport::~IViewport()
{
}

// folded in the exe with Stub::GetDword_0x8 (0x007B51E0)
int D3DDriver::D3DViewport::GetTop()
{
    return top;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
int D3DDriver::D3DViewport::GetLeft()
{
    return left;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
int D3DDriver::D3DViewport::GetWidth()
{
    return width;
}

// folded in the exe with GMatrix2D::GetY (0x00977C30)
float D3DDriver::D3DViewport::GetY()
{
    return minDepth.f;
}

// folded in the exe with Graphics::MaterialArtFloat::GetMax (0x0050F1E0)
float D3DDriver::D3DViewport::GetMax()
{
    return maxDepth.f;
}

// From src/Core/0x0086FEA0_General_Token_Token.cpp
// FUNCTION: 0x0086FEA0 General::Token::~Token

// Force emission of the inline destructor for the per-file byte verifier.
// Disabling inlining here also emits the scalar deleting destructor/vftable.
#pragma inline_depth(0)

void dao_emit_Token_destructor(General::Token *token);

#pragma inline_depth()
