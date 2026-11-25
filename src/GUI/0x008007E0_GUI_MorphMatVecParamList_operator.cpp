// Candidate for 0x008007E0 GUI::MorphMatVecParamList::operator=. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <vector>
namespace GUI {
namespace HeadPreset {
struct MaterialVector {
    int unk0;
};
}
}



namespace GUI {
struct MorphMatVecParamList : std::vector<HeadPreset::MaterialVector> {
    MorphMatVecParamList& operator=(const MorphMatVecParamList& other);
};
}

// FUNCTION: 0x008007E0
GUI::MorphMatVecParamList& GUI::MorphMatVecParamList::operator=(const MorphMatVecParamList& other)
{
    std::vector<GUI::HeadPreset::MaterialVector>::operator=(other);
    return *this;
}
