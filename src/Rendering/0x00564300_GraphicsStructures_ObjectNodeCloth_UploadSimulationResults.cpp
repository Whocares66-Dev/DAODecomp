#include <string.h>
#include <intrin.h>

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};
}

// Source data hanging off PhysicsCloth+8.
class ClothSimSource {
public:
    void* vertices;
    int pad4[4];
    int* vertexCount;
    void* indices;
    int pad1C[2];
    int* indexCount;
};

namespace Physics {

class PhysicsCloth {
public:
    int pad0[2];
    ClothSimSource* source;
};

}

namespace GraphicsStructures {

// Vertex/index buffer: vtable slot 6 locks it; fields at +0xc..+0x14.
class GraphicsBuffer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* Lock();
    int pad0[2];
    int lockSize;
    int lockOffset;
    int lockFlags;
};

class ObjectNodeCloth {
public:
    void UploadSimulationResults();
private:
    void CopyParentVertexData();
    int pad0[0x3d4 / 4];
    Physics::PhysicsCloth* physicsCloth;
    int pad1[(0x440 - 0x3d8) / 4];
    unsigned int vertexStride;
    bool unk444;
    bool unk445;
    char pad2[0x488 - 0x446];
    GraphicsBuffer* vertexBuffer;
    GraphicsBuffer* indexBuffer;
};

}

typedef void* (__thiscall *ThisFn0)(void* self);
typedef void* (__thiscall *DeviceLockFn)(void* self, void* buf, int a, int b, int c);
typedef void (__thiscall *DeviceUnlockFn)(void* self, void* buf);

__forceinline void* LockBufferForUpload(GraphicsStructures::GraphicsBuffer* vb, unsigned int size)
{
    vb->lockSize = size;
    ThisFn0 lock = (ThisFn0)(*(void***)vb)[6];
    vb->lockOffset = 0;
    vb->lockFlags = 1;
    return lock(vb);
}

__forceinline void* LockIndex(GraphicsStructures::GraphicsBuffer* vb, unsigned int size)
{
_ReadWriteBarrier();
vb->lockSize = size;
vb->lockOffset = 0;
vb->lockFlags = 1;
return vb->Lock();
}

// FUNCTION: 0x00564300
void GraphicsStructures::ObjectNodeCloth::UploadSimulationResults()
{
    if ((unsigned int)*physicsCloth->source->indexCount > 0) {
        CopyParentVertexData();
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        void* device = ((ThisFn0)(*(void***)mgr)[7])(mgr);

        ClothSimSource* src = physicsCloth->source;
        unsigned int vsize = *src->vertexCount * vertexStride;
        GraphicsBuffer* vb = vertexBuffer;
        _ReadWriteBarrier();
        void* p = LockBufferForUpload(vb, vsize);
        memcpy(p, physicsCloth->source->vertices, *physicsCloth->source->vertexCount * vertexStride);
        p = ((DeviceLockFn)(*(void***)device)[0x158 / 4])(device, vertexBuffer, 0, 0, 1);
        memcpy(p, physicsCloth->source->vertices, *physicsCloth->source->vertexCount * vertexStride);
        ((DeviceUnlockFn)(*(void***)device)[0x15c / 4])(device, vertexBuffer);

        unsigned int isize = *physicsCloth->source->indexCount * 4;
        p = LockIndex(indexBuffer, isize);
        memcpy(p, physicsCloth->source->indices, *physicsCloth->source->indexCount * 4);
        p = ((DeviceLockFn)(*(void***)device)[0x158 / 4])(device, indexBuffer, 0, 0, 1);
        memcpy(p, physicsCloth->source->indices, *physicsCloth->source->indexCount * 4);
        ((DeviceUnlockFn)(*(void***)device)[0x15c / 4])(device, indexBuffer);

        unk445 = true;
        unk444 = false;
    }
}

