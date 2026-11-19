#include <windows.h>

extern "C" __declspec(dllimport) void __stdcall BinkClose(void* bink);

namespace std {
struct wstring {
    char pad[28];
    wstring() {}
    ~wstring();
};
}

namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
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
    char pad0[8];
    int mutexData;
    char pad1[0x28 - 12];
    void* binkHandle;
    char pad2[0x38 - 0x2C];
    float field38;
    float field40;
    void* OpenBink(std::wstring* path, unsigned int flags);
    float GetDuration(void* name);
};
}

struct BinkInfo {
    char pad0[8];
    int f8;
    char pad1[8];
    int f14;
    int f18;
};

// FUNCTION: 0x00468BF0
float Renderer::MoviePlayerInternal::GetDuration(void* name)
{
    float result = -1.0f;
    Multithreading::ScopedLock lock(&mutexData, true);
    std::wstring path = ((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Path(name);
    void* bink = OpenBink(&path, 0x400);
    if (bink != 0) {
        BinkInfo* info = (BinkInfo*)bink;
        result = (float)(unsigned int)info->f8 / ((float)(unsigned int)info->f14 / (float)(unsigned int)info->f18);
        BinkClose(bink);
    }
    return result;
}
