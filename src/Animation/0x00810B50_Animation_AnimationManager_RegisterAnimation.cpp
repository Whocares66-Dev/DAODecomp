#include <windows.h>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

namespace std {
struct wstring {
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

struct ResourceHandleReference {
    const ResourceHandle* value;
};

namespace Multithreading {


template<class T>
class SynchSafePointer {
public:
    void MakeWeak();
};
}

namespace Animation {
class AnimationManager {
public:
    class NameMap {
    public:
        void* operator[](void* key);
        int pad[0x8c / 4];
    };

    int pad0[0x4 / 4];
    NameMap mapA34;
    int pad1[0x30 / 4];
    int mutexC0[(0xe0 - 0xc0) / 4];

    void RegisterAnimation(ResourceHandleReference handle, void* name);
};
}

// FUNCTION: 0x00810B50
void Animation::AnimationManager::RegisterAnimation(ResourceHandleReference handle, void* name)
{
    String* sb = (String*)name;
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    std::wstring s;
    sb->ToLowerAscii(&s);
    ResourceHandle* r = (ResourceHandle*)this->mapA34[&s];
    typedef ResourceHandle& (ResourceHandle::*AssignReference)(ResourceHandleReference);
    (r->*reinterpret_cast<AssignReference>(&ResourceHandle::operator=))(handle);
    ((Multithreading::SynchSafePointer<int>*)this->mapA34[&s])->MakeWeak();
    lock.Unlock();
}
