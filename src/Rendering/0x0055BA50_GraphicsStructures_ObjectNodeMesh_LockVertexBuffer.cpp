#include <windows.h>

typedef void* (__thiscall* VFn0)(void*);
typedef void* (__thiscall* VFn4)(void*, unsigned int, int, int, int);

class Stub {
public:
    void* GetDword_0x0();
};

class ObjectBlueprint {
public:
    void* GetMesh(unsigned int index);
};

class MeshChunkData {
public:
    char pad0[0x20];
    void* decl20;
};

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer() { Release(); }
    void Release();
    void* target;
    int pad;
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};
}

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    int pad0[0x150 / 4];
    void* LockVertexBuffer(void** decl, unsigned int* byte_size);
};
}

// FUNCTION: 0x0055BA50
void* GraphicsStructures::ObjectNodeMesh::LockVertexBuffer(void** decl, unsigned int* byte_size)
{
    char* self = (char*)this - 0x1AC;
    char* owner = *(char**)(self + 0x174);
    void** d = decl;
    char* chunk = *(char* volatile *)(owner + 0x14c);
    if (d != 0) {
        *d = *(void**)(chunk + 0x20);
    }
    unsigned int index = *(unsigned int*)(owner + 0x154);
    void* obj = *(void**)(self + 0x154);
    void* mesh = ((ObjectBlueprint*)((Stub*)((*(VFn0*)(*(char**)obj + 0xac))(obj)))->GetDword_0x0())->GetMesh(index);
    Multithreading::SynchSafePointer sp(mesh);
    if (byte_size) {
        *byte_size = *(unsigned int*)((char*)((Stub*)&sp)->GetDword_0x0() + 0x48);
    }
    unsigned int fl = *(unsigned int*)((char*)((Stub*)&sp)->GetDword_0x0() + 0x2c);
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void* dev = (*(VFn0*)((*(char**)mgr) + 0x1c))(mgr);
    return (*(VFn4*)((*(char**)dev) + 0x158))(dev, fl, 0, 0, 0);
}

