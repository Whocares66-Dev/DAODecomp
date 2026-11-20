#include <windows.h>

namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

namespace std {
class wstring {
public:
    wchar_t pad[14];
    ~wstring();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    int pad[8];
    unsigned char insert(void* key, void* value);
};
}

namespace ECFileAccess {
class Aliases {
public:
    static unsigned int Get();
    std::wstring Path(void* name);
};
}

namespace Renderer {
class MoviePlayerInternal {
public:
    virtual void ApplyVolume();
    virtual bool Preload(void* name);
    int field4;
    int mutexBuf[8];
    char pad0[0x58 - 0x28];
    stdext::hash_map<std::wstring, void*> obj58;
    void* OpenBink(void* path, unsigned int flags);
};
}

// FUNCTION: 0x00468E20
bool Renderer::MoviePlayerInternal::Preload(void* name)
{
    Multithreading::ScopedLock lock(mutexBuf, true);
    std::wstring path = ((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Path(name);
    void* bink;
    void* handle = field4 != 0 ? (bink = OpenBink(&path, 0x400)) : 0;
    if (handle == 0) {
        return false;
    }
    obj58.insert(&path, &bink);
    return true;
}
