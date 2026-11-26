#include <windows.h>
#include "ECBase/ECString.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {


template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    void push_back(const T& value);
    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    unsigned push_back_index(const T& v) { unsigned n = size(); push_back(v); return n; }
    T* get(unsigned i, T* dflt) { return i < size() ? &(*this)[i] : dflt; }
};
}

namespace GUI {
namespace HeadPreset {
struct Texture {
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
    Texture();
    ~Texture();
};
}

class PaperdollData {
public:
    char pad0[0x50];
    std::vector<HeadPreset::Texture> tex;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    int FindMorphTexture(const ECBase::ECString& part, const ECBase::ECString& parameter);
    void SetMorphTexture(const ECBase::ECString& part, const ECBase::ECString& parameter, const ECBase::ECString& texture);
};
}

namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }

// FUNCTION: 0x00802870
void GUI::GUIPaperdoll::SetMorphTexture(const ECBase::ECString& part, const ECBase::ECString& parameter, const ECBase::ECString& texture)
{
    int idx = FindMorphTexture(part, parameter);
    if (idx < 0) {
        HeadPreset::Texture t;
        t.a = part;
        t.b = parameter;
        idx = field_0x1E4->tex.push_back_index(t);
    }
    HeadPreset::Texture* p = field_0x1E4->tex.get(idx, &ECBase::ECDynArray<HeadPreset::Texture>::s_default);
    p->c = texture;
}
