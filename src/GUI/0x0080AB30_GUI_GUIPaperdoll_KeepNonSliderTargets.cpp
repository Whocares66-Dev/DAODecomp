// Candidate for 0x0080AB30 GUI::GUIPaperdoll::KeepNonSliderTargets. Check: python tools/daocheck.py <this file>

namespace GUI {
namespace HeadPreset {
struct ModelWeight;
}

template <class T>
class vector {
public:
    void* operator=(void* other);
};

// keeps its own GUIPaperdoll: C2146 syntax error : missing ';' before identifier 's_classInfo'
class GUIPaperdoll {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    char pad0[0x1e4];
    char* field_0x1E4;
    vector<HeadPreset::ModelWeight> field_0x1E8;
    void ApplySliderValues(void* values, bool keep);
    void KeepNonSliderTargets();
};
}

void* __cdecl memset(void* dst, int value, unsigned int count);

// FUNCTION: 0x0080AB30
void GUI::GUIPaperdoll::KeepNonSliderTargets()
{
    float local = 0.0f;
    int buf[49];
    memset(buf, 0, 0xc4);
    ApplySliderValues(&local, false);
    field_0x1E8.operator=(field_0x1E4 + 0x20);
}
