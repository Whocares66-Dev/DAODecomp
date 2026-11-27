#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Stub.h"
#include "GraphicsStructures/IObjectNodeMesh.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"

inline GraphicsStructures::IObjectNodeMesh::~IObjectNodeMesh() {}

extern Eclipse::IGraphicsInternal* g_graphics;


// From src/Rendering/0x00559EB0_GraphicsStructures_ObjectNodeMesh_GetMemoryFootprint.cpp

// From src/Rendering/0x00559EA0_GraphicsStructures_ObjectNodeMesh_GetBoundingSphere.cpp
// FUNCTION: 0x00559EA0
void* GraphicsStructures::ObjectNodeMesh::GetBoundingSphere()
{
    return boundSphere;
}

// FUNCTION: 0x00559EB0
void GraphicsStructures::ObjectNodeMesh::GetMemoryFootprint(int *a, int *b)
{
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x1d0;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa += (int)a;
    *pb += (int)b;
}

// From src/Rendering/0x0055A3B0_GraphicsStructures_ObjectNodeMesh_UnlockVertexBuffer.cpp
// FUNCTION: 0x0055A3B0
void GraphicsStructures::ObjectNodeMesh::UnlockVertexBuffer()
{
    unsigned index = *(unsigned*)((char*)blueprint + 0x154);
    void* buf = *(void**)((char*)((Stub*)((ObjectBlueprint*)((Stub*)owner->slot43())->GetDword_0x0())->GetMesh(index))->GetDword_0x0() + 0x2c);
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
    dev->UnlockBuffer(buf);
}

// From src/Rendering/0x0055A400_GraphicsStructures_ObjectNodeMesh_UnlockIndexBuffer.cpp
// FUNCTION: 0x0055A400
void GraphicsStructures::ObjectNodeMesh::UnlockIndexBuffer()
{
    unsigned index = *(unsigned*)((char*)blueprint + 0x154);
    int v = *(int*)((char*)((Stub*)((ObjectBlueprint*)((Stub*)owner->slot43())->GetDword_0x0())->GetMesh(index))->GetDword_0x0() + 0x30);
    D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
    m->GetCurrentDriver()->UnlockBuffer((void*)v);
}

// From src/Rendering/0x0055B280_GraphicsStructures_ObjectNodeMesh_ObjectNodeMesh.cpp
// FUNCTION: 0x0055B280
GraphicsStructures::ObjectNodeMesh::~ObjectNodeMesh()
{
    if (ptr1B0 != 0) {
        Eclipse::IGraphicsInternal* gfx = g_graphics;
        if (gfx != 0 && EclipseGame::Get() != 0 && EclipseGame::Get()->field25b == 0) {
            gfx->DeferDelete(ptr1B0);
        } else {
            void* p = (void*)ptr1B0;
            ::operator delete(p);
        }
        ptr1B0 = 0;
        word1B4 = 0;
    }
    if (boundSphere != 0) {
        delete boundSphere;
        boundSphere = 0;
    }
    void* ls = lightState1BC;
    if (ls != 0 && ((char*)ls)[0x21c] == 0) {
        GraphicsStructuresManager::Get()->ReleaseLightState(ls);
    }
    lightState1BC = 0;
}
