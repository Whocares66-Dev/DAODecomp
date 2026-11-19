// Candidate for 0x008007C0 GUI::MorphMatParamList::operator=. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
namespace HeadPreset {
struct MaterialValue {
    int unk0;
};
}
}

namespace std {
template <class T>
struct vector {
    vector& operator=(const vector& other);
};
}

namespace GUI {
struct MorphMatParamList : std::vector<HeadPreset::MaterialValue> {
    MorphMatParamList& operator=(const MorphMatParamList& other);
};
}

// FUNCTION: 0x008007C0
GUI::MorphMatParamList& GUI::MorphMatParamList::operator=(const MorphMatParamList& other)
{
    std::vector<HeadPreset::MaterialValue>::operator=(other);
    return *this;
}
