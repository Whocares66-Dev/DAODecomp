#include "PCH/GraphicsPCH.h"
#include "Graphics/GraphicsDriverManager.h"

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
unsigned int Graphics::GraphicsDriverManager::GetVideoMemoryMiB()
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
