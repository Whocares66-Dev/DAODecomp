#include "GraphicsStructures.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/LoadMorph.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/VertexRenderStream.h"
#include "Math/MathPi.h"
#include "Physics/MemoryStream.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/PhysicsManager.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/ShapePrototype.h"
#include "Quaternion.h"
#include "Renderer/VertexStreamList.h"
#include <dao_x87.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

int g_primitiveSegments;
Graphics::GraphicsDriver *g_primitiveGraphicsDriver;
bool g_primitiveMaterialNoD;
bool g_primitiveMaterialW;

extern Math::VectorUA4f g_primitiveColor;

Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveBoxMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveSphereMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCylinderMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCapsuleMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveConeMesh(0);
// FUNCTION: 0x00ACF7D0 `dynamic initializer for 'g_primitiveBoxMesh''
// FUNCTION: 0x00ACF7F0 `dynamic initializer for 'g_primitiveSphereMesh''
// FUNCTION: 0x00ACF810 `dynamic initializer for 'g_primitiveCylinderMesh''
// FUNCTION: 0x00ACF830 `dynamic initializer for 'g_primitiveCapsuleMesh''
// FUNCTION: 0x00ACF850 `dynamic initializer for 'g_primitiveConeMesh''
// FUNCTION: 0x00AD5E10 `dynamic atexit destructor for 'g_primitiveBoxMesh''
// FUNCTION: 0x00AD5E20 `dynamic atexit destructor for 'g_primitiveSphereMesh''
// FUNCTION: 0x00AD5E30 `dynamic atexit destructor for 'g_primitiveCylinderMesh''
// FUNCTION: 0x00AD5E40 `dynamic atexit destructor for 'g_primitiveCapsuleMesh''
// FUNCTION: 0x00AD5E50 `dynamic atexit destructor for 'g_primitiveConeMesh''
Graphics::RenderStream *g_primitiveSphereVertexBuffer;
Graphics::RenderStream *g_primitiveBoxVertexBuffer;
Graphics::RenderStream *g_primitiveSphereIndexBuffer;
Graphics::RenderStream *g_primitiveBoxIndexBuffer;
GraphicsStructures::Font *g_primitiveDebugScene;

bool g_primitiveMaterialText;
float g_primitiveAlpha;

// Round each scaled coordinate to float before passing it to the physics
// prototype.
static inline Vector3f HalfOf(__m128 v)
{
    float a = v.m128_f32[0] * 0.5;
    float b = v.m128_f32[1] * 0.5;
    float c = v.m128_f32[2] * 0.5;
    return Vector3f(a, b, c);
}

// the vector's first element or 0, with the checked iterator's tests inline
// (the exe's code)
static inline float *PrimitiveData(std::vector<float> *v)
{
    if (!v->empty())
        return &*v->begin();
    return 0;
}

namespace GraphicsStructures
{

// FUNCTION: 0x005557F0
GraphicsStructuresManager *CreateManager()
{
    return GraphicsStructuresManager::Create();
}

// FUNCTION: 0x00555800
void DestroyManager()
{
    GraphicsStructuresManager::Destroy();
}

// FUNCTION: 0x00555810
GraphicsStructuresManager *GetManager()
{
    return GraphicsStructuresManager::Get();
}

// FUNCTION: 0x00555820
Multithreading::SynchSafePointer<Morph> CreateWithRenderDevice(const ECBase::ECString *name)
{
    Graphics::GraphicsDriver *device = 0;
    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
    if (manager != 0)
    {
        device = manager->GetCurrentDriver();
    }
    return LoadMorph(name, device);
}

// FUNCTION: 0x00555860
const wchar_t *GetPrimitiveMaterial(bool wireframe, bool noDepth, bool text)
{
    static wchar_t s_materialNames[8][64] = {L"Primitive_D",     L"Primitive",       L"Primitive_WD",
                                             L"Primitive_W",     L"PrimitiveText_D", L"PrimitiveText",
                                             L"PrimitiveText_D", L"PrimitiveText"};
    return s_materialNames[(text != false) * 4 + (wireframe != false) * 2 + (noDepth != false)];
}

// FUNCTION: 0x00555890
void SetPrimitiveColor(const Math::VectorUA4f *colour)
{
    g_primitiveColor = *colour;
}

// FUNCTION: 0x005558A0
void __cdecl BuildCircleVertices(const float *centre, float radius, int count, float *out)
{
    float step = 2.0f * Math::PI / count;
    for (int i = 0; i < count; ++i)
    {
        float angle = i * step;
        float sine = sinf(angle);
        out[3 * i] = sine * radius + centre[0];
        out[3 * i + 1] = cosf(angle) * radius + centre[1];
        out[3 * i + 2] = centre[2];
    }
}

// FUNCTION: 0x00555930
void __cdecl BuildSphereMesh(const Math::Vector4f *centre, float radius, int slices, float **outVertices,
                             int *outVertexCount, unsigned short **outIndices, int *outIndexCount)
{
    int rings = slices / 2;
    if (rings % 2 == 0)
        ++rings;

    int ringVertexCount = rings * slices;
    int vertexCount = ringVertexCount + 2;
    int triangleCount = ringVertexCount * 2;
    *outIndexCount = triangleCount * 3;
    *outVertexCount = vertexCount;
    *outVertices = new float[vertexCount * 3];
    *outIndices = new unsigned short[triangleCount * 3];

    float step = Math::PI / rings;
    for (int i = 0; i < rings; ++i)
    {
        float angle = i * step;
        float cosine = cos(angle);
        Math::Vector4f offset;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = cosine * radius;
        Math::Vector4f ringCentre;
        ringCentre.v = _mm_add_ps(centre->v, offset.v);
        float sine = sin(angle);
        BuildCircleVertices(&ringCentre.x, sine * radius, slices, *outVertices + i * slices * 3);
    }

    float *poles = *outVertices + ringVertexCount * 3;
    const Math::Vector4f &poleCentre = *centre;
    poles[0] = poleCentre.x;
    poles[1] = poleCentre.y;
    poles[2] = radius + poleCentre.z;
    poles[3] = poleCentre.x;
    poles[4] = poleCentre.y;
    poles[5] = poleCentre.z - radius;
    for (int i = 0; i < slices; ++i)
    {
        unsigned short current = i;
        (*outIndices)[i * 3] = current;
        int next = (i + 1) % slices;
        (*outIndices)[i * 3 + 1] = next;
        (*outIndices)[i * 3 + 2] = slices * rings;
        for (int j = 0; j < rings - 1; ++j)
        {
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6] = next + (j + 1) * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 1] = current + j * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 2] = current + (j + 1) * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 3] = next + (j + 1) * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 4] = next + j * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 5] = current + j * slices;
        }
        (*outIndices)[(rings * 2 - 1) * slices * 3 + i * 3] = next + (rings - 1) * slices;
        (*outIndices)[(rings * 2 - 1) * slices * 3 + i * 3 + 1u] = current + (rings - 1) * slices;
        (*outIndices)[(rings * 2 - 1) * slices * 3 + i * 3 + 2] = slices * rings + 1;
    }
}

// FUNCTION: 0x00555C40
unsigned int __fastcall PackColorARGB(const Math::Vector4f *color)
{
    unsigned int a = color->w * 255.0;
    unsigned int r = color->x * 255.0;
    unsigned int g = color->y * 255.0;
    unsigned int b = color->z * 255.0;
    return (a << 24) | (r << 16) | (g << 8) | b;
}

// FUNCTION: 0x00555D30
void __cdecl SetNodeTreeFloatParameter(ObjectNode *node, const ECBase::ECString &name, float value)
{
    if (node->materialInstance != 0)
    {
        node->materialInstance->SetFloatParameter(name, &value, false);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
    {
        SetNodeTreeFloatParameter(node->children[i], name, value);
    }
}

static inline ObjectNode *RootNodeOf(Graphics::IBaseObject *object)
{
    return static_cast<Object *>(object)->rootNode;
}

// FUNCTION: 0x00555DA0
void __cdecl SetPointSize(Graphics::IBaseObject *object, float size)
{
    SetNodeTreeFloatParameter(RootNodeOf(object), "pointsize", size);
}

// FUNCTION: 0x00555E30
void __cdecl SetScreenSpace(Graphics::IBaseObject *object, bool screenSpace)
{
    SetNodeTreeFloatParameter(RootNodeOf(object), "screenspace", screenSpace ? 1.0f : 0.0f);
}

// FUNCTION: 0x00555ED0
void __cdecl SetNodeTreeParameter(ObjectNode *node, const ECBase::ECString &name, const Math::VectorUA4f *value)
{
    if (node->materialInstance != 0)
        node->materialInstance->SetParameter(name, *value, false);
    for (unsigned i = 0; i < node->children.size(); ++i)
    {
        SetNodeTreeParameter(node->children[i], name, value);
    }
}

// FUNCTION: 0x00555F40
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint *node, const ECBase::ECString &name)
{
    static_cast<ObjectNodeMeshBlueprint *>(node)->materialName = name;
    for (unsigned i = 0; i < node->children.size(); ++i)
        SetNodeTreeMaterialName(node->children[i], name);
}

// From src/Rendering/0x00555FC0_GraphicsStructures_AddNodeTreeRenderFlags.cpp
// FUNCTION: 0x00555FC0
void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags)
{
    if (node != 0)
    {
        Graphics::IRenderableNode *renderable = node->vf2C();
        if (renderable != 0)
        {
            unsigned int previousFlags = renderable->flags;
            renderable->flags |= flags;
            if (renderable->flags != previousFlags)
                renderable->SyncUmbraProperties(previousFlags);
        }
        for (unsigned int i = 0; i < node->children.size(); ++i)
        {
            AddNodeTreeRenderFlags(node->children[i], flags);
        }
    }
}

// FUNCTION: 0x00556050
void __cdecl SetPrimitiveMaterialFlags(bool wireframe, bool isDynamic)
{
    g_primitiveMaterialW = wireframe;
    g_primitiveMaterialNoD = isDynamic;
    ECBase::ECString name(GetPrimitiveMaterial(wireframe, isDynamic, false));
    SetNodeTreeMaterialName(g_primitiveBoxMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveConeMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveCylinderMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveCapsuleMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveSphereMesh.Get()->rootNodeBlueprint, name);
}

// FUNCTION: 0x00556170
void __cdecl SetColor(Graphics::IBaseObject *object, const Math::VectorUA4f *color)
{
    SetNodeTreeParameter(RootNodeOf(object), "color", color);
}

// FUNCTION: 0x00556250
void __cdecl SetNodeTreeMaterial(ObjectNode *node, const ECBase::ECString &materialName)
{
    Graphics::MaterialObjectInstance *material = node->materialInstance;
    if (material != 0)
    {
        Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectManager::Handle handle = manager->GetObject(materialName);
        node->materialInstance->SetMaterialObject(&handle);
    }
    for (unsigned int i = 0; i < node->children.size(); ++i)
    {
        SetNodeTreeMaterial(node->children[i], materialName);
    }
}

// FUNCTION: 0x00556330
void __cdecl SetPrimitiveMaterial(Graphics::IBaseObject *object, bool wireframe, bool noDepth)
{
    static const double s_opaqueAlphaThreshold = 0.9999990000000025;
    ECBase::ECString name(GetPrimitiveMaterial(wireframe, noDepth, false));
    SetNodeTreeMaterial(RootNodeOf(object), name);
    unsigned int flags = 0;
    if (!g_primitiveMaterialNoD)
    {
        flags = 0x80;
    }
    if (g_primitiveAlpha < s_opaqueAlphaThreshold)
    {
        flags |= 0x40;
    }
    AddNodeTreeRenderFlags(RootNodeOf(object), flags);
}

// Engine index formats and the write-only stream flag map to D3D9 values in D3DGraphicsDriver.cpp.
const unsigned Index16 = 0;
const unsigned Index32 = 1;
const unsigned StreamWriteOnly = 2;

// FUNCTION: 0x005568C0
Graphics::Batch *__cdecl CreateSphereDeviceMesh(const Math::Vector4f *centre, float radius, int segments)
{
    float *vertices = 0;
    unsigned short *indices = 0;
    int vertexCount = 0;
    int indexCount = 0;
    BuildSphereMesh(centre, radius, segments, &vertices, &vertexCount, &indices, &indexCount);
    VertexElement *elements = new VertexElement[2];
    elements[1].stream = -1;
    elements[0].stream = 0;
    elements[0].usage = D3DDECLUSAGE_POSITION;
    elements[0].type = D3DDECLTYPE_FLOAT3;
    elements[0].method = D3DDECLMETHOD_DEFAULT;
    elements[0].offset = 0;
    elements[0].usageIndex = 0;
    Graphics::RenderStream *vertexStream = g_primitiveGraphicsDriver->CreateVertexStream(
        vertices, vertexCount * sizeof(Vector3), StreamWriteOnly, 1, false, false);
    g_primitiveSphereVertexBuffer = vertexStream;
    Renderer::VertexStreamEntry entry;
    entry.byteOffset = 0;
    entry.number = 0;
    entry.stride = sizeof(Vector3);
    entry.stream = vertexStream;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(entry);
    g_primitiveSphereIndexBuffer =
        g_primitiveGraphicsDriver->CreateIndexStream(indices, indexCount * sizeof(*indices), StreamWriteOnly, Index16);
    Graphics::Batch *mesh = g_primitiveGraphicsDriver->CreateIndexedBatch(
        g_primitiveSphereIndexBuffer, &streams, indexCount, 0, 0, 0, 0, elements, vertexCount, 0, false);
    delete[] vertices;
    delete[] indices;
    return mesh;
}

// FUNCTION: 0x00556A40
Graphics::Batch *__cdecl CreateBoxDeviceMesh(float *corner0, float *corner1)
{
    static unsigned short s_boxIndices[36] = {0, 2, 5, 0, 5, 3, 1, 7, 4, 1, 6, 7, 0, 6, 1, 0, 3, 6,
                                              2, 4, 7, 2, 7, 5, 0, 1, 4, 0, 4, 2, 3, 7, 6, 3, 5, 7};
    static float s_corners[8][3] = {
        {corner0[0], corner0[1], corner0[2]}, {corner1[0], corner0[1], corner0[2]},
        {corner0[0], corner1[1], corner0[2]}, {corner0[0], corner0[1], corner1[2]},
        {corner1[0], corner1[1], corner0[2]}, {corner0[0], corner1[1], corner1[2]},
        {corner1[0], corner0[1], corner1[2]}, {corner1[0], corner1[1], corner1[2]},
    };
    VertexElement *elements = new VertexElement[2];
    elements[0].stream = 0;
    elements[0].usage = D3DDECLUSAGE_POSITION;
    elements[0].type = D3DDECLTYPE_FLOAT3;
    elements[0].method = D3DDECLMETHOD_DEFAULT;
    elements[0].offset = 0;
    elements[0].usageIndex = 0;
    elements[1].stream = -1;
    Graphics::RenderStream *vertexStream =
        g_primitiveGraphicsDriver->CreateVertexStream(s_corners, sizeof(s_corners), StreamWriteOnly, 1, false, false);
    g_primitiveBoxVertexBuffer = vertexStream;
    Renderer::VertexStreamEntry entry;
    entry.byteOffset = 0;
    entry.number = 0;
    entry.stride = sizeof(Vector3);
    entry.stream = vertexStream;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(entry);
    Graphics::RenderStream *indexStream =
        g_primitiveGraphicsDriver->CreateIndexStream(s_boxIndices, sizeof(s_boxIndices), StreamWriteOnly, Index16);
    g_primitiveBoxIndexBuffer = indexStream;
    Graphics::Batch *result = g_primitiveGraphicsDriver->CreateIndexedBatch(
        indexStream, &streams, sizeof(s_boxIndices) / sizeof(s_boxIndices[0]), 0, 0, 0, 0, elements,
        sizeof(s_corners) / sizeof(s_corners[0]), 0, false);
    return result;
}

// FUNCTION: 0x00556C50
void __cdecl ShutdownPrimitives()
{
    g_primitiveBoxMesh = 0;
    g_primitiveConeMesh = 0;
    g_primitiveCylinderMesh = 0;
    g_primitiveCylinderMesh = 0;
    g_primitiveCapsuleMesh = 0;
    g_primitiveSphereMesh = 0;
    Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
    if (g_primitiveSphereVertexBuffer != 0)
    {
        drv->DestroyStream(g_primitiveSphereVertexBuffer);
        g_primitiveSphereVertexBuffer = 0;
    }
    if (g_primitiveBoxVertexBuffer != 0)
    {
        drv->DestroyStream(g_primitiveBoxVertexBuffer);
        g_primitiveBoxVertexBuffer = 0;
    }
    if (g_primitiveSphereIndexBuffer != 0)
    {
        drv->DestroyStream(g_primitiveSphereIndexBuffer);
        g_primitiveSphereIndexBuffer = 0;
    }
    if (g_primitiveBoxIndexBuffer != 0)
    {
        drv->DestroyStream(g_primitiveBoxIndexBuffer);
        g_primitiveBoxIndexBuffer = 0;
    }
    g_primitiveDebugScene = 0;
}

// These values index D3DGraphicsDriver::s_primitiveTypeToD3D.
enum PrimitiveTopology
{
    TriangleList,
    TriangleStrip,
    TriangleFan,
    LineList,
    LineStrip,
    PointList
};

// The primitive meshes use a FLOAT3 position followed by a packed D3DCOLOR.
struct PrimitiveVertex
{
    Vector3 pos;
    D3DCOLOR color;
};

static __forceinline void SetPrimitiveVertexElements(MeshChunk *chunk)
{
    chunk->vertexElements = new VertexElement[3];
    chunk->vertexElements[0].stream = 0;
    chunk->vertexElements[0].offset = offsetof(PrimitiveVertex, pos);
    chunk->vertexElements[0].type = D3DDECLTYPE_FLOAT3;
    chunk->vertexElements[0].usage = D3DDECLUSAGE_POSITION;
    chunk->vertexElements[0].usageIndex = 0;
    chunk->vertexElements[0].method = D3DDECLMETHOD_DEFAULT;
    chunk->vertexElements[1].stream = 0;
    chunk->vertexElements[1].offset = offsetof(PrimitiveVertex, color);
    chunk->vertexElements[1].type = D3DDECLTYPE_D3DCOLOR;
    chunk->vertexElements[1].usage = D3DDECLUSAGE_COLOR;
    chunk->vertexElements[1].usageIndex = 0;
    chunk->vertexElements[1].method = D3DDECLMETHOD_DEFAULT;
    chunk->vertexElements[2].stream = -1;
}

static inline void SetPrimitiveRoot(Multithreading::SynchSafePointer<ObjectBlueprint> &result,
                                    ObjectNodeMeshBlueprint *node)
{
    result.Get()->rootNodeBlueprint = node;
    result.Get()->driver = g_primitiveGraphicsDriver;
    result.Get()->isReady = 1;
}

// FUNCTION: 0x00556D10 stdext::_Unchecked_move_backward<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> *,Multithreading::SynchSafePointer<GraphicsStructures::Mesh> *>

// FUNCTION: 0x00556D50
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildTriangleMeshBlueprint(
    const Vector3f *lineVerts, unsigned int lineVertCount, const Vector3f *triVerts, int triVertCount,
    const Math::Vector4f *triColor, const Math::Vector4f *lineColor)
{
    unsigned int triCount = triVertCount / 3u;
    unsigned int vbSize = (lineVertCount + triVertCount) * sizeof(PrimitiveVertex);
    PrimitiveVertex *verts = static_cast<PrimitiveVertex *>(_alloca(vbSize));
    if (verts == 0)
    {
        return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
    }

    for (int i = 0; i < triVertCount; ++i)
    {
        memcpy(&verts[i].pos, &triVerts[i].x, sizeof(Vector3));
        verts[i].color = PackColorARGB(triColor);
    }

    for (unsigned int i = 0; i < lineVertCount; ++i)
    {
        memcpy(&verts[triVertCount + i].pos, &lineVerts[i].x, sizeof(Vector3));
        verts[triVertCount + i].color = PackColorARGB(lineColor);
    }

    unsigned int ibSize = (triCount * 3 + lineVertCount + 1) * sizeof(unsigned int);
    unsigned int *indices = static_cast<unsigned int *>(_alloca(ibSize));
    if (indices == 0)
    {
        return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
    }

    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh(g_primitiveGraphicsDriver));
    mesh.Get()->indexFormat = Index32;

    for (int i = 0; i < triVertCount; ++i)
    {
        indices[i] = i;
    }
    for (unsigned int i = 0; i < lineVertCount; ++i)
    {
        indices[triCount * 3 + i] = triVertCount + i;
    }
    indices[triCount * 3 + lineVertCount] = triVertCount;

    mesh.Get()->deviceBuffer0 =
        g_primitiveGraphicsDriver->CreateVertexStream(verts, vbSize, StreamWriteOnly, 1, false, false);
    mesh.Get()->deviceBuffer1 = g_primitiveGraphicsDriver->CreateIndexStream(indices, ibSize, StreamWriteOnly, Index32);
    mesh.Get()->name = "Primitive";
    mesh.Get()->version = 1;
    mesh.Get()->driver = g_primitiveGraphicsDriver;

    MeshChunk *fillChunk = new MeshChunk;
    fillChunk->name = mesh.Get()->name + L"Fill";
    fillChunk->vertexSize = sizeof(PrimitiveVertex);
    fillChunk->storedVertexCount = triCount;
    fillChunk->indexCount = triCount * 3;
    fillChunk->primitiveType = TriangleList;
    fillChunk->indexFormat = Index32;
    fillChunk->baseVertex = 0;
    fillChunk->vertexByteOffset = 0;
    fillChunk->startIndex = 0;
    fillChunk->vertexCount = triVertCount;
    SetPrimitiveVertexElements(fillChunk);
    mesh.Get()->chunks.push_back(fillChunk);

    MeshChunk *lineChunk = new MeshChunk;
    lineChunk->name = mesh.Get()->name + L"Line";
    lineChunk->vertexSize = sizeof(PrimitiveVertex);
    lineChunk->storedVertexCount = lineVertCount;
    lineChunk->indexCount = lineVertCount;
    lineChunk->primitiveType = LineStrip;
    lineChunk->indexFormat = Index32;
    lineChunk->baseVertex = 0;
    lineChunk->vertexByteOffset = 0;
    lineChunk->startIndex = triCount * 3;
    lineChunk->vertexCount = triVertCount * 2;
    SetPrimitiveVertexElements(lineChunk);
    mesh.Get()->chunks.push_back(lineChunk);

    Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint);

    ObjectNodeMeshBlueprint *fillNode = new ObjectNodeMeshBlueprint;
    fillNode->name = mesh.Get()->name + L"Fill";
    fillNode->name2 = mesh.Get()->name + L"Fill";
    fillNode->boundingShape = fillChunk;
    fillNode->vertexCount = triVertCount;
    const wchar_t *material = GetPrimitiveMaterial(false, false, false);
    fillNode->materialName.Assign(material);

    ObjectNodeMeshBlueprint *lineNode = new ObjectNodeMeshBlueprint;
    lineNode->name = mesh.Get()->name + L"Line";
    lineNode->name2 = mesh.Get()->name + L"Line";
    lineNode->boundingShape = lineChunk;
    lineNode->vertexCount = triVertCount;
    lineNode->materialName.Assign(material);
    lineNode->children.push_back(fillNode);

    result.Get()->name = mesh.Get()->name;
    const ECBase::ECString &meshName = mesh.Get()->name;
    ECBase::ECDynArray<ECBase::ECString> &names = result.Get()->meshNames;
    names.push_back(meshName);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > &meshes = result.Get()->meshes;
    meshes.push_back(mesh);
    SetPrimitiveRoot(result, lineNode);
    return result;
}

// The fourth float in the primitive vertex stream carries the packed ARGB bits.
static inline float PackedColor(const unsigned int &color)
{
    return reinterpret_cast<const float &>(color);
}

// The sphere uses a triangle fan at each pole and two triangles per segment between rings.
static inline int CapsuleStripIndex(int ring, int segment)
{
    return ((ring * 2 + 1) * g_primitiveSegments + segment * 2) * 3;
}

static inline int CapsuleEndFanIndex(int rings, int segment)
{
    return ((rings * 2 - 1) * g_primitiveSegments + segment) * 3;
}

static inline int CapsuleTubeIndex(int rings, int segment)
{
    return (g_primitiveSegments * rings + segment) * 6;
}

static inline float PackedWhite()
{
    const D3DCOLOR white = D3DCOLOR_ARGB(255, 255, 255, 255);
    float packedWhite;
    memcpy(&packedWhite, &white, sizeof(packedWhite));
    return packedWhite;
}

// FUNCTION: 0x00557B50
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCapsuleMesh()
{
    int rings, vertexCount, triangleCount;
    float *vertices;
    unsigned short *indices;
    {
        Math::Vector4f centre;
        centre.x = 0.0f;
        centre.y = 0.0f;
        rings = g_primitiveSegments / 2;
        if (rings % 2 == 0)
            ++rings;
        vertexCount = (rings + 2) * g_primitiveSegments + 2;
        triangleCount = (2 * rings + 2) * g_primitiveSegments;
        vertices = new float[vertexCount * 3];
        indices = new unsigned short[triangleCount * 3];
        float step = Math::PI / (rings + 1);
        float angle = step;
        for (int i = 0; i < rings; ++i)
        {
            float radius = sin(angle);
            centre.z = cos(angle);
            BuildCircleVertices(&centre.x, radius, g_primitiveSegments, vertices + i * g_primitiveSegments * 3);
            angle += step;
        }
        vertices[g_primitiveSegments * rings * 3] = 0;
        vertices[g_primitiveSegments * rings * 3 + 1] = 0;
        vertices[g_primitiveSegments * rings * 3 + 2] = 1;
        vertices[g_primitiveSegments * rings * 3 + 3] = 0;
        vertices[g_primitiveSegments * rings * 3 + 4] = 0;
        vertices[g_primitiveSegments * rings * 3 + 5] = -1;
        centre.z = 0;
        BuildCircleVertices(&centre.x, 1, g_primitiveSegments, vertices + (g_primitiveSegments * rings + 2) * 3);
        centre.z = 1;
        BuildCircleVertices(&centre.x, 1, g_primitiveSegments,
                            vertices + (rings * g_primitiveSegments + g_primitiveSegments + 2) * 3);
        for (int segment = 0; segment < g_primitiveSegments; ++segment)
        {
            unsigned short current = segment;
            indices[segment * 3] = current;
            const int next = segment + 1;
            indices[segment * 3 + 1] = next % g_primitiveSegments;
            indices[segment * 3 + 2] = rings * g_primitiveSegments;
            for (int ring = 0; ring < rings - 1; ++ring)
            {
                int row = static_cast<unsigned short>(ring);
                int nextRow = row + 1;
                indices[CapsuleStripIndex(ring, segment)] = next % g_primitiveSegments + nextRow * g_primitiveSegments;
                indices[CapsuleStripIndex(ring, segment) + 1] = row * g_primitiveSegments + current;
                indices[CapsuleStripIndex(ring, segment) + 2] = nextRow * g_primitiveSegments + current;
                indices[CapsuleStripIndex(ring, segment) + 3] =
                    next % g_primitiveSegments + nextRow * g_primitiveSegments;
                indices[CapsuleStripIndex(ring, segment) + 4] = next % g_primitiveSegments + row * g_primitiveSegments;
                indices[CapsuleStripIndex(ring, segment) + 5] = row * g_primitiveSegments + current;
            }
            indices[CapsuleEndFanIndex(rings, segment)] =
                next % g_primitiveSegments + (rings - 1) * g_primitiveSegments;
            indices[CapsuleEndFanIndex(rings, segment) + 1] = (rings - 1) * g_primitiveSegments + current;
            indices[CapsuleEndFanIndex(rings, segment) + 2] = rings * g_primitiveSegments + 1;
            indices[CapsuleTubeIndex(rings, segment)] =
                next % g_primitiveSegments + 2 + (rings + 1) * g_primitiveSegments;
            indices[CapsuleTubeIndex(rings, segment) + 1] = (rings + 1) * g_primitiveSegments + 2 + current;
            indices[CapsuleTubeIndex(rings, segment) + 2] = rings * g_primitiveSegments + 2 + current;
            indices[CapsuleTubeIndex(rings, segment) + 3] =
                next % g_primitiveSegments + 2 + (rings + 1) * g_primitiveSegments;
            indices[CapsuleTubeIndex(rings, segment) + 4] = rings * g_primitiveSegments + 2 + current;
            indices[CapsuleTubeIndex(rings, segment) + 5] =
                next % g_primitiveSegments + 2 + rings * g_primitiveSegments;
        }
    }
    float *packed = new float[vertexCount * 4];
    const float packedWhite = PackedWhite();

    for (int n = 0; n < vertexCount; ++n)
    {
        packed[n * 4] = vertices[n * 3];
        packed[n * 4 + 1] = vertices[n * 3 + 1];
        packed[n * 4 + 2] = vertices[n * 3 + 2];
        packed[n * 4 + 3] = packedWhite;
    }
    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh(g_primitiveGraphicsDriver));
    mesh.Get()->indexFormat = Index16;
    mesh.Get()->deviceBuffer0 = g_primitiveGraphicsDriver->CreateVertexStream(
        packed, vertexCount * sizeof(PrimitiveVertex), StreamWriteOnly, 1, false, false);
    mesh.Get()->deviceBuffer1 = g_primitiveGraphicsDriver->CreateIndexStream(
        indices, triangleCount * 3 * sizeof(*indices), StreamWriteOnly, mesh.Get()->indexFormat);
    delete[] vertices;
    delete[] indices;
    delete[] packed;
    mesh.Get()->name.Assign(L"Primitive");
    mesh.Get()->version = 1;
    mesh.Get()->driver = g_primitiveGraphicsDriver;

    MeshChunk *bottomChunk = new MeshChunk;
    bottomChunk->name = mesh.Get()->name;
    bottomChunk->vertexSize = sizeof(PrimitiveVertex);
    bottomChunk->storedVertexCount = g_primitiveSegments * rings;
    bottomChunk->indexCount = g_primitiveSegments * rings * 3;
    bottomChunk->primitiveType = TriangleList;
    bottomChunk->indexFormat = Index16;
    bottomChunk->baseVertex = 0;
    bottomChunk->vertexByteOffset = 0;
    bottomChunk->startIndex = 0;
    bottomChunk->vertexCount = vertexCount;
    SetPrimitiveVertexElements(bottomChunk);

    MeshChunk *topChunk;
    {
        topChunk = new MeshChunk;

        topChunk->name = mesh.Get()->name;
        topChunk->vertexSize = sizeof(PrimitiveVertex);
        topChunk->storedVertexCount = g_primitiveSegments * rings;
        topChunk->indexCount = g_primitiveSegments * rings * 3;
        topChunk->primitiveType = TriangleList;
        topChunk->indexFormat = Index16;
        topChunk->baseVertex = 0;
        topChunk->vertexByteOffset = 0;
        topChunk->startIndex = g_primitiveSegments * rings * 3;
        topChunk->vertexCount = vertexCount;
        SetPrimitiveVertexElements(topChunk);
        mesh.Get()->chunks.push_back(topChunk);
    }

    MeshChunk *tubeChunk;
    {
        tubeChunk = new MeshChunk;

        tubeChunk->name = mesh.Get()->name;
        tubeChunk->vertexSize = sizeof(PrimitiveVertex);
        tubeChunk->storedVertexCount = g_primitiveSegments * 2;
        tubeChunk->indexCount = g_primitiveSegments * 6;
        tubeChunk->primitiveType = TriangleList;
        tubeChunk->indexFormat = Index16;
        tubeChunk->baseVertex = 0;
        tubeChunk->vertexByteOffset = 0;
        tubeChunk->startIndex = g_primitiveSegments * rings * 6;
        tubeChunk->vertexCount = vertexCount;
        SetPrimitiveVertexElements(tubeChunk);
        mesh.Get()->chunks.push_back(tubeChunk);
    }
    Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint);
    ObjectNodeMeshBlueprint *bottom = new ObjectNodeMeshBlueprint;
    bottom->name.Assign(L"Bottom");
    bottom->name2.Assign(L"Bottom");
    bottom->boundingShape = bottomChunk;
    bottom->vertexCount = vertexCount;
    bottom->materialName = ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
    {
        Math::Vector4f translation(0.0f, 0.0f, 1.0f);
        bottom->translation.v = translation.v;
    }
    ObjectNodeMeshBlueprint *top = new ObjectNodeMeshBlueprint;
    top->name.Assign(L"Top");
    top->name2.Assign(L"Top");
    top->boundingShape = topChunk;
    top->vertexCount = vertexCount;
    top->materialName = ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
    ObjectNodeMeshBlueprint *tube = new ObjectNodeMeshBlueprint;
    tube->name.Assign(L"Tube");
    tube->name2.Assign(L"Tube");
    tube->vertexCount = vertexCount;
    tube->boundingShape = tubeChunk;
    tube->materialName = ECBase::ECString(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
    ObjectNodeMeshBlueprint *root = new ObjectNodeMeshBlueprint;
    root->name.Assign(L"Root");
    root->boundingShape = 0;
    root->vertexCount = 0;
    root->children.push_back(bottom);
    root->children.push_back(top);
    root->children.push_back(tube);
    result.Get()->name = mesh.Get()->name;
    const ECBase::ECString &meshName = mesh.Get()->name;
    ECBase::ECDynArray<ECBase::ECString> &meshNames = result.Get()->meshNames;
    meshNames.push_back(meshName);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > &meshes = result.Get()->meshes;
    meshes.push_back(mesh);
    SetPrimitiveRoot(result, root);
    return result;
}

// FUNCTION: 0x00557590
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildPrimitiveBlueprint(int type, const float *positions,
                                                                                  const unsigned int *colors, int count,
                                                                                  unsigned short *indices,
                                                                                  int indexCount)
{
    int primitiveCount = 0;
    float *vertices = new float[count * 4];
    for (int i = 0; i < count; ++i)
    {
        vertices[i * 4] = positions[i * 3];
        vertices[i * 4 + 1] = positions[i * 3 + 1];
        vertices[i * 4 + 2] = positions[i * 3 + 2];
        vertices[i * 4 + 3] = PackedColor(colors[i]);
    }
    switch (type)
    {
    case TriangleList:
        primitiveCount = indexCount / 3;
        break;
    case TriangleStrip:
    case TriangleFan:
        primitiveCount = indexCount - 2;
        break;
    case LineList:
        primitiveCount = indexCount / 2;
        break;
    case LineStrip:
        primitiveCount = indexCount - 1;
        break;
    case PointList:
        primitiveCount = indexCount;
        break;
    }
    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh(g_primitiveGraphicsDriver));
    mesh.Get()->indexFormat = Index16;
    mesh.Get()->deviceBuffer0 = g_primitiveGraphicsDriver->CreateVertexStream(vertices, count * sizeof(PrimitiveVertex),
                                                                              StreamWriteOnly, 1, false, false);
    if (indices && indexCount > 0)
        mesh.Get()->deviceBuffer1 = g_primitiveGraphicsDriver->CreateIndexStream(
            indices, indexCount * sizeof(*indices), StreamWriteOnly, mesh.Get()->indexFormat);
    else
        mesh.Get()->deviceBuffer1 = 0;
    delete[] vertices;
    mesh.Get()->name.Assign(L"Primitive");
    mesh.Get()->version = 1;
    mesh.Get()->driver = g_primitiveGraphicsDriver;
    mesh.Get()->vertexByteSize = count * sizeof(PrimitiveVertex);
    MeshChunk *chunk = new MeshChunk;
    chunk->name = mesh.Get()->name;
    chunk->vertexSize = sizeof(PrimitiveVertex);
    chunk->storedVertexCount = primitiveCount;
    chunk->indexCount = indexCount;
    chunk->primitiveType = type;
    chunk->indexFormat = Index16;
    chunk->baseVertex = 0;
    chunk->vertexByteOffset = 0;
    chunk->startIndex = 0;
    chunk->vertexCount = count;
    SetPrimitiveVertexElements(chunk);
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
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > &meshes = result.Get()->meshes;
    meshes.push_back(mesh);
    SetPrimitiveRoot(result, node);
    return result;
}

// FUNCTION: 0x00558A20
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreatePrimitiveMesh(int type, float *positions,
                                                                              int vertexCount, unsigned short *indices,
                                                                              int indexCount)
{
    unsigned int *colors = new unsigned int[vertexCount];
    for (int i = 0; i < vertexCount; ++i)
        colors[i] = D3DCOLOR_ARGB(DAO_FloatToInt(255.0f), DAO_FloatToInt(255.0f), DAO_FloatToInt(255.0f),
                                  DAO_FloatToInt(255.0f));
    Multithreading::SynchSafePointer<ObjectBlueprint> result =
        BuildPrimitiveBlueprint(type, positions, colors, vertexCount, indices, indexCount);
    delete[] colors;
    return result;
}

// FUNCTION: 0x00558AF0
Multithreading::SynchSafePointer<ObjectBlueprint> CreateBoxMesh()
{
    static float s_boxVertices[24] = {0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                      1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    static unsigned short s_boxIndices[36] = {0, 2, 5, 0, 5, 3, 1, 7, 4, 1, 6, 7, 0, 6, 1, 0, 3, 6,
                                              2, 4, 7, 2, 7, 5, 0, 1, 4, 0, 4, 2, 3, 7, 6, 3, 5, 7};
    return CreatePrimitiveMesh(0, s_boxVertices, sizeof(s_boxVertices) / sizeof(Vector3), s_boxIndices,
                               sizeof(s_boxIndices) / sizeof(s_boxIndices[0]));
}

// FUNCTION: 0x00558B20
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateConeMesh()
{
    int vertexCount = g_primitiveSegments + 2;
    int indexCount = g_primitiveSegments * 2;
    float *vertices = new float[vertexCount * 3];
    unsigned short *indices = new unsigned short[indexCount * 3];
    indexCount *= 3;
    Math::Vector4f centre(0.0f, 0.0f, 0.0f);
    BuildCircleVertices(&centre.x, 1.0f, g_primitiveSegments, vertices);
    vertices[g_primitiveSegments * 3] = 0.0f;
    vertices[g_primitiveSegments * 3 + 1] = 0.0f;
    vertices[g_primitiveSegments * 3 + 2] = 0.0f;
    vertices[g_primitiveSegments * 3 + 3] = 0.0f;
    vertices[g_primitiveSegments * 3 + 4] = 0.0f;
    vertices[g_primitiveSegments * 3 + 5] = 1.0f;
    unsigned short i = 0;

    if (g_primitiveSegments > 0)
        do
        {
            int next = i + 1;
            unsigned short *p = indices + i * 3;
            p[0] = next % g_primitiveSegments;
            p[1] = i;
            p[2] = g_primitiveSegments;
            indices[(g_primitiveSegments + i) * 3] = i;
            indices[(g_primitiveSegments + i) * 3 + 1] = (i + 1) % g_primitiveSegments;
            indices[(g_primitiveSegments + i) * 3 + 2] = g_primitiveSegments + 1;
            ++i;

        } while (i < g_primitiveSegments);
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
    delete[] vertices;
    delete[] indices;
    return result;
}
// FUNCTION: 0x00558D20
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCylinderMesh()
{
    int vertexCount = g_primitiveSegments * 2 + 2;
    int indexCount = g_primitiveSegments * 4;
    float *vertices = new float[vertexCount * 3];
    unsigned short *indices = new unsigned short[indexCount * 3];
    indexCount *= 3;
    Math::Vector4f centre(0.0f, 0.0f, 0.0f);
    BuildCircleVertices(&centre.x, 1.0f, g_primitiveSegments, vertices);
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 1.0f;
    BuildCircleVertices(&centre.x, 1.0f, g_primitiveSegments, vertices + g_primitiveSegments * 3);
    vertices[g_primitiveSegments * 6] = 0.0f;
    vertices[g_primitiveSegments * 6 + 1] = 0.0f;
    vertices[g_primitiveSegments * 6 + 2] = 0.0f;
    vertices[g_primitiveSegments * 6 + 3] = 0.0f;
    vertices[g_primitiveSegments * 6 + 4] = 0.0f;
    vertices[g_primitiveSegments * 6 + 5] = 1.0f;

    unsigned short i = 0;
    if (0 < g_primitiveSegments)
    {
        do
        {
            indices[i * 3] = i;
            indices[i * 3 + 1] = g_primitiveSegments * 2;
            indices[i * 3 + 2] = (i + 1) % g_primitiveSegments;
            indices[(i + g_primitiveSegments) * 3] = (i + 1) % g_primitiveSegments + g_primitiveSegments;
            indices[(i + g_primitiveSegments) * 3 + 1] = g_primitiveSegments * 2 + 1;
            indices[(i + g_primitiveSegments) * 3 + 2] = i + g_primitiveSegments;
            indices[(i + g_primitiveSegments) * 6] = (i + 1) % g_primitiveSegments + g_primitiveSegments;
            indices[(i + g_primitiveSegments) * 6 + 1] = g_primitiveSegments + i;
            indices[(i + g_primitiveSegments) * 6 + 2] = i;
            indices[(i + g_primitiveSegments) * 6 + 3] = (i + 1) % g_primitiveSegments + g_primitiveSegments;
            indices[(i + g_primitiveSegments) * 6 + 4] = i;
            indices[(i + g_primitiveSegments) * 6 + 5] = (i + 1) % g_primitiveSegments;
            ++i;
        } while (i < g_primitiveSegments);
    }
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
    delete[] vertices;
    delete[] indices;
    return result;
}

// FUNCTION: 0x00558FE0
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateSphereMesh()
{
    Math::Vector4f centre(0.0f, 0.0f, 0.0f);
    float *vertices = 0;
    unsigned short *indices = 0;
    int vertexCount = 0;
    int indexCount = 0;
    BuildSphereMesh(&centre, 1.0f, g_primitiveSegments, &vertices, &vertexCount, &indices, &indexCount);
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
    delete[] vertices;
    delete[] indices;
    return result;
}
// FUNCTION: 0x005590E0
void __cdecl InitializePrimitives(Graphics::GraphicsDriver *device, Font *font, int segments)
{
    g_primitiveGraphicsDriver = device;
    g_primitiveSegments = segments;
    g_primitiveBoxMesh = CreateBoxMesh();
    g_primitiveConeMesh = CreateConeMesh();
    g_primitiveCylinderMesh = CreateCylinderMesh();
    g_primitiveCapsuleMesh = CreateCapsuleMesh();
    g_primitiveSphereMesh = CreateSphereMesh();

    Math::Vector4f color(0.0f, 0.0f, 0.0f, 1.0f);
    g_primitiveColor = Math::VectorUA4f(&color.x);
    g_primitiveMaterialText = 0;
    g_primitiveMaterialNoD = 1;
    g_primitiveMaterialW = 0;
    g_primitiveDebugScene = font;
}

} // namespace GraphicsStructures

extern template void std::vector<unsigned int>::resize(size_type); // 0x0063D330

namespace Physics
{
RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                 const Quaternion *rotation);
} // namespace Physics

namespace GraphicsStructures
{
unsigned short s_frameStamp = 1; // 0x00BF8510
int s_primitiveTopologies[7] = {TriangleList, TriangleStrip, TriangleFan, LineList, LineStrip, LineStrip, PointList};
float s_primitivePointSize = 100.0f;
unsigned int ClothWindRandomSeed;

// FUNCTION: 0x00559260
Graphics::IBaseObject *__cdecl CreateBoxPrimitive(const Math::Vector4f *corner, const Math::Vector4f *size,
                                                  bool physics, int collisionMask, bool collisionResponse,
                                                  bool isDynamic, float density)
{
    Object *obj;
    if (physics)
    {
        const Math::Vector4f diff(_mm_sub_ps(size->v, corner->v));
        Physics::RigidBodyPrototype *rb =
            Physics::MakeBoxBodyPrototype(&HalfOf(diff.v), &HalfOf(diff.v), &Quaternion(true));
        rb->density = density;
        rb->bodyType = !isDynamic;
        rb->collisionResponseEnabled = collisionResponse;
        rb->SetName(L"CubePrimitive");
        ECBase::ECDynArray<Physics::ShapePrototype *> shapes(rb->shapes);
        Physics::ShapePrototype **first, **last;
        shapes.GetRange(&first, &last);
        for (Physics::ShapePrototype **p = first; p != last; ++p)
        {
            Physics::ShapePrototype *shape = *p;
            shape->collisionMask = collisionMask;
        }
        Multithreading::SynchSafePointer<ObjectBlueprint> mesh = CreateBoxMesh();
        mesh.Get()->rootNodeBlueprint->physicsDescription = rb;
        ECBase::ECString matName(GetPrimitiveMaterial(g_primitiveMaterialW, g_primitiveMaterialNoD, false));
        SetNodeTreeMaterialName(mesh.Get()->rootNodeBlueprint, matName);
        obj = mesh.Get()->Instantiate(L"BoxPhysics", -1, -1, 0,
                                      ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    }
    else
    {
        obj = g_primitiveBoxMesh.Get()->Instantiate(
            L"Box", -1, -1, 0, ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    }
    const Math::Vector4f extents(_mm_sub_ps(size->v, corner->v));
    obj->rootNode->localScale.v = extents.v;
    obj->rootNode->restTranslation.v = corner->v;
    SetColor(obj, &g_primitiveColor);
    SetScreenSpace(obj, g_primitiveMaterialText);
    SetPrimitiveMaterial(obj, g_primitiveMaterialW, g_primitiveMaterialNoD);
    return obj;
}

// FUNCTION: 0x00559620
Graphics::IBaseObject *__cdecl CreateTriangleMeshPrimitive(int primitiveType, std::vector<float> *points,
                                                           ECBase::ECDynArray<unsigned> *colours, bool physics)
{
    unsigned count = points->size() / 3;
    unsigned indexCount = 0;
    unsigned short *indices = 0;
    ECBase::ECDynArray<unsigned> *values;
    if (!colours)
    {
        values = new ECBase::ECDynArray<unsigned>(0);
        values->resize(count);
        for (unsigned i = 0; i < count; ++i)
        {
            (*values)[i] = D3DCOLOR_ARGB(DAO_FloatToInt(255.0f), DAO_FloatToInt(255.0f), DAO_FloatToInt(255.0f),
                                         DAO_FloatToInt(255.0f));
        }
    }
    else
        values = colours;
    enum
    {
        LineLoop = 5,
        UnindexedPoints = 6
    };
    if (primitiveType == LineLoop)
    {
        indexCount = count + 1;
        indices = new unsigned short[indexCount];
        for (unsigned short i = 0; i < count; ++i)
            indices[i] = i;
        indices[count] = 0;
    }
    else if (primitiveType != UnindexedPoints)
    {
        indexCount = count;
        indices = new unsigned short[indexCount];
        for (unsigned short i = 0; i < count; ++i)
            indices[i] = i;
    }
    int topology = s_primitiveTopologies[primitiveType];
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint(0);
    const unsigned *colorData = values->GetData();
    blueprint = BuildPrimitiveBlueprint(topology, PrimitiveData(points), colorData, count, indices, indexCount);
    if (physics)
    {
        Physics::MeshShapePrototype *mesh = new Physics::MeshShapePrototype;
        mesh->meshFlags |= 2;
        mesh->indexSizeBytes = sizeof(unsigned short);
        mesh->vertexCount = count;
        mesh->triangleCount = indexCount / 3;
        mesh->vertexStrideBytes = sizeof(Vector3);
        mesh->vertices = PrimitiveData(points);
        mesh->triangleIndices = indices;
        mesh->SetMesh(new Physics::MemoryStream);
        Physics::PhysicsManager::Get()->CookTriangleMesh(mesh, mesh->GetMesh());
        blueprint.Get()->rootNodeBlueprint->physicsDescription = new Physics::RigidBodyPrototype;
        blueprint.Get()->rootNodeBlueprint->physicsDescription->AddShape(mesh);
        {
            Physics::RigidBodyPrototype *body = blueprint.Get()->rootNodeBlueprint->physicsDescription;
            body->bodyType = 2;
        }
        {
            Physics::RigidBodyPrototype *body = blueprint.Get()->rootNodeBlueprint->physicsDescription;
            body->collisionResponseEnabled = false;
        }
        // GOG 0x00559A47 reacquires the body and repeats the store at 0x00559A5E.
        {
            Physics::RigidBodyPrototype *body = blueprint.Get()->rootNodeBlueprint->physicsDescription;
            body->collisionResponseEnabled = false;
        }
        blueprint.Get()->rootNodeBlueprint->physicsDescription->SetName(L"TriangleMeshPrimitive");
    }
    delete[] indices;
    if (colours != values)
        delete values;
    Object *instance = blueprint.Get()->Instantiate(
        "Primitive", -1, -1, 0, ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    SetColor(instance, &g_primitiveColor);
    SetScreenSpace(instance, g_primitiveMaterialText);
    SetPointSize(instance, s_primitivePointSize);
    SetPrimitiveMaterial(instance, g_primitiveMaterialW, g_primitiveMaterialNoD);
    return instance;
}

// FUNCTION: 0x00559BE0
Graphics::IBaseObject *__cdecl CreatePolygonPrimitive(const Vector3f *lines, unsigned int lineCount,
                                                      const Vector3f *triangles, int triangleCount,
                                                      const Math::Vector4f *triangleColor,
                                                      const Math::Vector4f *lineColor)
{
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint(0);
    blueprint = BuildTriangleMeshBlueprint(lines, lineCount, triangles, triangleCount, triangleColor, lineColor);
    Object *object = blueprint.Get()->Instantiate(
        "Primitive", -1, -1, 0, ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    SetColor(object, &Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetPrimitiveMaterial(object, g_primitiveMaterialW, g_primitiveMaterialNoD);
    return object;
}

// FUNCTION: 0x00559D40
void AdvanceFrameStamp()
{
    const unsigned next = (s_frameStamp + 1) & USHRT_MAX;
    if (next == 0)
    {
        s_frameStamp = 1;
        return;
    }
    s_frameStamp = next;
}

} // namespace GraphicsStructures
