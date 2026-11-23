#include "OC3Ent/Face/FxString.h"

// The executable hierarchy identifies this eight-byte string as FxWString.
// FUNCTION: 0x0084C6F0
OC3Ent::Face::FxWString::~FxWString() {
    if (data) {
        OC3Ent::Face::FxFree(data, unk4);
        data = 0;
        unk4 = 0;
    }
}
