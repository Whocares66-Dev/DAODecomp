#include "PCH/GraphicsPCH.h"
#include "Graphics/GraphicsDriverManager.h"

// From
// src/Rendering/0x00866BC0_Graphics_GraphicsDriverManager_GraphicsDriverManager.cpp
namespace Graphics
{
// FUNCTION: 0x00866BC0
inline __declspec(noinline) GraphicsDriverManager::~GraphicsDriverManager()
{
}

void EmitGraphicsDriverManagerDestructor(GraphicsDriverManager *p)
{
    p->GraphicsDriverManager::~GraphicsDriverManager();
}

} // namespace Graphics

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
unsigned int Graphics::GraphicsDriverManager::vf24()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::GraphicsDriverManager::Shutdown()
{
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
Graphics::ExternalDeviceCaps *Graphics::GraphicsDriverManager::BuildExternalDeviceCaps()
{
    return &caps;
}
