#include <windows.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GUI { namespace HeadPreset { struct MaterialVectorParam; } }
namespace ECBase { template<class T> struct ECDynArray { static char s_default; }; }
namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};

template<class A, class B>
struct pair {
    A first;
    B second;
    pair();
    ~pair();
};

template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    void push_back(void* value);
    __forceinline unsigned size() const { T* p = first; if (p == 0) return 0; return last-p; }
    __forceinline unsigned checked_size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) { if (!(i < checked_size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* get(unsigned i) { return i < checked_size() ? &(*this)[i] : (T*)&ECBase::ECDynArray<GUI::HeadPreset::MaterialVectorParam>::s_default; }
};
}

namespace Math {

}

namespace GUI {
namespace HeadPreset {
struct MaterialVector {
    std::pair<std::wstring, std::wstring> p;
    int component;
    char pad[0x10];
};
}

struct PaperdollData {
    int pad[0x40/4];
    std::vector<HeadPreset::MaterialVector> vectors;
};
class GUIPaperdoll {
public:
    int FindMorphMaterialVectorParam(std::wstring* node, std::wstring* param, int index);
    void SetMorphMaterialVector(std::wstring* part, std::wstring* parameter, int component, const void* vector4);
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
};
}

// FUNCTION: 0x00802AB0
void GUI::GUIPaperdoll::SetMorphMaterialVector(std::wstring* part, std::wstring* parameter, int component, const void* vector4)
{
    std::wstring* p1 = part;
    std::wstring* p2 = parameter;
    int idx = FindMorphMaterialVectorParam(p1, p2, component);
    if (idx < 0) {
        GUI::HeadPreset::MaterialVector entry;
        idx = 0;
        entry.p.first = *(std::wstring*)p1;
        entry.p.second = *(std::wstring*)p2;
        entry.component = component;
        PaperdollData* data = field_0x1E4;
        idx = data->vectors.size();
        data->vectors.push_back(&entry);
    }
    std::vector<GUI::HeadPreset::MaterialVector>* v = &field_0x1E4->vectors;
    char* target = (char*)v->get(idx);
    ((Math::VectorUA4f*)(target + 0x3c))->Math::VectorUA4f::VectorUA4f(vector4);
}

