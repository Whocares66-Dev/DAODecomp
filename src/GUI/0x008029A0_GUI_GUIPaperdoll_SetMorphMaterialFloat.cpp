#include <windows.h>

namespace std {
struct wstring {
    char pad[0x1c];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(void* s);
};
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    int unk1;
    int size() const { return first == 0 ? 0 : last - first; }
    void push_back(void* v);
};
}

namespace GUI {
namespace HeadPreset {
struct MaterialValue {
    std::wstring name;     // +0x00
    std::wstring value;    // +0x1c
    int component;         // +0x38
    float weight;          // +0x3c
    MaterialValue();
    ~MaterialValue();
};
}

struct PaperdollData {
    char pad0[0x30];
    std::vector<HeadPreset::MaterialValue> values;
};

// keeps its own GUIPaperdoll: C2440 'initializing' : cannot convert from 'char *' to 'GUI::PaperdollData *'
class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    int FindMorphMaterialParam(void* part, void* parameter, int component);
    void SetMorphMaterialFloat(void* part, void* parameter, int component, float value);
};
}

namespace GUI { namespace HeadPreset { struct MaterialParam; } }
namespace ECBase { template<class T> struct ECDynArray { static char s_default[0x40]; }; }

// FUNCTION: 0x008029A0
void GUI::GUIPaperdoll::SetMorphMaterialFloat(void* part, void* parameter, int component, float value)
{
    int idx = FindMorphMaterialParam(part, parameter, component);
    if (idx < 0) {
        HeadPreset::MaterialValue mv;
        mv.name = part;
        mv.value = parameter;
        mv.component = component;
        PaperdollData* d = field_0x1E4;
        idx = d->values.size();
        d->values.push_back(&mv);
    }
    std::vector<HeadPreset::MaterialValue>& v = field_0x1E4->values;
    HeadPreset::MaterialValue* first = v.first;
    HeadPreset::MaterialValue* target;
    if (first == 0 || (unsigned)idx >= (unsigned)v.size()) {
        target = (HeadPreset::MaterialValue*)ECBase::ECDynArray<GUI::HeadPreset::MaterialParam>::s_default;
    } else {
        target = first + idx;
    }
    target->weight = value;
}
