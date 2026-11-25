#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"

// FUNCTION: 0x00562640
bool GraphicsStructures::SplatObjectVertexPool::Unlock()
{
    if (unk30 != 0) {
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
        dev->UnlockBuffer((void*)unk24);
        unk30 = 0;
        return true;
    }
    return false;
}
