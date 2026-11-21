namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};
}

namespace GraphicsStructures {
class ObjectBlueprint;
}

namespace Renderer {
class Stub {
public:
    GraphicsStructures::ObjectBlueprint* GetDword_0x0();
};
}

namespace GraphicsStructures {
struct MeshInfo {
    char pad0[0x30];
    unsigned int handle30;
    unsigned int v34;
    char pad1[0x4c - 0x38];
    unsigned int v4c;
};

class ObjectBlueprint {
public:
    void* GetMesh(unsigned int index);
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* target);
    ~SynchSafePointer();
    GraphicsStructures::MeshInfo* GetDword_0x0();
    void* target;
    unsigned int unk4;
};
}

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    void* LockIndexBuffer(unsigned int* a, unsigned int* byte_size);
};
}

// FUNCTION: 0x0055BB30
void* GraphicsStructures::ObjectNodeMesh::LockIndexBuffer(unsigned int* a, unsigned int* byte_size)
{
    char* source = *(char**)((char*)this - 0x38);
    unsigned int index = *(unsigned int*)(source + 0x154);
    Multithreading::SynchSafePointer mesh(
        ((Renderer::Stub*)(*(void*(__thiscall**)(void*))(**(char***)((char*)this - 0x58) + 0xac))(*(void**)((char*)this - 0x58)))->GetDword_0x0()->GetMesh(index));
    if (byte_size != 0)
        *byte_size = mesh.GetDword_0x0()->v4c;
    if (a != 0)
        *a = mesh.GetDword_0x0()->v34;
    unsigned int handle = mesh.GetDword_0x0()->handle30;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void* dev = (*(void*(__thiscall**)(void*))(*(int*)mgr + 0x1c))(mgr);
    typedef void* (__thiscall *LockFn)(void*, unsigned int, unsigned int, unsigned int, unsigned int);
    void* result = (*(LockFn*)(*(int*)dev + 0x158))(dev, handle, 0, 0, 1);
    return result;
}
