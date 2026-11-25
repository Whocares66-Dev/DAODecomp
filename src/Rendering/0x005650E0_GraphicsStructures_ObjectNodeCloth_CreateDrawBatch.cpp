#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include <vector>
// Candidate for 0x005650E0 GraphicsStructures::ObjectNodeCloth::CreateDrawBatch.

#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
struct MeshBuffers {
    int pad0[2];
    int unk8;
    int pad1;
    int unk10;
};

template<> std::vector<Math::Float4>::vector(size_type);
template<> void std::vector<Math::Float4>::push_back(const Math::Float4&);
template<> __declspec(nothrow) void std::vector<Math::Float4>::_Tidy();

// FUNCTION: 0x005650E0
bool GraphicsStructures::ObjectNodeCloth::CreateDrawBatch(MeshBuffers* meshData)
{
    reinterpret_cast<ObjectNode*>(this)->ReleaseDrawBatch();
    if (meshData != 0 && vertexBuffer != 0 && indexBuffer != 0) {
        void* vb = vertexBuffer;
        struct { void* buffer; int offset; int unused; int stride; } elem;
        elem.buffer = vb;
        elem.offset = 0;
        elem.unused = 0;
        elem.stride = meshData->unk8;
        std::vector<Math::Float4> batch(0);
        batch.push_back(reinterpret_cast<const Math::Float4&>(elem));
        Graphics::GraphicsDriver* device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        drawBatch = device->CreateIndexedBatch(indexBuffer, &batch, 0, 0, 0, 0, 0,
                                          vertexDeclaration, meshData->unk10, 0, 1);
        return true;
    }
    return false;
}
