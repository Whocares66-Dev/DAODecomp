#include "PCH/GraphicsPCH.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include <limits>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <xmmintrin.h>
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsManager.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/VertexElement.h"
#include "Math/Vector3.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"
#include "D3DDriver/D3DBatch.h"
#include "Renderer/FrameBufferEffects.h"
#include <malloc.h>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/PrimitiveMesh.h"
#include <dao_x87.h>
#include "Graphics/MaterialObjectManager.h"
#include <new>
#include <math.h>
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/LoadMorph.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/LightmapRecord.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "XMLParser3000/ExpatParser.h"
#include "Resources.h"
#include "ECResMan.h"

int g_primitiveSegments;
Graphics::GraphicsDriver *g_primitiveGraphicsDriver;
bool g_primitiveMaterialNoD;
bool g_primitiveMaterialW;
inline void *operator new(size_t, Math::VectorUA4f *destination) throw()
{
    return destination;
}

extern Math::VectorUA4f g_primitiveColor;

Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveBoxMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveConeMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCylinderMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCapsuleMesh(0);
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveSphereMesh(0);
Graphics::RenderStream *g_primitiveSphereVertexBuffer;
Graphics::RenderStream *g_primitiveBoxVertexBuffer;
Graphics::RenderStream *g_primitiveSphereIndexBuffer;
Graphics::RenderStream *g_primitiveBoxIndexBuffer;
int g_primitiveDebugScene;

bool g_primitiveMaterialText;
float g_primitiveAlpha;

namespace GraphicsStructures
{
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint *, const ECBase::ECString &);
}

namespace GraphicsStructures
{
void __cdecl AddNodeTreeRenderFlags(ObjectNode *, unsigned int);
}

namespace GraphicsStructures
{
void __cdecl SetColor(Graphics::IBaseObject *, void *);
void __cdecl SetPrimitiveMaterial(Graphics::IBaseObject *, bool, bool);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateBoxMesh();
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateConeMesh();
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCylinderMesh();
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCapsuleMesh();
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateSphereMesh();
} // namespace GraphicsStructures

namespace GraphicsStructures
{
__declspec(noalias) void __cdecl BuildSphereMesh(const Math::Vector4f *, float, int, float **, int *, unsigned short **,
                                                 int *);
}

namespace GraphicsStructures
{
unsigned short s_frameStamp = 1; // 0x00BF8510 (a word: UpdateBonePalette 0x0055B180 reads it with movzx)
}

namespace Physics
{
class RigidBodyPrototype;
RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                 const Math::VectorUA4f *rotation);
} // namespace Physics

// Round each scaled coordinate to float before passing it to the physics
// prototype.
static __forceinline Vector3f HalfOf(__m128 v)
{
    float *p = (float *)&v;
    float a = p[0] * 0.5;
    float b = p[1] * 0.5;
    float c = p[2] * 0.5;
    Vector3f r;
    r.x = a;
    r.y = b;
    r.z = c;
    return r;
}

static __forceinline void __fastcall SetShapeOwner(Physics::ShapePrototype *shape, int owner)
{
    shape->collisionMask = owner;
}

struct ShapeRange
{
    Physics::ShapePrototype **first;
    Physics::ShapePrototype **last;
};

static __forceinline ShapeRange GetShapes(ECBase::ECDynArray<Physics::ShapePrototype *> *shapes)
{
    Physics::ShapePrototype **first;
    Physics::ShapePrototype **last;
    shapes->GetRange(&first, &last);
    ShapeRange result = {first, last};
    return result;
}

namespace GraphicsStructures
{
int s_primitiveTopologies[7] = {0, 1, 2, 3, 4, 4, 5};
float s_primitivePointSize = 100.0f;
} // namespace GraphicsStructures
// the vector's first element or 0, with the checked iterator's tests inline
// (the exe's code)
template <class V> __forceinline typename V::value_type *PrimitiveData(V *v)
{
    if (v->size() > 0)
        return &*v->begin();
    return 0;
}

template __declspec(noinline) void std::vector<unsigned>::resize(unsigned);

extern bool g_lowEndHardwareMode;
extern int g_graphicsDetailLevel;
extern float g_emitterLodDistance0[3];
extern float g_treeLodFactor;
float g_creatureShowDistance = 60.0f;

namespace GraphicsStructures
{
unsigned int ClothWindRandomSeed;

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

void __cdecl BuildCircleVertices(const float *, float, int, float *);
// FUNCTION: 0x00555820
Multithreading::SynchSafePointer<Morph> CreateWithRenderDevice(ECBase::ECString *name)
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
    unsigned index = (unsigned)(text != false);
    index = (unsigned)(wireframe != false) + index * 2;
    index = (unsigned)(noDepth != false) + index * 2;
    return s_materialNames[index];
}

// FUNCTION: 0x00555890
void SetPrimitiveColor(const void *colour)
{
    new (&g_primitiveColor) Math::VectorUA4f(colour);
}

// FUNCTION: 0x005558A0
void __cdecl BuildCircleVertices(const float *centre, float radius, int count, float *out)
{
    float step = (float)(6.2831854820251465 / count);
    int i = 0;
    if (i < count)
    {
        float *p = out + 2;
        do
        {
            float angle = (float)i * step;
            float s = (float)sinf(angle);
            p[-2] = s * radius + centre[0];
            p[-1] = (float)cosf(angle) * radius + centre[1];
            p[0] = centre[2];
            p += 3;
        } while (++i < count);
    }
}

struct SphereCount
{
    int value;
};
static __forceinline SphereCount SphereDoubleCount(int count)
{
    SphereCount result = {count * 2};
    return result;
}

// FUNCTION: 0x00555930
void __cdecl BuildSphereMesh(const Math::Vector4f *centre, float radius, int slices, float **outVertices,
                             int *outVertexCount, unsigned short **outIndices, int *outIndexCount)
{
    int rings = slices / 2;
    if (rings % 2 == 0)
        ++rings;

    int nv = rings * slices;
    int vertexCount = nv + 2;
    SphereCount triangleCount = SphereDoubleCount(nv);
    int indexCount = triangleCount.value * 3;
    *outIndexCount = indexCount;
    *outVertexCount = vertexCount;
    *(void **)outVertices = new float[vertexCount * 3];
    *(void **)outIndices = new unsigned short[indexCount];

    float step = (float)(3.1415927410125732 / (double)rings);
    int i = 0;
    if (0 < rings)
    {
        do
        {
            float angle = (float)i * step;
            float cs = (float)cos(angle);
            Math::Vector4f offset;
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = cs * radius;
            Math::Vector4f c;
            *(__m128 *)&c = _mm_add_ps(*(__m128 *)centre, *(__m128 *)&offset);
            float sn = (float)sin(angle);
            BuildCircleVertices((float *)&c, sn * radius, slices, *outVertices + i * slices * 3);
            ++i;
        } while (i < rings);
    }

    float *p = (float *)((char *)*(void **)outVertices + nv * 0xc);
    float *cf = (float *)centre;
    p[0] = cf[0];
    p[1] = cf[1];
    p[2] = radius + cf[2];
    p[3] = cf[0];
    p[4] = cf[1];
    p[5] = cf[2] - radius;
    for (int i = 0; i < slices; ++i)
    {
        unsigned short current = (unsigned short)i;
        (*outIndices)[i * 3] = current;
        int next = (i + 1) % slices;
        (*outIndices)[i * 3 + 1] = next;
        (*outIndices)[i * 3 + 2] = slices * rings;
        for (int j = 0; j < rings - 1; ++j)
        {
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6] = next + ((unsigned short)j + 1) * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 1] = current + (unsigned short)j * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 2] = current + ((unsigned short)j + 1) * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 3] = next + ((unsigned short)j + 1) * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 4] = next + (unsigned short)j * slices;
            (*outIndices)[slices * 3 + j * slices * 6 + i * 6 + 5] = current + (unsigned short)j * slices;
        }
        (*outIndices)[(rings * 2 - 1) * slices * 3 + i * 3] = next + (rings - 1) * slices;
        (*outIndices)[(unsigned int)((rings * 2 - 1) * slices * 3 + i * 3) + 1] = current + (rings - 1) * slices;
        (*outIndices)[(rings * 2 - 1) * slices * 3 + i * 3 + 2] = slices * rings + 1;
    }
}

// FUNCTION: 0x00555C40
unsigned int __fastcall PackColorARGB(const Math::Vector4f *color)
{
    unsigned int a = (unsigned int)(color->w * 255.0);
    unsigned int r = (unsigned int)(color->x * 255.0);
    unsigned int g = (unsigned int)(color->y * 255.0);
    unsigned int b = (unsigned int)(color->z * 255.0);
    return (((((a << 8) | r) << 8) | g) << 8) | b;
}

// FUNCTION: 0x00555D30
void __cdecl SetNodeTreeFloatParameter(ObjectNode *node, const ECBase::ECString &name, float value)
{
    ObjectNode *n = node;
    if (n->materialInstance != 0)
    {
        n->materialInstance->SetFloatParameter((void *)&name, &value, false);
    }
    for (unsigned i = 0; i < n->children.size(); ++i)
    {
        SetNodeTreeFloatParameter(n->children[i], name, value);
    }
}

static __forceinline void SetNamedFloat(const ECBase::ECString &name, Graphics::IBaseObject *object, float value)
{
    Object *owner = static_cast<Object *>(object);
    ObjectNode *node = owner->rootNode;
    SetNodeTreeFloatParameter(node, name, value);
}

// FUNCTION: 0x00555DA0
void __cdecl SetPointSize(Graphics::IBaseObject *object, float size)
{
    SetNamedFloat("pointsize", object, size);
}

// FUNCTION: 0x00555E30
void __cdecl SetScreenSpace(Graphics::IBaseObject *object, bool screenSpace)
{
    float value = screenSpace ? 1.0f : 0.0f;
    SetNamedFloat("screenspace", object, value);
}

// FUNCTION: 0x00555ED0
void __cdecl SetNodeTreeParameter(ObjectNode *node, void *name, void *value)
{
    ObjectNode *n = node;
    if (n->materialInstance != 0)
        n->materialInstance->SetParameter(name, value, 0);
    for (unsigned i = 0; i < n->children.size(); ++i)
    {
        SetNodeTreeParameter(n->children[i], name, value);
    }
}

// FUNCTION: 0x00555F40
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint *node, const ECBase::ECString &name)
{
    static_cast<ObjectNodeMeshBlueprint *>(node)->materialName = name;
    for (unsigned i = 0; i < node->children.size(); ++i)
        SetNodeTreeMaterialName(node->children[i], name);
}

static __forceinline void SetNamedParameter(const ECBase::ECString &name, Graphics::IBaseObject *object, void *value)
{
    Object *owner = static_cast<Object *>(object);
    SetNodeTreeParameter(owner->rootNode, const_cast<ECBase::ECString *>(&name), value);
}

// From src/Rendering/0x00555FC0_GraphicsStructures_AddNodeTreeRenderFlags.cpp
// FUNCTION: 0x00555FC0
void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags)
{
    if (node != 0)
    {
        Graphics::IRenderableNode *r = node->vf2C();
        if (r != 0)
        {
            unsigned int old = r->flags;
            r->flags = old | flags;
            if ((old | flags) != old)
                r->SyncUmbraProperties(old);
        }
        for (unsigned int i = 0; i < node->children.size(); ++i)
        {
            AddNodeTreeRenderFlags(node->children[i], flags);
        }
    }
}

// FUNCTION: 0x00556050
void __cdecl SetPrimitiveMaterialFlags(bool wireframe, bool flagB)
{
    g_primitiveMaterialW = wireframe;
    g_primitiveMaterialNoD = flagB;
    ECBase::ECString name(GetPrimitiveMaterial(wireframe, flagB, false));
    SetNodeTreeMaterialName(g_primitiveBoxMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveConeMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveCylinderMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveCapsuleMesh.Get()->rootNodeBlueprint, name);
    SetNodeTreeMaterialName(g_primitiveSphereMesh.Get()->rootNodeBlueprint, name);
}

// FUNCTION: 0x00556170
void __cdecl SetColor(Graphics::IBaseObject *object, void *color)
{
    SetNamedParameter("color", object, color);
}

// FUNCTION: 0x00556250
void __cdecl SetNodeTreeMaterial(void *node, void *materialName)
{
    ObjectNode *n = static_cast<ObjectNode *>(node);
    Graphics::MaterialObjectInstance *mat = n->materialInstance;
    if (mat != 0)
    {
        Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectManager::Handle local = mgr->GetObject(materialName);
        n->materialInstance->SetMaterialObject(&local);
    }
    unsigned int i = 0;
    for (; i < (unsigned int)n->children.size(); ++i)
    {
        ObjectNode *&child = n->children[i];
        SetNodeTreeMaterial(child, materialName);
    }
}

// FUNCTION: 0x00556330
void __cdecl SetPrimitiveMaterial(Graphics::IBaseObject *object, bool wireframe, bool depthFlag)
{
    static const double s_opaqueAlphaThreshold = 0.9999990000000025;
    ECBase::ECString name(GetPrimitiveMaterial(wireframe, depthFlag, false));
    Object *owner = static_cast<Object *>(object);
    SetNodeTreeMaterial(owner->rootNode, &name);
    unsigned int flags = 0;
    if (g_primitiveMaterialNoD == 0)
    {
        flags = 0x80;
    }
    if (g_primitiveAlpha < s_opaqueAlphaThreshold)
    {
        flags = flags | 0x40;
    }
    ObjectNode *node = static_cast<Object *>(object)->rootNode;
    AddNodeTreeRenderFlags(node, flags);
}

// FUNCTION: 0x005568C0
Graphics::Batch *__cdecl CreateSphereDeviceMesh(const Math::Vector4f *centre, float radius, int segments)
{
    float *verts = 0;
    unsigned short *indices = 0;
    int vcount = 0;
    int icount = 0;
    BuildSphereMesh(centre, radius, segments, &verts, &vcount, &indices, &icount);
    VertexElement *elems = new VertexElement[2];
    int vbCount = (int)vcount;
    float *vbData = verts;
    elems[1].stream = -1;
    elems[0].stream = 0;
    elems[0].usage = 0;
    elems[0].type = 2;
    elems[0].method = 0;
    elems[0].offset = 0;
    elems[0].usageIndex = 0;
    Graphics::RenderStream *vb = g_primitiveGraphicsDriver->CreateVertexStream(vbData, vbCount * 12, 2, 1, 0, 0);
    g_primitiveSphereVertexBuffer = vb;
    D3DDriver::VertexStreamBinding ref;
    ref.offset = 0;
    ref.number = 0;
    ref.stride = 12;
    ref.stream = static_cast<D3DDriver::D3DVertexStreamDriver *>(vb);
    ECBase::ECDynArray<D3DDriver::VertexStreamBinding> vbs(0);
    vbs.push_back(ref);
    g_primitiveSphereIndexBuffer = g_primitiveGraphicsDriver->CreateIndexStream(indices, icount * 2, 2, 0);
    Graphics::Batch *mesh = g_primitiveGraphicsDriver->CreateIndexedBatch(g_primitiveSphereIndexBuffer, &vbs, icount, 0,
                                                                          0, 0, 0, elems, vbCount, 0, 0);
    delete[] vbData;
    delete[] indices;
    return mesh;
}

// FUNCTION: 0x00556A40
Graphics::Batch *__cdecl CreateBoxDeviceMesh(void *volatile corner0, void *corner1)
{
    static float s_corners[24];
    static int s_guard;
    static unsigned short s_boxIndices[36] = {0, 2, 5, 0, 5, 3, 1, 7, 4, 1, 6, 7, 0, 6, 1, 0, 3, 6,
                                              2, 4, 7, 2, 7, 5, 0, 1, 4, 0, 4, 2, 3, 7, 6, 3, 5, 7};
    if ((s_guard & 1) == 0)
    {
        float *a = (float *)corner0;
        float *b = (float *)corner1;
        s_corners[0] = a[0];
        s_guard |= 1;
        s_corners[1] = a[1];
        s_corners[2] = a[2];
        s_corners[3] = b[0];
        s_corners[4] = a[1];
        s_corners[5] = a[2];
        s_corners[6] = a[0];
        s_corners[7] = b[1];
        s_corners[8] = a[2];
        s_corners[9] = a[0];
        s_corners[10] = a[1];
        s_corners[11] = b[2];
        s_corners[12] = b[0];
        s_corners[13] = b[1];
        s_corners[14] = a[2];
        s_corners[15] = a[0];
        s_corners[16] = b[1];
        s_corners[17] = b[2];
        s_corners[18] = b[0];
        s_corners[19] = a[1];
        s_corners[20] = b[2];
        s_corners[21] = b[0];
        s_corners[22] = b[1];
        s_corners[23] = b[2];
    }
    VertexElement *decl = new VertexElement[2];
    decl[0].stream = 0;
    decl[0].usage = 0;
    decl[0].type = 2;
    decl[0].method = 0;
    decl[0].offset = 0;
    decl[0].usageIndex = 0;
    decl[1].stream = -1;
    Graphics::RenderStream *vb = g_primitiveGraphicsDriver->CreateVertexStream(s_corners, 0x60, 2, 1, 0, 0);
    g_primitiveBoxVertexBuffer = vb;
    D3DDriver::VertexStreamBinding src;
    src.offset = 0;
    src.number = 0;
    src.stride = 0xc;
    src.stream = static_cast<D3DDriver::D3DVertexStreamDriver *>(vb);
    ECBase::ECDynArray<D3DDriver::VertexStreamBinding> streams(0);
    streams.push_back(src);
    Graphics::RenderStream *ib = g_primitiveGraphicsDriver->CreateIndexStream(s_boxIndices, 0x48, 2, 0);
    g_primitiveBoxIndexBuffer = ib;
    Graphics::Batch *result =
        g_primitiveGraphicsDriver->CreateIndexedBatch(ib, &streams, 0x24, 0, 0, 0, 0, decl, 8, 0, 0);
    return result;
}

// FUNCTION: 0x00556C50
void __cdecl ShutdownPrimitives()
{
    g_primitiveBoxMesh = static_cast<ObjectBlueprint *>(0);
    g_primitiveConeMesh = static_cast<ObjectBlueprint *>(0);
    g_primitiveCylinderMesh = static_cast<ObjectBlueprint *>(0);
    g_primitiveCylinderMesh = static_cast<ObjectBlueprint *>(0);
    g_primitiveCapsuleMesh = static_cast<ObjectBlueprint *>(0);
    g_primitiveSphereMesh = static_cast<ObjectBlueprint *>(0);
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

// FUNCTION: 0x00556D50
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildTriangleMeshBlueprint(
    const Vector3f *lineVerts, unsigned int lineVertCount, const Vector3f *triVerts, int triVertCount,
    const Math::Vector4f *triColor, const Math::Vector4f *lineColor)
{
    struct Vertex
    {
        Vector3 pos;
        unsigned int color;
    };
    unsigned int triCount = (unsigned int)triVertCount / 3;
    unsigned int vbSize = (lineVertCount + triVertCount) * sizeof(Vertex);
    Vertex *verts = (Vertex *)_alloca(vbSize);
    if (verts == 0)
    {
        return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
    }

    for (int i = 0; i < triVertCount; ++i)
    {
        memcpy((void *)(&verts[i].pos), &triVerts[i].x, sizeof(Vector3));
        verts[i].color = PackColorARGB(triColor);
    }

    for (unsigned int i = 0; i < lineVertCount; ++i)
    {
        memcpy((void *)(&verts[triVertCount + i].pos), &lineVerts[i].x, sizeof(Vector3));
        verts[triVertCount + i].color = PackColorARGB(lineColor);
    }

    unsigned int ibSize = (triCount * 3 + lineVertCount + 1) * 4;
    unsigned int *indices = (unsigned int *)_alloca(ibSize);
    if (indices == 0)
    {
        return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
    }

    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh((int)g_primitiveGraphicsDriver));
    mesh.Get()->indexFormat = 1;

    for (int i = 0; i < triVertCount; ++i)
    {
        indices[i] = i;
    }
    for (unsigned int i = 0; i < lineVertCount; ++i)
    {
        indices[triCount * 3 + i] = triVertCount + i;
    }
    indices[triCount * 3 + lineVertCount] = triVertCount;

    mesh.Get()->deviceBuffer0 = g_primitiveGraphicsDriver->CreateVertexStream(verts, vbSize, 2, 1, false, false);
    mesh.Get()->deviceBuffer1 = g_primitiveGraphicsDriver->CreateIndexStream(indices, ibSize, 2, 1);
    mesh.Get()->name = "Primitive";
    mesh.Get()->version = 1;
    mesh.Get()->ownsDeviceBuffers = (int)g_primitiveGraphicsDriver;

    MeshChunk *fillChunk = new MeshChunk;
    fillChunk->name = mesh.Get()->name + L"Fill";
    fillChunk->vertexSize = 16;
    fillChunk->storedVertexCount = triCount;
    fillChunk->indexCount = triCount * 3;
    fillChunk->primitiveType = 0;
    fillChunk->indexFormat = 1;
    fillChunk->baseVertex = 0;
    fillChunk->vertexByteOffset = 0;
    fillChunk->startIndex = 0;
    fillChunk->vertexCount = triVertCount;
    fillChunk->vertexElements = new VertexElement[3];
    fillChunk->vertexElements[0].stream = 0;
    fillChunk->vertexElements[0].offset = 0;
    fillChunk->vertexElements[0].type = 2;
    fillChunk->vertexElements[0].usage = 0;
    fillChunk->vertexElements[0].usageIndex = 0;
    fillChunk->vertexElements[0].method = 0;
    fillChunk->vertexElements[1].stream = 0;
    fillChunk->vertexElements[1].offset = 12;
    fillChunk->vertexElements[1].type = 4;
    fillChunk->vertexElements[1].usage = 10;
    fillChunk->vertexElements[1].usageIndex = 0;
    fillChunk->vertexElements[1].method = 0;
    fillChunk->vertexElements[2].stream = -1;
    mesh.Get()->chunks.push_back(fillChunk);

    MeshChunk *lineChunk = new MeshChunk;
    lineChunk->name = mesh.Get()->name + L"Line";
    lineChunk->vertexSize = 16;
    lineChunk->storedVertexCount = lineVertCount;
    lineChunk->indexCount = lineVertCount;
    lineChunk->primitiveType = 4;
    lineChunk->indexFormat = 1;
    lineChunk->baseVertex = 0;
    lineChunk->vertexByteOffset = 0;
    lineChunk->startIndex = triCount * 3;
    lineChunk->vertexCount = triVertCount * 2;
    lineChunk->vertexElements = new VertexElement[3];
    lineChunk->vertexElements[0].stream = 0;
    lineChunk->vertexElements[0].offset = 0;
    lineChunk->vertexElements[0].type = 2;
    lineChunk->vertexElements[0].usage = 0;
    lineChunk->vertexElements[0].usageIndex = 0;
    lineChunk->vertexElements[0].method = 0;
    lineChunk->vertexElements[1].stream = 0;
    lineChunk->vertexElements[1].offset = 12;
    lineChunk->vertexElements[1].type = 4;
    lineChunk->vertexElements[1].usage = 10;
    lineChunk->vertexElements[1].usageIndex = 0;
    lineChunk->vertexElements[1].method = 0;
    lineChunk->vertexElements[2].stream = -1;
    mesh.Get()->chunks.push_back(lineChunk);

    Multithreading::SynchSafePointer<ObjectBlueprint> result(new ObjectBlueprint);

    ObjectNodeMeshBlueprint *fillNode = new ObjectNodeMeshBlueprint;
    fillNode->name = mesh.Get()->name + L"Fill";
    fillNode->name2 = mesh.Get()->name + L"Fill";
    fillNode->boundingShape = fillChunk;
    fillNode->vertexCount = triVertCount;
    const wchar_t *mat = GetPrimitiveMaterial(false, false, false);
    fillNode->materialName.Assign(mat);

    ObjectNodeMeshBlueprint *lineNode = new ObjectNodeMeshBlueprint;
    lineNode->name = mesh.Get()->name + L"Line";
    lineNode->name2 = mesh.Get()->name + L"Line";
    lineNode->boundingShape = lineChunk;
    lineNode->vertexCount = triVertCount;
    lineNode->materialName.Assign(mat);
    lineNode->children.push_back(fillNode);

    result.Get()->name = mesh.Get()->name;
    const ECBase::ECString &meshName = mesh.Get()->name;
    ECBase::ECDynArray<ECBase::ECString> &names = result.Get()->meshNames;
    names.push_back(meshName);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > *meshes = &result.Get()->meshes;
    meshes->push_back(mesh);
    result.Get()->rootNodeBlueprint = lineNode;
    result.Get()->readerWord = reinterpret_cast<unsigned int>(g_primitiveGraphicsDriver);
    result.Get()->isReady = 1;
    return result;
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
        float *center = &centre.x;
        rings = g_primitiveSegments / 2;
        if (rings % 2 == 0)
            ++rings;
        vertexCount = (rings + 2) * g_primitiveSegments + 2;
        triangleCount = (2 * rings + 2) * g_primitiveSegments;
        vertices = new float[vertexCount * 3];
        indices = new unsigned short[triangleCount * 3];
        float step = (float)(3.1415927410125732 / (rings + 1));
        float angle = step;
        for (int i = 0; i < rings; ++i)
        {
            float radius = (float)sin(angle);
            center[2] = (float)cos(angle);
            BuildCircleVertices(center, radius, g_primitiveSegments, vertices + i * g_primitiveSegments * 3);
            angle += step;
        }
        vertices[g_primitiveSegments * rings * 3] = 0;
        vertices[g_primitiveSegments * rings * 3 + 1] = 0;
        vertices[g_primitiveSegments * rings * 3 + 2] = 1;
        vertices[(g_primitiveSegments * rings + 1) * 3] = 0;
        vertices[g_primitiveSegments * rings * 3 + 4] = 0;
        vertices[g_primitiveSegments * rings * 3 + 5] = -1;
        center[2] = 0;
        BuildCircleVertices(center, 1, g_primitiveSegments, vertices + (g_primitiveSegments * rings + 2) * 3);
        center[2] = 1;
        BuildCircleVertices(center, 1, g_primitiveSegments,
                            vertices + (rings * g_primitiveSegments + g_primitiveSegments + 2) * 3);
        for (int j = 0; j < g_primitiveSegments; ++j)
        {
            indices[j * 3] = (unsigned short)j;
            int next = j + 1;
            indices[j * 3 + 1] = next % g_primitiveSegments;
            indices[j * 3 + 2] = rings * g_primitiveSegments;
            for (int k = 0; k < rings - 1; ++k)
            {
                int row = (unsigned short)k;
                int nextRow = row + 1;
                indices[((k * 2 + 1) * g_primitiveSegments + j * 2) * 3] =
                    next % g_primitiveSegments + nextRow * g_primitiveSegments;
                indices[((k * 2 + 1) * g_primitiveSegments + j * 2) * 3 + 1] =
                    row * g_primitiveSegments + (unsigned short)j;
                indices[((k * 2 + 1) * g_primitiveSegments + j * 2) * 3 + 2] =
                    nextRow * g_primitiveSegments + (unsigned short)j;
                indices[((k * 2 + 1) * g_primitiveSegments + 1 + j * 2) * 3] =
                    next % g_primitiveSegments + nextRow * g_primitiveSegments;
                indices[((k * 2 + 1) * g_primitiveSegments + j * 2) * 3 + 4] =
                    next % g_primitiveSegments + row * g_primitiveSegments;
                indices[((k * 2 + 1) * g_primitiveSegments + j * 2) * 3 + 5] =
                    row * g_primitiveSegments + (unsigned short)j;
            }
            indices[((rings * 2 - 1) * g_primitiveSegments + j) * 3] =
                next % g_primitiveSegments + (rings - 1) * g_primitiveSegments;
            indices[((rings * 2 - 1) * g_primitiveSegments + j) * 3 + 1] =
                (rings - 1) * g_primitiveSegments + (unsigned short)j;
            indices[((rings * 2 - 1) * g_primitiveSegments + j) * 3 + 2] = rings * g_primitiveSegments + 1;
            indices[(g_primitiveSegments * rings + j) * 6] =
                next % g_primitiveSegments + 2 + (rings + 1) * g_primitiveSegments;
            indices[(g_primitiveSegments * rings + j) * 6 + 1] =
                (rings + 1) * g_primitiveSegments + 2 + (unsigned short)j;
            indices[(g_primitiveSegments * rings + j) * 6 + 2] = rings * g_primitiveSegments + 2 + (unsigned short)j;
            indices[(g_primitiveSegments * rings + j) * 6 + 3] =
                next % g_primitiveSegments + 2 + (rings + 1) * g_primitiveSegments;
            indices[(g_primitiveSegments * rings + j) * 6 + 4] = rings * g_primitiveSegments + 2 + (unsigned short)j;
            indices[(g_primitiveSegments * rings + j) * 6 + 5] =
                next % g_primitiveSegments + 2 + rings * g_primitiveSegments;
        }
    }
    float *packed = new float[vertexCount * 4];
    union {
        unsigned color;
        float f;
    } colour;
    colour.color = ~0u;
    for (int n = 0; n < vertexCount; ++n)
    {
        packed[n * 4] = vertices[n * 3];
        packed[n * 4 + 1] = vertices[n * 3 + 1];
        packed[n * 4 + 2] = vertices[n * 3 + 2];
        packed[n * 4 + 3] = colour.f;
    }
    Multithreading::SynchSafePointer<Mesh> mesh(new Mesh((int)g_primitiveGraphicsDriver));
    mesh.Get()->indexFormat = 0;
    mesh.Get()->deviceBuffer0 = g_primitiveGraphicsDriver->CreateVertexStream(packed, vertexCount * 16, 2, 1, 0, 0);
    mesh.Get()->deviceBuffer1 =
        g_primitiveGraphicsDriver->CreateIndexStream(indices, triangleCount * 6, 2, mesh.Get()->indexFormat);
    delete[] vertices;
    delete[] indices;
    delete[] packed;
    mesh.Get()->name.Assign(L"Primitive");
    mesh.Get()->version = 1;
    mesh.Get()->ownsDeviceBuffers = (int)g_primitiveGraphicsDriver;

    MeshChunk *bottomChunk = new MeshChunk;
    bottomChunk->name = mesh.Get()->name;
    bottomChunk->vertexSize = 16;
    bottomChunk->storedVertexCount = g_primitiveSegments * rings;
    bottomChunk->indexCount = g_primitiveSegments * rings * 3;
    bottomChunk->primitiveType = 0;
    bottomChunk->indexFormat = 0;
    bottomChunk->baseVertex = 0;
    bottomChunk->vertexByteOffset = 0;
    bottomChunk->startIndex = 0;
    bottomChunk->vertexCount = vertexCount;
    bottomChunk->vertexElements = new VertexElement[3];
    bottomChunk->vertexElements[0].stream = 0;
    bottomChunk->vertexElements[0].offset = 0;
    bottomChunk->vertexElements[0].type = 2;
    bottomChunk->vertexElements[0].usage = 0;
    bottomChunk->vertexElements[0].usageIndex = 0;
    bottomChunk->vertexElements[0].method = 0;
    bottomChunk->vertexElements[1].stream = 0;
    bottomChunk->vertexElements[1].offset = 12;
    bottomChunk->vertexElements[1].type = 4;
    bottomChunk->vertexElements[1].usage = 10;
    bottomChunk->vertexElements[1].usageIndex = 0;
    bottomChunk->vertexElements[1].method = 0;
    bottomChunk->vertexElements[2].stream = -1;

    MeshChunk *topChunk;
    {
        topChunk = new MeshChunk;

        topChunk->name = mesh.Get()->name;
        topChunk->vertexSize = 16;
        topChunk->storedVertexCount = g_primitiveSegments * rings;
        topChunk->indexCount = g_primitiveSegments * rings * 3;
        topChunk->primitiveType = 0;
        topChunk->indexFormat = 0;
        topChunk->baseVertex = 0;
        topChunk->vertexByteOffset = 0;
        topChunk->startIndex = g_primitiveSegments * rings * 3;
        topChunk->vertexCount = vertexCount;
        topChunk->vertexElements = new VertexElement[3];
        topChunk->vertexElements[0].stream = 0;
        topChunk->vertexElements[0].offset = 0;
        topChunk->vertexElements[0].type = 2;
        topChunk->vertexElements[0].usage = 0;
        topChunk->vertexElements[0].usageIndex = 0;
        topChunk->vertexElements[0].method = 0;
        topChunk->vertexElements[1].stream = 0;
        topChunk->vertexElements[1].offset = 12;
        topChunk->vertexElements[1].type = 4;
        topChunk->vertexElements[1].usage = 10;
        topChunk->vertexElements[1].usageIndex = 0;
        topChunk->vertexElements[1].method = 0;
        topChunk->vertexElements[2].stream = -1;
        mesh.Get()->chunks.push_back(topChunk);
    }

    MeshChunk *tubeChunk;
    {
        tubeChunk = new MeshChunk;

        tubeChunk->name = mesh.Get()->name;
        tubeChunk->vertexSize = 16;
        tubeChunk->storedVertexCount = g_primitiveSegments * 2;
        tubeChunk->indexCount = g_primitiveSegments * 6;
        tubeChunk->primitiveType = 0;
        tubeChunk->indexFormat = 0;
        tubeChunk->baseVertex = 0;
        tubeChunk->vertexByteOffset = 0;
        tubeChunk->startIndex = g_primitiveSegments * rings * 6;
        tubeChunk->vertexCount = vertexCount;
        tubeChunk->vertexElements = new VertexElement[3];
        tubeChunk->vertexElements[0].stream = 0;
        tubeChunk->vertexElements[0].offset = 0;
        tubeChunk->vertexElements[0].type = 2;
        tubeChunk->vertexElements[0].usage = 0;
        tubeChunk->vertexElements[0].usageIndex = 0;
        tubeChunk->vertexElements[0].method = 0;
        tubeChunk->vertexElements[1].stream = 0;
        tubeChunk->vertexElements[1].offset = 12;
        tubeChunk->vertexElements[1].type = 4;
        tubeChunk->vertexElements[1].usage = 10;
        tubeChunk->vertexElements[1].usageIndex = 0;
        tubeChunk->vertexElements[1].method = 0;
        tubeChunk->vertexElements[2].stream = -1;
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
        Math::Vector4f translation;
        translation.x = 0.0f;
        translation.y = 0.0f;
        translation.z = 1.0f;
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
    std::vector<ECBase::ECString> *meshNames = &result.Get()->meshNames;
    meshNames->push_back(meshName);
    std::vector<Multithreading::SynchSafePointer<Mesh> > *meshes = &result.Get()->meshes;
    meshes->push_back(mesh);
    result.Get()->rootNodeBlueprint = root;
    result.Get()->readerWord = reinterpret_cast<unsigned>(g_primitiveGraphicsDriver);
    result.Get()->isReady = 1;
    return result;
}

static __forceinline unsigned int PackColorComponents(float a, float r, float g, float b)
{
    int ia = DAO_FloatToInt(a);
    int ir = DAO_FloatToInt(r);
    int ig = DAO_FloatToInt(g);
    int ib = DAO_FloatToInt(b);
    return ((((ir & 0xff) | (ia << 8)) << 8 | (ig & 0xff)) << 8) | (ib & 0xff);
}

// FUNCTION: 0x00558A20
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreatePrimitiveMesh(int type, float *positions,
                                                                              int vertexCount, unsigned short *indices,
                                                                              int indexCount)
{
    unsigned int *colors = new unsigned int[vertexCount];
    for (int i = 0; i < vertexCount; ++i)
        colors[i] = PackColorComponents(255.0f, 255.0f, 255.0f, 255.0f);
    Multithreading::SynchSafePointer<ObjectBlueprint> result =
        BuildPrimitiveBlueprint(type, reinterpret_cast<Vector3 *>(positions), reinterpret_cast<float *>(colors),
                                vertexCount, indices, indexCount);
    delete[] colors;
    return result;
}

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
    result.Get()->isReady = 1;
    return result;
}

// FUNCTION: 0x00558AF0
Multithreading::SynchSafePointer<ObjectBlueprint> CreateBoxMesh()
{
    static float s_boxVertices[24] = {0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                      1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    static unsigned short s_boxIndices[36] = {0, 2, 5, 0, 5, 3, 1, 7, 4, 1, 6, 7, 0, 6, 1, 0, 3, 6,
                                              2, 4, 7, 2, 7, 5, 0, 1, 4, 0, 4, 2, 3, 7, 6, 3, 5, 7};
    return CreatePrimitiveMesh(0, s_boxVertices, 8, s_boxIndices, 36);
}

#pragma optimize("y", off)
#pragma optimize("y", off)
// FUNCTION: 0x00558B20
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateConeMesh()
{
    int vertexCount = g_primitiveSegments + 2;
    int indexCount = g_primitiveSegments * 2;
    float *vertices = new float[vertexCount * 3];
    unsigned short *indices = new unsigned short[indexCount * 3];
    indexCount *= 3;
    Math::Vector4f centre;
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 0.0f;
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
            p[0] = (unsigned short)(next % g_primitiveSegments);
            p[1] = (unsigned short)i;
            p[2] = (unsigned short)g_primitiveSegments;
            indices[(g_primitiveSegments + i) * 3] = (unsigned short)i;
            indices[(g_primitiveSegments + i) * 3 + 1] = (unsigned short)((i + 1) % g_primitiveSegments);
            indices[(g_primitiveSegments + i) * 3 + 2] = (unsigned short)(g_primitiveSegments + 1);
            ++i;

        } while (i < g_primitiveSegments);
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
    delete[] vertices;
    delete[] indices;
    return result;
}
#pragma optimize("y", on)

#pragma optimize("y", off)
// FUNCTION: 0x00558D20
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCylinderMesh()
{
    int vertexCount = g_primitiveSegments * 2 + 2;
    int indexCount = g_primitiveSegments * 4;
    float *vertices = new float[vertexCount * 3];
    unsigned short *indices = new unsigned short[indexCount * 3];
    indexCount *= 3;
    Math::Vector4f centre;
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 0.0f;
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
            indices[i * 3 + 1] = (unsigned short)(g_primitiveSegments * 2);
            indices[i * 3 + 2] = (unsigned short)((int)(i + 1) % g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 3] =
                (unsigned short)((int)(i + 1) % g_primitiveSegments + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 3 + 1] = (unsigned short)(g_primitiveSegments * 2 + 1);
            indices[(i + g_primitiveSegments) * 3 + 2] = (unsigned short)(i + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 6] =
                (unsigned short)((int)(i + 1) % g_primitiveSegments + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 6 + 1] = (unsigned short)(g_primitiveSegments + i);
            indices[(i + g_primitiveSegments) * 6 + 2] = i;
            indices[(i + g_primitiveSegments) * 6 + 3] =
                (unsigned short)((int)(i + 1) % g_primitiveSegments + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 6 + 4] = i;
            indices[(i + g_primitiveSegments) * 6 + 5] = (unsigned short)((int)(i + 1) % g_primitiveSegments);
            ++i;
        } while ((int)i < g_primitiveSegments);
    }
    Multithreading::SynchSafePointer<ObjectBlueprint> result(0);
    result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
    delete[] vertices;
    delete[] indices;
    return result;
}
#pragma optimize("y", on)

// FUNCTION: 0x00558FE0
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateSphereMesh()
{
    Math::Vector4f centre;
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 0.0f;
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
#pragma optimize("y", on)

// FUNCTION: 0x005590E0
void __cdecl InitializePrimitives(Graphics::GraphicsDriver *device, int a, int segments)
{
    g_primitiveGraphicsDriver = device;
    g_primitiveSegments = segments;
    g_primitiveBoxMesh.operator=(CreateBoxMesh());
    g_primitiveConeMesh.operator=(CreateConeMesh());
    g_primitiveCylinderMesh.operator=(CreateCylinderMesh());
    g_primitiveCapsuleMesh.operator=(CreateCapsuleMesh());
    g_primitiveSphereMesh.operator=(CreateSphereMesh());

    __declspec(align(16)) float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;

    g_primitiveColor.Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(v));
    g_primitiveMaterialText = 0;
    g_primitiveMaterialNoD = 1;
    g_primitiveMaterialW = 0;
    g_primitiveDebugScene = a;
}

// FUNCTION: 0x00559260
void *__cdecl CreateBoxPrimitive(const Math::Vector4f *corner, const Math::Vector4f *size, bool physics, int ownerId,
                                 bool flagA, bool flagB, float lifetime)
{
    Object *obj;
    const Math::Vector4f *__restrict lc = corner;
    const Math::Vector4f *__restrict ls = size;
    if (physics)
    {
        __m128 diff = _mm_sub_ps(_mm_load_ps(&ls->x), lc->v);
        Physics::RigidBodyPrototype *rb =
            Physics::MakeBoxBodyPrototype(&HalfOf(diff), &HalfOf(diff), &Math::VectorUA4f(true));
        rb->density = lifetime;
        rb->bodyType = (flagB == false);
        rb->collisionResponseEnabled = flagA;
        rb->SetName(L"CubePrimitive");
        ECBase::ECDynArray<Physics::ShapePrototype *> shapes(rb->shapes);
        ShapeRange range = GetShapes(&shapes);
        for (Physics::ShapePrototype **p = range.first; p != range.last; ++p)
            SetShapeOwner(*p, ownerId);
        Multithreading::SynchSafePointer<ObjectBlueprint> mesh = CreateBoxMesh();
        mesh.Get()->rootNodeBlueprint->physicsDescription = reinterpret_cast<PhysicsDescription *>(rb);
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
    obj->rootNode->localScale.v = _mm_sub_ps(_mm_load_ps(&ls->x), _mm_load_ps(&lc->x));
    obj->rootNode->restTranslation.v = corner->v;
    Graphics::IBaseObject *iface = static_cast<Graphics::IBaseObject *>(obj);
    SetColor(iface, &g_primitiveColor);
    SetScreenSpace(iface, g_primitiveMaterialText);
    SetPrimitiveMaterial(iface, g_primitiveMaterialW, g_primitiveMaterialNoD);
    return iface;
}

static __forceinline Physics::RigidBodyPrototype *RigidBodyOf(
    Multithreading::SynchSafePointer<ObjectBlueprint> &blueprint)
{
    return reinterpret_cast<Physics::RigidBodyPrototype *>(blueprint.Get()->rootNodeBlueprint->physicsDescription);
}

// FUNCTION: 0x00559620
Graphics::IBaseObject *__cdecl CreateTriangleMeshPrimitive(int primitiveType, std::vector<float> *pointVector,
                                                           ECBase::ECDynArray<unsigned> *colours, bool physics)
{
    std::vector<float> *points = pointVector;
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
            int a = DAO_FloatToInt(255.0f), r = DAO_FloatToInt(255.0f), g = DAO_FloatToInt(255.0f),
                b = DAO_FloatToInt(255.0f);
            (*values)[i] = (((((unsigned(a) << 8) | (r & 255)) << 8) | (g & 255)) << 8) | (b & 255);
        }
    }
    else
        values = colours;
    if (primitiveType == 5)
    {
        indexCount = count + 1;
        indices = new unsigned short[indexCount];
        for (unsigned short i = 0; i < count; ++i)
            indices[i] = i;
        indices[count] = 0;
    }
    else if (primitiveType != 6)
    {
        indexCount = count;
        indices = new unsigned short[indexCount];
        for (unsigned short i = 0; i < count; ++i)
            indices[i] = i;
    }
    int topology = s_primitiveTopologies[primitiveType];
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint(0);
    unsigned *colorData = PrimitiveData(values);
    float *pointData = PrimitiveData(points);
    blueprint = BuildPrimitiveBlueprint(topology, reinterpret_cast<Vector3 *>(pointData),
                                        reinterpret_cast<float *>(colorData), count, indices, indexCount);
    if (physics)
    {
        Physics::MeshShapePrototype *mesh = new Physics::MeshShapePrototype;
        mesh->meshFlags |= 2;
        mesh->indexSizeBytes = 2;
        mesh->vertexCount = count;
        mesh->triangleCount = indexCount / 3;
        mesh->vertexStrideBytes = 12;
        mesh->vertices = PrimitiveData(points);
        mesh->triangleIndices = indices;
        mesh->SetMesh(new Physics::MemoryStream);
        Physics::PhysicsManager *manager = Physics::PhysicsManager::Get();
        manager->CookTriangleMesh(mesh, mesh->GetMesh());
        blueprint.Get()->rootNodeBlueprint->physicsDescription =
            reinterpret_cast<PhysicsDescription *>(new Physics::RigidBodyPrototype);
        reinterpret_cast<Physics::RigidBodyPrototype *>(blueprint.Get()->rootNodeBlueprint->physicsDescription)
            ->AddShape(mesh);
        {
            Physics::RigidBodyPrototype *body = RigidBodyOf(blueprint);
            body->bodyType = 2;
        }
        {
            Physics::RigidBodyPrototype *body = RigidBodyOf(blueprint);
            body->collisionResponseEnabled = false;
        }
        {
            Physics::RigidBodyPrototype *body = RigidBodyOf(blueprint);
            body->collisionResponseEnabled = false;
        }
        reinterpret_cast<Physics::RigidBodyPrototype *>(blueprint.Get()->rootNodeBlueprint->physicsDescription)
            ->SetName(L"TriangleMeshPrimitive");
    }
    delete[] indices;
    if (colours != values)
        delete values;
    Object *instance = blueprint.Get()->Instantiate(
        "Primitive", -1, -1, 0, ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    SetColor(static_cast<Graphics::IBaseObject *>(instance), &g_primitiveColor);
    SetScreenSpace(static_cast<Graphics::IBaseObject *>(instance), g_primitiveMaterialText);
    SetPointSize(static_cast<Graphics::IBaseObject *>(instance), s_primitivePointSize);
    SetPrimitiveMaterial(static_cast<Graphics::IBaseObject *>(instance), g_primitiveMaterialW, g_primitiveMaterialNoD);
    return static_cast<Graphics::IBaseObject *>(instance);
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
    Graphics::IBaseObject *base = static_cast<Graphics::IBaseObject *>(object);
    SetColor(base, &Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetPrimitiveMaterial(static_cast<Graphics::IBaseObject *>(object), g_primitiveMaterialW, g_primitiveMaterialNoD);
    return static_cast<Graphics::IBaseObject *>(object);
}

// FUNCTION: 0x00559D40
void AdvanceFrameStamp()
{
    unsigned int v = (s_frameStamp + 1) & 0xffff;
    if (v == 0)
    {
        s_frameStamp = 1;
        return;
    }
    s_frameStamp = (unsigned short)v;
}

} // namespace GraphicsStructures

// Internal helper called only from
// GraphicsStructures::MeshChunkXMLBuilder::Finish (0x00581BE0), which has
// 16-byte-aligned stack locals (so VC8 keeps ebx for stack alignment and passes
// count on the stack).

template __declspec(noinline) bool std::vector<GraphicsStructures::LightmapRecord>::empty() const;

namespace GraphicsStructures
{
} // namespace GraphicsStructures

ECBase::ECString DAT_00C31D8C(L".mor");
extern ECBase::ECString g_xmlExtension;
extern ECBase::ECString g_emptyString;
extern const unsigned int DAT_00AF046C;

__forceinline Resources::~Resources()
{
    Release();
}

static __forceinline bool MorphParseSucceeded(bool value)
{
    return value != __noop();
}

namespace GraphicsStructures
{
Multithreading::SynchSafePointer<Morph> LoadMorph(ECBase::ECString *name, Graphics::GraphicsDriver *device);
} // namespace GraphicsStructures

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c31a8c = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c31a90 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00ACF7B0 `dynamic initializer for 'DAT_00c31a8c''
// FUNCTION: 0x00ACF7C0 `dynamic initializer for 'DAT_00c31a90''
