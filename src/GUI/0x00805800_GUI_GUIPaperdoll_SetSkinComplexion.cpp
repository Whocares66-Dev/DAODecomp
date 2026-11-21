#include <windows.h>
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

namespace std {
class wstring {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    wchar_t& operator[](unsigned i) {
        if (i <= size) return (capacity >= 8 ? storage.ptr : storage.buf)[i];
        return (capacity >= 8 ? storage.ptr : storage.buf)[size];
    }
};
}

namespace ECBase {
class ECString : public std::wstring { public: ECString(const wchar_t* s):std::wstring(s) {} };
template<class T> class ECDynArray {
public:
    static std::wstring s_default;
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    static void* __cdecl Get();
    char pad0[0x234];
    std::wstring* first;
    std::wstring* last;
};

class GUIPaperdoll {
public:
    char pad0[0x2a8];
    float unk2A8;
    void SetMorphTexture(const std::wstring& part, const std::wstring& parameter, const std::wstring& texture);
    void QueueMorphUpdate();
    void SetSkinComplexion(float value);
};
}

// FUNCTION: 0x00805800
void GUI::GUIPaperdoll::SetSkinComplexion(float value)
{
    std::wstring* src;
    unk2A8 = value;
    CharGenMorphConfig* cfg = (CharGenMorphConfig*)CharGenMorphConfig::Get();
    unsigned int idx = (unsigned int)unk2A8;
    if (cfg->first) {
        if (idx < static_cast<unsigned>(cfg->last - cfg->first)) {
            _ReadBarrier();
            unsigned words = idx * (sizeof(*src) / sizeof(unsigned));
            src = reinterpret_cast<std::wstring*>(reinterpret_cast<unsigned*>(cfg->first) + words);
        } else src = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    } else src = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    std::wstring copy(*src);
    {
        SetMorphTexture(ECBase::ECString(L"FaceM1"), ECBase::ECString(L"mml_tDiffuse"), copy);
    }
    if (copy.size > 0) {
        copy[copy.size - 1] = L'n';
        SetMorphTexture(ECBase::ECString(L"FaceM1"), ECBase::ECString(L"mml_tNormalMap"), copy);
    }
    QueueMorphUpdate();
}
