#include <windows.h>

namespace std {
struct wstring {
    int unk0[7];
    wstring();
    ~wstring();
};
}

extern void* g_fmodSystem;
extern void* g_fmodEventSystem;

namespace EclipsePrivate {
class CContentRenderer {
public:
    CContentRenderer() {
        f10 = 0;
        f14 = 0;
        f18 = 0;
        f20 = 0;
        f24 = 0;
        f28 = 0;
        f30 = 0;
        f34 = 0;
        f38 = 0;
    }
    virtual ~CContentRenderer();
private:
    char pad4[0xc];
    float f10;
    float f14;
    float f18;
    int pad1C;
    float f20;
    float f24;
    float f28;
    int pad2C;
    float f30;
    float f34;
    float f38;
    int pad3C;
};

class CContentRenderer_FMOD : public CContentRenderer {
public:
    CContentRenderer_FMOD();
    virtual ~CContentRenderer_FMOD();
private:
    int unk40;
    int unk44;
    std::wstring names[3];
    char unk9C;
};
}

// FUNCTION: 0x005BE410
EclipsePrivate::CContentRenderer_FMOD::CContentRenderer_FMOD()
{
    int zero = 0;
    g_fmodSystem = (void*)zero;
    g_fmodEventSystem = (void*)zero;
    unk44 = zero;
    unk9C = (char)zero;
    unk40 = -1;
}
