#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace Renderer {
void ReleaseDriverManagerObject();
}

// FUNCTION: 0x004593C0
void Renderer::ReleaseDriverManagerObject()
{
    D3DDriver::D3DGraphicsDriverManager::Get()->DestroyDriver();
}
