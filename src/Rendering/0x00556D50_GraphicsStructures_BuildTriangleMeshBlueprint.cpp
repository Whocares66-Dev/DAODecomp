#include "Multithreading/SynchSafePointerListBase.h"
#include "dao_vc8_intrin.h"
#include <malloc.h>
#include <new>
#include <string.h>
#include "ECBase/ECString.h"
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/VertexElement.h"

template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);
template<> void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::push_back(const Multithreading::SynchSafePointer<GraphicsStructures::Mesh>&);

extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;

namespace GraphicsStructures {

const wchar_t* __cdecl GetPrimitiveMaterial(bool, bool, bool);

unsigned int __fastcall PackColorARGB(const Math::Vector4f* colour);

// FUNCTION: 0x00556D50
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildTriangleMeshBlueprint(
    const Vector3f* lineVerts, unsigned int lineVertCount,
    const Vector3f* triVerts, int triVertCount,
    const Math::Vector4f* triColor, const Math::Vector4f* lineColor)
{
    struct Vertex { Vector3 pos; unsigned int color; };
    unsigned int triCount = (unsigned int)triVertCount / 3;
    unsigned int vbSize = (lineVertCount + triVertCount) * sizeof(Vertex);
    Vertex* verts = (Vertex*)_alloca(vbSize);
    if (verts == 0) {
        return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
    }

    for (int i = 0; i < triVertCount; ++i) {
        memcpy(&verts[i].pos, &triVerts[i].x, sizeof(Vector3));
        verts[i].color = PackColorARGB(triColor);
    }

    for (unsigned int i = 0; i < lineVertCount; ++i) {
        memcpy(&verts[triVertCount + i].pos, &lineVerts[i].x, sizeof(Vector3));
        verts[triVertCount + i].color = PackColorARGB(lineColor);
    }

    unsigned int ibSize = (triCount * 3 + lineVertCount + 1) * 4;
    unsigned int* indices = (unsigned int*)_alloca(ibSize);
    if (indices == 0) {
        return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
    }

    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh((int)g_primitiveGraphicsDriver));
    mesh.Get()->unk34 = 1;

    for (int i = 0; i < triVertCount; ++i) {
        indices[i] = i;
    }
    for (unsigned int i = 0; i < lineVertCount; ++i) {
        indices[triCount * 3 + i] = triVertCount + i;
    }
    indices[triCount * 3 + lineVertCount] = triVertCount;

    mesh.Get()->deviceBuffer0 = reinterpret_cast<Graphics::RenderStream*>(
        g_primitiveGraphicsDriver->CreateVertexStream(verts, vbSize, 2, 1, false, false));
    mesh.Get()->deviceBuffer1 = reinterpret_cast<Graphics::RenderStream*>(
        g_primitiveGraphicsDriver->CreateIndexStream(indices, ibSize, 2, 1));
    mesh.Get()->name = "Primitive";
    mesh.Get()->unk24 = 1;
    mesh.Get()->ownsDeviceBuffers = (int)g_primitiveGraphicsDriver;

    MeshChunk* fillChunk = new MeshChunk;
    fillChunk->name = mesh.Get()->name + L"Fill";
    fillChunk->vertexSize = 16;
    fillChunk->unk28 = triCount;
    fillChunk->indexCount = triCount * 3;
    fillChunk->unk30 = 0;
    fillChunk->indexFormat = 1;
    fillChunk->unk40 = 0;
    fillChunk->unk44 = 0;
    fillChunk->unk50 = 0;
    fillChunk->vertexCount = triVertCount;
    fillChunk->vertexElements = new VertexElement[3];
    fillChunk->vertexElements[0].stream = 0;
    fillChunk->vertexElements[0].unk4 = 0;
    fillChunk->vertexElements[0].unk8 = 2;
    fillChunk->vertexElements[0].usage = 0;
    fillChunk->vertexElements[0].usageIndex = 0;
    fillChunk->vertexElements[0].unk14 = 0;
    fillChunk->vertexElements[1].stream = 0;
    fillChunk->vertexElements[1].unk4 = 12;
    fillChunk->vertexElements[1].unk8 = 4;
    fillChunk->vertexElements[1].usage = 10;
    fillChunk->vertexElements[1].usageIndex = 0;
    fillChunk->vertexElements[1].unk14 = 0;
    fillChunk->vertexElements[2].stream = -1;
    mesh.Get()->chunks.push_back(fillChunk);

    MeshChunk* lineChunk = new MeshChunk;
    lineChunk->name = mesh.Get()->name + L"Line";
    lineChunk->vertexSize = 16;
    lineChunk->unk28 = lineVertCount;
    lineChunk->indexCount = lineVertCount;
    lineChunk->unk30 = 4;
    lineChunk->indexFormat = 1;
    lineChunk->unk40 = 0;
    lineChunk->unk44 = 0;
    lineChunk->unk50 = triCount * 3;
    lineChunk->vertexCount = triVertCount * 2;
    lineChunk->vertexElements = new VertexElement[3];
    lineChunk->vertexElements[0].stream = 0;
    lineChunk->vertexElements[0].unk4 = 0;
    lineChunk->vertexElements[0].unk8 = 2;
    lineChunk->vertexElements[0].usage = 0;
    lineChunk->vertexElements[0].usageIndex = 0;
    lineChunk->vertexElements[0].unk14 = 0;
    lineChunk->vertexElements[1].stream = 0;
    lineChunk->vertexElements[1].unk4 = 12;
    lineChunk->vertexElements[1].unk8 = 4;
    lineChunk->vertexElements[1].usage = 10;
    lineChunk->vertexElements[1].usageIndex = 0;
    lineChunk->vertexElements[1].unk14 = 0;
    lineChunk->vertexElements[2].stream = -1;
    mesh.Get()->chunks.push_back(lineChunk);

    Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint);

    ObjectNodeMeshBlueprint* fillNode = new ObjectNodeMeshBlueprint;
    fillNode->name = mesh.Get()->name + L"Fill";
    fillNode->name2 = mesh.Get()->name + L"Fill";
    fillNode->boundingShape = fillChunk;
    fillNode->vertexCount = triVertCount;
    const wchar_t* mat = GetPrimitiveMaterial(false, false, false);
    fillNode->name158.Assign(mat);

    ObjectNodeMeshBlueprint* lineNode = new ObjectNodeMeshBlueprint;
    lineNode->name = mesh.Get()->name + L"Line";
    lineNode->name2 = mesh.Get()->name + L"Line";
    lineNode->boundingShape = lineChunk;
    lineNode->vertexCount = triVertCount;
    lineNode->name158.Assign(mat);
    lineNode->children.push_back(fillNode);

    result.Get()->name = mesh.Get()->name;
    const ECBase::ECString& meshName = mesh.Get()->name;
    ECBase::ECDynArray<ECBase::ECString>& names = result.Get()->meshNames;
    names.push_back(meshName);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> >* meshes = &result.Get()->meshes;
    meshes->push_back(mesh);
    result.Get()->rootNodeBlueprint = lineNode;
    result.Get()->readerWord = reinterpret_cast<unsigned int>(g_primitiveGraphicsDriver);
    result.Get()->unk6C = 1;
    return result;
}
}
