#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/ObjectNodeCloth.h"

// The mesh data handed in (the header forward-declares it globally; its fields are read at the offsets below).
class MeshBuffers {
public:
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
};

// FUNCTION: 0x00563D60
bool GraphicsStructures::ObjectNodeCloth::CreateRenderBuffers(MeshBuffers* meshData)
{
    ReleaseRenderBuffers();
    if (meshData->f00 != 0 && meshData->f04 != 0 && meshData->f18 != 0 && vertexStride != 0) {
        vertexBuffer = 0;
        indexBuffer = 0;
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
        vertexBuffer = dev->CreateVertexStream(0, meshData->f10 * vertexStride, 3, 1, 0, 0);
        indexBuffer = dev->CreateIndexStream(0, meshData->f20 * 4, 3, 1);
        if (indexBuffer != 0 && vertexBuffer != 0) {
            return true;
        }
        ReleaseRenderBuffers();
    }
    return false;
}
