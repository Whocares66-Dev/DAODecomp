#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "Graphics/Texture.h"
#include "Multithreading/SynchSafePointer.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "ResourceHandle.h"

// The interface-table bodies below receive the IObjectNodeTerrain subobject (+0x180) as "this".
static __forceinline GraphicsStructures::ObjectNodeTerrain* TerrainFromInterface(void* iface)
{
    return reinterpret_cast<GraphicsStructures::ObjectNodeTerrain*>((char*)iface - 0x180);
}

// FUNCTION: 0x005B1E90
unsigned char GraphicsStructures::ObjectNodeTerrain::SetFloatParameter(void* name, float value)
{
    if (materialInstance == 0)
        return false;
    materialInstance->SetFloatParameter(name, &value, false);
    return true;
}

// FUNCTION: 0x005B1EC0
unsigned char GraphicsStructures::ObjectNodeTerrain::SetVectorParameter(void* name, void* value)
{
    Graphics::MaterialObjectInstance* inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetParameter(name, value, 0);
    return true;
}

// FUNCTION: 0x005B1EF0
bool GraphicsStructures::ObjectNodeTerrain::SetVector4ArrayParameter(int name, void* array)
{
    Graphics::MaterialObjectInstance* inst = materialInstance;
    if (inst == 0)
        return false;
    inst->SetVector4ArrayParameter((void*)name, array, false);
    return true;
}

// FUNCTION: 0x005B1F20
bool GraphicsStructures::ObjectNodeTerrain::SetMatrixParameter(void* name, void* matrix)
{
    Graphics::MaterialObjectInstance* inst = TerrainFromInterface(this)->materialInstance;
    if (inst == 0)
        return false;
    inst->SetMatrixParameter(name, matrix, false);
    return true;
}

// FUNCTION: 0x005B1F50
void GraphicsStructures::ObjectNodeTerrain::GetMemoryFootprint(int* size, int* shared)
{
    int* s = size;
    int* h = shared;
    *s = 0;
    *h = 0;
    *s = *s + 0x470;
    int a, b;
    if (drawBatch != 0) {
        drawBatch->GetMemoryFootprint(&a, &b);
        *s = *s + a;
        *h = *h + b;
    }
    ObjectNode::GetMemoryFootprint(&a, &b);
    *s = *s + a;
    *h = *h + b;
}

// FUNCTION: 0x005B2010
void GraphicsStructures::ObjectNodeTerrain::Render(void* context)
{
    if (mesh.target == 0)
        return;
    if (!materialInstance->IsValid())
        return;
    materialInstance->Render(GetDrawBatch(), context, (void*)unk158);
}

// FUNCTION: 0x005B2050
void* GraphicsStructures::ObjectNodeTerrain::LockVertexBuffer(unsigned int flags)
{
    ObjectNodeTerrain* self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return 0;
    void* buffer = *(void**)((char*)self->mesh.Get() + 0x2C);
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B2090
void* GraphicsStructures::ObjectNodeTerrain::LockIndexBuffer(unsigned int flags)
{
    ObjectNodeTerrain* self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return 0;
    void* buffer = *(void**)((char*)self->mesh.Get() + 0x30);
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(buffer, 0, 0, flags);
}

// FUNCTION: 0x005B20D0
void GraphicsStructures::ObjectNodeTerrain::UnlockVertexBuffer()
{
    ObjectNodeTerrain* self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return;
    void* buffer = *(void**)((char*)self->mesh.Get() + 0x2C);
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2100
void GraphicsStructures::ObjectNodeTerrain::UnlockIndexBuffer()
{
    ObjectNodeTerrain* self = TerrainFromInterface(this);
    if (self->mesh.target == 0)
        return;
    void* buffer = *(void**)((char*)self->mesh.Get() + 0x30);
    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(buffer);
}

// FUNCTION: 0x005B2130
void GraphicsStructures::ObjectNodeTerrain::SetTransform(void* sphere)
{
    ObjectNodeTerrain* self = TerrainFromInterface(this);
    self->bounds = *(Math::Sphere*)sphere;
    self->flag240 = true;
    void** block = (void**)self->umbraBlock;
    if (block != 0) {
        Umbra::Object* obj = (Umbra::Object*)*block;
        obj->set(7, false);
        float* f = (float*)&self->bounds;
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
void GraphicsStructures::ObjectNodeTerrain::CollectResourceFootprint(void* visitor)
{
    unsigned int* flags = (unsigned int*)((char*)visitor + 0x24);
    unsigned int saved = *flags;
    if (baked != 0)
        *flags = saved | 1;
    ObjectNode::CollectResourceFootprint(visitor);
    if (mesh.target != 0) {
        void* resource = mesh.Get();
        typedef void (__thiscall *VisitFn)(void*, void*);
        (*(VisitFn*)(*(char**)resource + 0x10))(resource, visitor);
    }
    *flags = saved;
}

// FUNCTION: 0x005B2470
Renderer::LightState* GraphicsStructures::ObjectNodeTerrain::GetLightState()
{
    return &lightState;
}

// FUNCTION: 0x005B2690
void GraphicsStructures::ObjectNodeTerrain::SetMaskTexture(void* name, Multithreading::SynchSafePointer<ResourceHandle> texture)
{
    if (texture.target != 0)
        TerrainFromInterface(this)->materialInstance->SetTextureParameterFromHandle(name, &texture);
}

// FUNCTION: 0x005B2CC0
bool GraphicsStructures::ObjectNodeTerrain::LockMaskTextures(int* width, int* height, int* pitch, void** bitsV, void** bitsA, void** bitsA2)
{
    Multithreading::SynchSafePointer<Graphics::Texture> s1(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x3c));
    Multithreading::SynchSafePointer<Graphics::Texture> s2(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x58));
    Multithreading::SynchSafePointer<Graphics::Texture> s3(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x74));
    if (s1.target != 0 && s2.target != 0 && s3.target != 0) {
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
    Multithreading::SynchSafePointer<Graphics::Texture> p1((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x3c));
    Multithreading::SynchSafePointer<Graphics::Texture> p2((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x58));
    Multithreading::SynchSafePointer<Graphics::Texture> p3((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x74));
    if (p1.target != 0 && p2.target != 0 && p3.target != 0) {
        Graphics::Texture* t;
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
