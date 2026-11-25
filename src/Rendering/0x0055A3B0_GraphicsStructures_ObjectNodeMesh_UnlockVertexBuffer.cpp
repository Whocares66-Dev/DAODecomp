// Candidate for 0x0055A3B0 GraphicsStructures::ObjectNodeMesh::UnlockVertexBuffer.

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Stub.h"

// FUNCTION: 0x0055A3B0
void GraphicsStructures::ObjectNodeMesh::UnlockVertexBuffer()
{
    unsigned index = *(unsigned*)((char*)blueprint + 0x154);
    void* buf = *(void**)((char*)((Stub*)((ObjectBlueprint*)((Stub*)owner->slot43())->GetDword_0x0())->GetMesh(index))->GetDword_0x0() + 0x2c);
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
    dev->UnlockBuffer(buf);
}
