#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
template <class T>
class SynchSafePointerT {
public:
    SynchSafePointerT(void* object);
};
}

namespace Resources {
class Resources {
public:
    void* Data();
};
}

namespace TexManager {
class TextureManager {
public:
    static void* GetResourceTexture(void* out, void* resource);
};
}

// FUNCTION: 0x00845BE0
void* TexManager::TextureManager::GetResourceTexture(void* out, void* resource)
{
    volatile int tmp = 0;
    void* d = ((Resources::Resources*)resource)->Data();
    if (d == 0) {
        ((Multithreading::SynchSafePointerT<int>*)out)->Multithreading::SynchSafePointerT<int>::SynchSafePointerT(0);
        return out;
    }
    d = ((Resources::Resources*)resource)->Data();
    ((Multithreading::SynchSafePointer<void>*)out)->Multithreading::SynchSafePointer<void>::SynchSafePointer<void>(d);
    return out;
}
