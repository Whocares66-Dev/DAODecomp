#include "ResourceHandle.h"

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    int pad[2];
    void Release();
    void MakeWeak();
    ~SynchSafePointer() { Release(); }
};
}

class Stub {
public:
    void* GetDword_0x0();
    void SetDword_0x10(void* v);
};

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace TexManager {

class TextureManager {
public:
    int pad0[0x78 / 4];
    void* name;
    int pad1[(0x94 - 0x7c) / 4];
    ResourceHandle handle;
    Multithreading::SynchSafePointer<int> Load(void* name, int flags, unsigned char allowAsync);
    void AssignDefaultTexture(void* texture);
};

}

// FUNCTION: 0x008465E0
void TexManager::TextureManager::AssignDefaultTexture(void* texture)
{
    if (handle.target == 0) {
        handle = (const ResourceHandle&)Load(&name, 1, 0);
        ((Multithreading::SynchSafePointer<int>*)&handle)->MakeWeak();
    }
    void* x = ((Stub*)&handle)->GetDword_0x0();
    void* y = ((SmartData::Attribute*)x)->Get();
    ((Stub*)((Stub*)texture)->GetDword_0x0())->SetDword_0x10(y);
}
