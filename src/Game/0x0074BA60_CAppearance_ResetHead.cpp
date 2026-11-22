#include <windows.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

namespace std {
    struct wstring {
        int pad[7];
        wstring(const wchar_t* s);
        ~wstring();
    };
}

namespace Multithreading {
    class SynchSafePointer {
    public:
        void* object;
        int unk4;
        SynchSafePointer(void* object);
        void Release();
        ~SynchSafePointer() { Release(); }
    };
}

class CAppearance {
public:
    char pad0[0x1A8];
    unsigned char headPartVariation[6];  // +0x1A8
    char pad1[0x1E4 - 0x1A8 - 6];
    ResourceHandle morphRef;             // +0x1E4

    void ResetHead();
    void SetMorphName(const void* name);
};

// FUNCTION: 0x0074BA60
void CAppearance::ResetHead()
{
    bool on = true;
    Multithreading::SynchSafePointer local(0);
    morphRef = reinterpret_cast<const ResourceHandle&>(local);
    {
        std::wstring s(L"");
        SetMorphName(&s);
    }
    headPartVariation[0] = on;
    headPartVariation[1] = on;
    headPartVariation[2] = on;
}
