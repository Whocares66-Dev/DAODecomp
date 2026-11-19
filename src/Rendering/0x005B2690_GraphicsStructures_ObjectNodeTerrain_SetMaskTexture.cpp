namespace Multithreading {
template <class T>
struct SynchSafePointer {
    T* ptr;
    int second;
    ~SynchSafePointer() { Release(); }
    void Release();
};
}

struct ResourceHandle;

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameterFromHandle(void* name, ResourceHandle* texture_handle);
};
}

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    void SetMaskTexture(void* name, Multithreading::SynchSafePointer<ResourceHandle> texturePointer);
};
}

// FUNCTION: 0x005B2690
void GraphicsStructures::ObjectNodeTerrain::SetMaskTexture(void* name, Multithreading::SynchSafePointer<ResourceHandle> texturePointer)
{
    if (texturePointer.ptr != 0) {
        Graphics::MaterialObjectInstance* owner = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
        owner->SetTextureParameterFromHandle(name, (ResourceHandle*)&texturePointer);
    }
}
