namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};
}
namespace GraphicsStructures {
struct VBOwner {
    char pad[0x2c];
    unsigned int handle;
};
class Stub {
public:
    VBOwner* GetDword_0x0();
    VBOwner* p;
};
class ObjectNodeTerrain {
public:
    void* LockVertexBuffer(unsigned int flags);
    char pad[0x2c];
    Stub holder;
};
}

// FUNCTION: 0x005B2050
void* GraphicsStructures::ObjectNodeTerrain::LockVertexBuffer(unsigned int flags)
{
    if (holder.p == 0)
        return 0;
    unsigned int handle = holder.GetDword_0x0()->handle;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void* dev = (*(void*(__thiscall**)(void*))(*(int*)mgr + 0x1c))(mgr);
    typedef void* (__thiscall *LockFn)(void*, unsigned int, unsigned int, unsigned int, unsigned int);
    return (*(LockFn*)(*(int*)dev + 0x158))(dev, handle, 0, 0, flags);
}
