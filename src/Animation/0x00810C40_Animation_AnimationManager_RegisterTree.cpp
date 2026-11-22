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

namespace Multithreading {


template<class T>
class SynchSafePointer {
public:
    void MakeWeak();
};
}

namespace Animation {
struct TreeHandleArgument {
    const ResourceHandle* handle;
    __forceinline void AssignTo(ResourceHandle& destination) const { destination = *handle; }
};
class AnimationManager {
public:
    class NameMap {
    public:
        void* operator[](void* key);
        int pad[0x8c / 4];
    };

    int pad0[0x34 / 4];
    NameMap mapA34;
    int mutexC0[(0xe0 - 0xc0) / 4];

    void RegisterTree(TreeHandleArgument tree, void* name);
};
}

// FUNCTION: 0x00810C40
void Animation::AnimationManager::RegisterTree(TreeHandleArgument tree, void* name)
{
    String* sb = (String*)name;
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    std::wstring s;
    sb->ToLowerAscii(&s);
    ResourceHandle* r = (ResourceHandle*)this->mapA34[&s];
    tree.AssignTo(*r);
    ((Multithreading::SynchSafePointer<int>*)this->mapA34[&s])->MakeWeak();
    lock.Unlock();
}
