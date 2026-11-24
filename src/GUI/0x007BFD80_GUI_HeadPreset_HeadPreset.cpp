#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>


namespace GUI {
class HeadPreset {
public:
    struct Texture { };
    struct MaterialVector { };
    struct MaterialValue { };
    struct ModelWeight { };
    ECBase::ECDynArray<ECBase::ECString> names;          // +0x00
    ECBase::ECDynArray<ECBase::ECString> names2;         // +0x10
    ECBase::ECDynArray<ModelWeight> weights;         // +0x20
    ECBase::ECDynArray<MaterialValue> values;        // +0x30
    ECBase::ECDynArray<MaterialVector> materials;    // +0x40
    ECBase::ECDynArray<Texture> textures;            // +0x50
    HeadPreset();
    ~HeadPreset();
};
}

// FUNCTION: 0x007BFD80
GUI::HeadPreset::HeadPreset() {}
