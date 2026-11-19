#include <windows.h>

namespace std {
struct wstring {
    int unk0[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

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
    bool GetSpeakerModeName(ECBase::ECString* outName);
private:
    int unk40;
    int unk44;
    std::wstring names[3];
    char unk9C;
};
}

// FUNCTION: 0x005BE540
bool EclipsePrivate::CContentRenderer_FMOD::GetSpeakerModeName(ECBase::ECString* outName)
{
    if (unk40 < 0) {
        return false;
    }
    switch (unk40) {
    case 0:
        outName->Assign(L"RAW");
        return true;
    case 1:
        outName->Assign(L"Mono");
        return true;
    case 2:
        outName->Assign(L"Stereo");
        return true;
    case 3:
        outName->Assign(L"Quad");
        return true;
    case 4:
        outName->Assign(L"Surround");
        return true;
    case 5:
        outName->Assign(L"5.1");
        return true;
    case 6:
        outName->Assign(L"7.1");
        return true;
    case 7:
        outName->Assign(L"ProLogic");
        return true;
    default:
        outName->Assign(L"Other");
        return true;
    }
}
