#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wchar_t buf[8];
    wchar_t* ptr;
    int len;
    int res;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
};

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
    std::wstring a;
    std::wstring b;
    std::wstring c;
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
    int FindMorphTexture(const std::wstring& part, const std::wstring& parameter);
    void SetMorphTexture(const std::wstring& part, const std::wstring& parameter, const std::wstring& texture);
};
}

extern char DAT_00c31c90;

// FUNCTION: 0x00802870
void GUI::GUIPaperdoll::SetMorphTexture(const std::wstring& part, const std::wstring& parameter, const std::wstring& texture)
{
    int idx = FindMorphTexture(part, parameter);
    if (idx < 0) {
        HeadPreset::Texture t;
        t.a = part;
        t.b = parameter;
        idx = field_0x1E4->tex.push_back_index(t);
    }
    HeadPreset::Texture* p = field_0x1E4->tex.get(idx, (HeadPreset::Texture*)&DAT_00c31c90);
    p->c = texture;
}
