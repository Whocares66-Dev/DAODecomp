#include "TexManager/TextureManager.h"

extern int g_terrainMaskTextureCounter;

#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "Graphics/Texture.h"
#include "Multithreading/SynchSafePointer.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"
#include "ResourceHandle.h"

// The interface-table bodies below receive the IObjectNodeTerrain subobject
// (+0x180) as "this".
static __forceinline GraphicsStructures::ObjectNodeTerrain *TerrainFromInterface(void *iface)
{
    return reinterpret_cast<GraphicsStructures::ObjectNodeTerrain *>((char *)iface - 0x180);
}

// FUNCTION: 0x005B1E90
unsigned char GraphicsStructures::ObjectNodeTerrain::SetFloatParameter(void *name, float value)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetFloatParameter(name, &value, false);
    return true;
}

// FUNCTION: 0x005B1EC0
unsigned char GraphicsStructures::ObjectNodeTerrain::SetVectorParameter(void *name, void *value)
{
    Graphics::MaterialObjectInstance *inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetParameter(name, value, 0);
    return true;
}

// FUNCTION: 0x005B1EF0
bool GraphicsStructures::ObjectNodeTerrain::SetVector4ArrayParameter(int name, void *array)
{
    Graphics::MaterialObjectInstance *inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetVector4ArrayParameter((void *)name, array, false);
    return true;
}

// FUNCTION: 0x005B1F20
bool GraphicsStructures::ObjectNodeTerrain::SetMatrixParameter(void *name, void *matrix)
{
    Graphics::MaterialObjectInstance *inst = TerrainFromInterface(this)->materialInstance;
    if (inst == 0)
        return false;
    inst->SetMatrixParameter(name, matrix, false);
    return true;
}

// FUNCTION: 0x005B1F50
void GraphicsStructures::ObjectNodeTerrain::GetMemoryFootprint(int *size, int *shared)
{
    int *s = size;
    int *h = shared;
    *s = 0;
    *h = 0;
    *s = *s + 0x470;
    int a, b;
    if (drawBatch != 0)
    {
        drawBatch->GetMemoryFootprint(&a, &b);
        *s = *s + a;
        *h = *h + b;
    }
    ObjectNode::GetMemoryFootprint(&a, &b);
    *s = *s + a;
    *h = *h + b;
}

// FUNCTION: 0x005B1FD0
GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain()
{
}

// FUNCTION: 0x005B2010
void GraphicsStructures::ObjectNodeTerrain::Render(void *context)
{
    if (mesh.target == 0)
        return;
    if (!materialInstance->IsValid())
        return;
    materialInstance->Render(GetDrawBatch(), context, (void *)unk158);
}

// FUNCTION: 0x005B2050
void *GraphicsStructures::ObjectNodeTerrain::LockVertexBuffer(unsigned int flags)
{
    ObjectNodeTerrain *self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return 0;
    void *buffer = *(void **)((char *)self->mesh.Get() + 0x2C);
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B2090
void *GraphicsStructures::ObjectNodeTerrain::LockIndexBuffer(unsigned int flags)
{
    ObjectNodeTerrain *self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return 0;
    void *buffer = *(void **)((char *)self->mesh.Get() + 0x30);
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B20D0
void GraphicsStructures::ObjectNodeTerrain::UnlockVertexBuffer()
{
    ObjectNodeTerrain *self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return;
    void *buffer = *(void **)((char *)self->mesh.Get() + 0x2C);
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2100
void GraphicsStructures::ObjectNodeTerrain::UnlockIndexBuffer()
{
    ObjectNodeTerrain *self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return;
    void *buffer = *(void **)((char *)self->mesh.Get() + 0x30);
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2130
void GraphicsStructures::ObjectNodeTerrain::SetTransform(void *sphere)
{
    ObjectNodeTerrain *self = TerrainFromInterface(this);
    self->bounds = *(Math::Sphere *)sphere;
    self->flag240 = true;
    void **block = (void **)self->umbraBlock;
    if (block != 0)
    {
        Umbra::Object *obj = (Umbra::Object *)*block;
        obj->set(7, false);
        float *f = (float *)&self->bounds;
        Math::Matrix4x4f tmp;
        Math::Matrix4x4f scaled;
        Math::Vector4f sc;
        sc.x = f[0x20 / 4];
        sc.y = f[0x20 / 4];
        sc.z = f[0x20 / 4];
        Math::Matrix4x4f::FromScale(scaled.m, &sc.x);
        tmp.row[0] = scaled.row[0];
        tmp.row[1] = scaled.row[1];
        tmp.row[2] = scaled.row[2];
        tmp.row[3] = scaled.row[3];
        tmp.m30 = f[0x10 / 4];
        tmp.m31 = f[0x14 / 4];
        tmp.m32 = f[0x18 / 4];
        Math::Matrix4x4f copy = tmp;
        obj->setObjectToCellMatrix(copy.m);
    }
}

// FUNCTION: 0x005B2210
void GraphicsStructures::ObjectNodeTerrain::CollectResourceFootprint(void *visitor)
{
    unsigned int *flags = (unsigned int *)((char *)visitor + 0x24);
    unsigned int saved = *flags;
    if (baked != 0)
        *flags = saved | 1;
    ObjectNode::CollectResourceFootprint(visitor);
    if (mesh.target != 0)
    {
        void *resource = mesh.Get();
        typedef void(__thiscall * VisitFn)(void *, void *);
        (*(VisitFn *)(*(char **)resource + 0x10))(resource, visitor);
    }
    *flags = saved;
}

// FUNCTION: 0x005B2470
Renderer::LightState *GraphicsStructures::ObjectNodeTerrain::GetLightState()
{
    return &lightState;
}

#pragma inline_depth(0)
// FUNCTION: 0x005B24A0
bool GraphicsStructures::ObjectNodeTerrain::CreateMaskTextures(int width, int height, void *nameV, void *nameA,
                                                               void *nameA2)
{
    ObjectNodeTerrain *terrain = TerrainFromInterface(this);
    if (terrain->materialInstance != 0)
    {
        terrain->maskWidth = width;
        terrain->maskHeight = height;
        ECBase::ECString text;
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d V", g_terrainMaskTextureCounter);
        Multithreading::SynchSafePointer<Graphics::Texture> hV =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, 3);
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d A", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> hA =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, 3);
        ECBase::ECString::Format(&text, L"ObjectNodeTerrain Mask %d A2", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> hA2 =
            TexManager::TextureManager::Get()->CreateTexture(text, width, height, 1, 0, 3);
        terrain->materialInstance->SetTextureParameterFromHandle(nameV, &hV);
        terrain->materialInstance->SetTextureParameterFromHandle(nameA, &hA);
        terrain->materialInstance->SetTextureParameterFromHandle(nameA2, &hA2);
        terrain->maskNameV = *(const ECBase::ECString *)nameV;
        terrain->maskNameA = *(const ECBase::ECString *)nameA;
        terrain->maskNameA2 = *(const ECBase::ECString *)nameA2;
        return true;
    }
    return false;
}
#pragma inline_depth()

// FUNCTION: 0x005B2690
void GraphicsStructures::ObjectNodeTerrain::SetMaskTexture(void *name,
                                                           Multithreading::SynchSafePointer<ResourceHandle> texture)
{
    if (texture.target != 0)
        TerrainFromInterface(this)->materialInstance->SetTextureParameterFromHandle(name, &texture);
}

template <> void std::vector<Renderer::VertexStreamEntry>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

namespace GraphicsStructures
{
unsigned int GetVertexStride(void *declaration);
}

static __forceinline Graphics::Batch *CreateTerrainBatch(
    Graphics::GraphicsDriver *driver, Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &mesh,
    ECBase::ECDynArray<Renderer::VertexStreamEntry> &streams, unsigned count, void *volatile &declaration,
    volatile unsigned &vertexCount, Graphics::Batch *previous)
{
    if (previous)
        driver->DestroyBatch(previous);
    return driver->CreateIndexedBatch(mesh.Get()->deviceBuffer1, &streams, count, 0, 0, 0, 0, declaration, vertexCount,
                                      0, true);
}

// FUNCTION: 0x005B2860
bool GraphicsStructures::ObjectNodeTerrain::CreateMesh(void *vertices, unsigned vertexCount, void *indices,
                                                       unsigned indexCount, void *declaration, int indexSize, int)
{
    Graphics::GraphicsDriver *__restrict driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (!vertices || !indices || !declaration || !driver)
        return false;

    // The terrain owns a Mesh here, as shown by its construction and both stream
    // accesses.
    Multithreading::SynchSafePointer<Mesh> &terrainMesh =
        reinterpret_cast<Multithreading::SynchSafePointer<Mesh> &>(this->mesh);
    if (terrainMesh.IsValid())
        terrainMesh.MakeWeak();
    unsigned stride = GetVertexStride(declaration);
    bool wide = vertexCount >= 0x10000;
    if (!wide && indexSize == 4)
        wide = true;
    unsigned indexStride = wide ? 4 : 2;
    unsigned triangles = vertexCount / 3;
    terrainMesh = new Mesh(reinterpret_cast<int>(driver));
    unsigned format = wide ? 1 : 0;
    volatile unsigned chunkFormat = format;
    terrainMesh.Get()->unk34 = format;
    terrainMesh.Get()->unk24 = 1;
    terrainMesh.Get()->ownsDeviceBuffers = reinterpret_cast<int>(driver);
    terrainMesh.Get()->name.Assign(L"TerrainTile");

    Graphics::VertexRenderStream *vb = driver->CreateVertexStream(vertices, stride * vertexCount, 3, 1, false, false);
    terrainMesh.Get()->deviceBuffer0 = vb;
    Graphics::IndexRenderStream *ib =
        driver->CreateIndexStream(indices, indexStride * indexCount, 2, terrainMesh.Get()->unk34);
    terrainMesh.Get()->deviceBuffer1 = ib;

    vertices = new MeshChunk;
    MeshChunk *chunk = static_cast<MeshChunk *>(vertices);
    chunk->name = terrainMesh.Get()->name;
    unsigned bytesPerVertex = static_cast<volatile unsigned &>(stride);
    unsigned triangleCount = static_cast<volatile unsigned &>(triangles);
    unsigned indexFormat = chunkFormat;
    volatile MeshChunk *fields = chunk;
    fields->vertexSize = bytesPerVertex;
    fields->unk28 = triangleCount;
    fields->indexCount = indexCount;
    fields->unk30 = 0;
    fields->indexFormat = indexFormat;
    fields->unk40 = 0;
    fields->unk44 = 0;
    fields->unk50 = 0;
    fields->vertexCount = vertexCount;
    ECBase::ECDynArray<MeshChunk *> &chunks = terrainMesh.Get()->chunks;
    chunks.push_back(reinterpret_cast<MeshChunk *const &>(vertices));

    Renderer::VertexStreamEntry stream = {terrainMesh.Get()->deviceBuffer0, 0, 0, stride};
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    this->drawBatch =
        CreateTerrainBatch(driver, terrainMesh, streams, indexCount, declaration, vertexCount, this->drawBatch);
    return true;
}

// FUNCTION: 0x005B2CC0
bool GraphicsStructures::ObjectNodeTerrain::LockMaskTextures(int *width, int *height, int *pitch, void **bitsV,
                                                             void **bitsA, void **bitsA2)
{
    Multithreading::SynchSafePointer<Graphics::Texture> s1(
        ((Graphics::MaterialObjectInstance *)*(void **)((char *)this - 0x30))
            ->GetTextureParameter((char *)this + 0x3c));
    Multithreading::SynchSafePointer<Graphics::Texture> s2(
        ((Graphics::MaterialObjectInstance *)*(void **)((char *)this - 0x30))
            ->GetTextureParameter((char *)this + 0x58));
    Multithreading::SynchSafePointer<Graphics::Texture> s3(
        ((Graphics::MaterialObjectInstance *)*(void **)((char *)this - 0x30))
            ->GetTextureParameter((char *)this + 0x74));
    if (s1.target != 0 && s2.target != 0 && s3.target != 0)
    {
        s1.Get()->Lock(width, height, pitch, bitsV);
        s2.Get()->Lock(width, height, pitch, bitsA);
        s3.Get()->Lock(width, height, pitch, bitsA2);
        return true;
    }
    return false;
}

// FUNCTION: 0x005B2E40
bool GraphicsStructures::ObjectNodeTerrain::UnlockMaskTextures()
{
    Multithreading::SynchSafePointer<Graphics::Texture> p1(
        (*(Graphics::MaterialObjectInstance **)((char *)this - 0x30))->GetTextureParameter((char *)this + 0x3c));
    Multithreading::SynchSafePointer<Graphics::Texture> p2(
        (*(Graphics::MaterialObjectInstance **)((char *)this - 0x30))->GetTextureParameter((char *)this + 0x58));
    Multithreading::SynchSafePointer<Graphics::Texture> p3(
        (*(Graphics::MaterialObjectInstance **)((char *)this - 0x30))->GetTextureParameter((char *)this + 0x74));
    if (p1.target != 0 && p2.target != 0 && p3.target != 0)
    {
        Graphics::Texture *t;
        t = p1.Get();
        t->Unlock();
        t = p2.Get();
        t->Unlock();
        t = p3.Get();
        t->Unlock();
        return true;
    }
    return false;
}
