#include "OC3Ent/Face/FxString.h"

// From src/ThirdParty_FaceFX/0x0084C6F0_OC3Ent_Face_FxString_FxString.cpp
// FUNCTION: 0x0084C6F0
OC3Ent::Face::FxWString::~FxWString() {
    if (data) {
        OC3Ent::Face::FxFree(data, unk4);
        data = 0;
        unk4 = 0;
    }
}
