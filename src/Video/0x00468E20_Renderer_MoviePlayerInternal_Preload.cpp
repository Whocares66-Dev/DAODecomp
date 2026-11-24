#include <windows.h>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "StringMap.h"

namespace ECFileAccess {
class Aliases {
public:
    static unsigned int Get();
    ECBase::ECString Path(void* name);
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
    StringMap<unsigned int, ECBase::ECString> obj58;
    void* OpenBink(void* path, unsigned int flags);
};
}

// FUNCTION: 0x00468E20
bool Renderer::MoviePlayerInternal::Preload(void* name)
{
    Multithreading::ScopedLock lock(mutexBuf, true);
    ECBase::ECString path = ((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Path(name);
    void* bink;
    void* handle = field4 != 0 ? (bink = OpenBink(&path, 0x400)) : 0;
    if (handle == 0) {
        return false;
    }
    obj58.Insert(path, (unsigned int&)bink);
    return true;
}
