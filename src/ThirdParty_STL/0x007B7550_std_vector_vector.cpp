#include <vector>
namespace GUI {
namespace HeadPreset {
struct MaterialValue {
 int unk0[16];
 MaterialValue();
 MaterialValue(const MaterialValue&);
 ~MaterialValue();
};
}
struct MorphMatParamList : std::vector<HeadPreset::MaterialValue> {
 MorphMatParamList(unsigned int n);
};
// FUNCTION: 0x007B7550
MorphMatParamList::MorphMatParamList(unsigned int n) {
 if (n > 0) resize(n, HeadPreset::MaterialValue());
}
}
