#include <windows.h>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

namespace std {

}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace EclipsePrivate {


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
