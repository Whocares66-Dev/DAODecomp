#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString {
public:
    int pad[7];
};

template<class T> class ECDynArray {
public:
    int hdr;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    bool empty() const { return size() == 0; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    static int s_default[7];
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    static void* Get();
    char pad0[0x1a0];
    ECBase::ECDynArray<ECBase::ECString> morphs;
};

class SkinToneHolder {
public:
    char pad0[0x10];
    ECBase::ECDynArray<ECBase::ECString> arr;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    char* field_0x1E4;
    char pad1[0x2ac - 0x1e8];
    float field_0x2AC;
    void QueueMorphUpdate();
    void SetSkinTone(float value);
};
}

// FUNCTION: 0x00805A00
void GUI::GUIPaperdoll::SetSkinTone(float value)
{
    field_0x2AC = value;
    CharGenMorphConfig* cfg = (CharGenMorphConfig*)CharGenMorphConfig::Get();
    unsigned idx = (unsigned)field_0x2AC;
    std::wstring* src;
    if (idx < cfg->morphs.size())
        src = (std::wstring*)&cfg->morphs.first[idx];
    else
        src = (std::wstring*)&ECBase::ECDynArray<ECBase::ECString>::s_default;

    SkinToneHolder* vec = (SkinToneHolder*)field_0x1E4;
    ECBase::ECDynArray<ECBase::ECString>* arr = &vec->arr;
    std::wstring* dst;
    if (!arr->empty())
        dst = (std::wstring*)&(*arr)[0];
    else
        dst = (std::wstring*)&ECBase::ECDynArray<ECBase::ECString>::s_default;

    dst->operator=(*src);
    QueueMorphUpdate();
}
