// the list base first: its holders array of SynchSafePointer<void>*
// instantiates its vector before the unit's other templates; included later,
// the extra temporaries shift this function's scheduling (two instructions
// swap)
#include "Multithreading/SynchSafePointerListBase.h"
#include "Graphics/GraphicsDriver.h"
#include "dao_vc8_intrin.h"
#include <xmmintrin.h>
#include <new>
#include "ECBase/ECString.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "Math/Vector3.h"
#include "GraphicsStructures/PrimitiveMesh.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/VertexElement.h"

// Out of line in the exe (0x0040AB40, 0x00517700). The chunk vector's insert
// (0x004AC010, folded with the other pointer vectors') is instantiated in this
// unit as well, so its body is visible here.
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);
template <>
void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::push_back(
    const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &);

extern int g_declPad0; // HACK(0x00557590): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad1; // HACK(0x00557590): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad2; // HACK(0x00557590): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad3; // HACK(0x00557590): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad4; // HACK(0x00557590): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad5; // HACK(0x00557590): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad6; // HACK(0x00557590): declaration-count pad (dev/hack-matches.tsv)
extern Graphics::GraphicsDriver *g_primitiveGraphicsDriver;
extern bool g_primitiveMaterialNoD, g_primitiveMaterialW;
namespace GraphicsStructures
{
const wchar_t *__cdecl GetPrimitiveMaterial(bool, bool, bool);

// FUNCTION: 0x00557590
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildPrimitiveBlueprint(int type, Vector3 *positions,
                                                                                  float *values, int count,
                                                                                  unsigned short *indices,
                                                                                  int indexCount)
{
    int primitiveCount = 0;
    Math::VectorUA4f *vertices = reinterpret_cast<Math::VectorUA4f *>(new float[count * 4]);
    for (int i = 0; i < count; ++i)
    {
        vertices[i].x = positions[i].x;
        vertices[i].y = positions[i].y;
        vertices[i].z = positions[i].z;
        vertices[i].w = values[i];
    }
    switch (type)
    {
    case 0:
        primitiveCount = indexCount / 3;
        break;
    case 1:
    case 2:
        primitiveCount = indexCount - 2;
        break;
    case 3:
        primitiveCount = indexCount / 2;
        break;
    case 4:
        primitiveCount = indexCount - 1;
        break;
    case 5:
        primitiveCount = indexCount;
        break;
    }
    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh((int)g_primitiveGraphicsDriver));
    mesh.Get()->indexFormat = 0;
    mesh.Get()->deviceBuffer0 =
        (Graphics::RenderStream *)(g_primitiveGraphicsDriver->CreateVertexStream(vertices, count * 16, 2, 1, 0, 0));
    if (indices && indexCount > 0)
        mesh.Get()->deviceBuffer1 = (Graphics::RenderStream *)(g_primitiveGraphicsDriver->CreateIndexStream(
            indices, indexCount * 2, 2, mesh.Get()->indexFormat));
    else
        mesh.Get()->deviceBuffer1 = 0;
    delete[] reinterpret_cast<float *>(vertices);
    mesh.Get()->name.Assign(L"Primitive");
    mesh.Get()->version = 1;
    mesh.Get()->ownsDeviceBuffers = (int)g_primitiveGraphicsDriver;
    mesh.Get()->vertexByteSize = count * 16;
    MeshChunk *chunk = new MeshChunk;
    chunk->name = mesh.Get()->name;
    chunk->vertexSize = 16;
    chunk->storedVertexCount = primitiveCount;
    chunk->indexCount = indexCount;
    chunk->primitiveType = type;
    chunk->indexFormat = 0;
    chunk->baseVertex = 0;
    chunk->vertexByteOffset = 0;
    chunk->startIndex = 0;
    _ReadWriteBarrier();
    chunk->vertexCount = count;
    chunk->vertexElements = new VertexElement[3];
    chunk->vertexElements[0].stream = 0;
    chunk->vertexElements[0].offset = 0;
    chunk->vertexElements[0].type = 2;
    chunk->vertexElements[0].usage = 0;
    chunk->vertexElements[0].usageIndex = 0;
    chunk->vertexElements[0].method = 0;
    chunk->vertexElements[1].stream = 0;
    chunk->vertexElements[1].offset = 12;
    chunk->vertexElements[1].type = 4;
    chunk->vertexElements[1].usage = 10;
    chunk->vertexElements[1].usageIndex = 0;
    chunk->vertexElements[1].method = 0;
    chunk->vertexElements[2].stream = -1;
    mesh.Get()->chunks.push_back(chunk);
    Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint);
    ObjectNodeMeshBlueprint *node = new ObjectNodeMeshBlueprint;
    node->name = mesh.Get()->name;
    node->name2 = mesh.Get()->name;
    node->vertexCount = count;
    node->boundingShape = chunk;
    node->materialName = ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
    result.Get()->name = mesh.Get()->name;
    const ECBase::ECString &meshName = mesh.Get()->name;
    ECBase::ECDynArray<ECBase::ECString> &names = result.Get()->meshNames;
    names.push_back(meshName);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > *meshes = &result.Get()->meshes;
    meshes->push_back(mesh);
    result.Get()->rootNodeBlueprint = node;
    result.Get()->readerWord = reinterpret_cast<unsigned>(g_primitiveGraphicsDriver);
    result.Get()->unk6C = 1;
    return result;
}
} // namespace GraphicsStructures
