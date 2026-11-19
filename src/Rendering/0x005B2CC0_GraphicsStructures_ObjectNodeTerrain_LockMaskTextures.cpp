// Candidate for 0x005B2CC0 GraphicsStructures::ObjectNodeTerrain::LockMaskTextures.

class ResourceHandle;

namespace Graphics {
class Texture {
public:
    bool Lock(void* a, void* b, void* c, void* d);
};

class MaterialObjectInstance {
public:
    void* GetTextureParameter(void* name);
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer() { Release(); }
    Graphics::Texture* GetDword_0x0();
    void Release();
    void* target;
    void* unk4;
};
}

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    bool LockMaskTextures(int* width, int* height, int* pitch, void** bitsV, void** bitsA, void** bitsA2);
};
}

// FUNCTION: 0x005B2CC0
bool GraphicsStructures::ObjectNodeTerrain::LockMaskTextures(int* width, int* height, int* pitch, void** bitsV, void** bitsA, void** bitsA2)
{
    Multithreading::SynchSafePointer<ResourceHandle> s1(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x3c));
    Multithreading::SynchSafePointer<ResourceHandle> s2(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x58));
    Multithreading::SynchSafePointer<ResourceHandle> s3(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x74));
    if (s1.target != 0 && s2.target != 0 && s3.target != 0) {
        s1.GetDword_0x0()->Lock(width, height, pitch, bitsV);
        s2.GetDword_0x0()->Lock(width, height, pitch, bitsA);
        s3.GetDword_0x0()->Lock(width, height, pitch, bitsA2);
        return true;
    }
    return false;
}
