#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Stub.h"

// FUNCTION: 0x0055A400
void GraphicsStructures::ObjectNodeMesh::UnlockIndexBuffer()
{
    unsigned index = *(unsigned*)((char*)blueprint + 0x154);
    int v = *(int*)((char*)((Stub*)((ObjectBlueprint*)((Stub*)owner->slot43())->GetDword_0x0())->GetMesh(index))->GetDword_0x0() + 0x30);
    D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
    m->GetCurrentDriver()->UnlockBuffer((void*)v);
}
