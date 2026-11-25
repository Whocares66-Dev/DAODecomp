#pragma once
// OC3Ent::Face::FxAnimSet: a named object holding an FxName and an FxAnimGroup (+0xC, 0x14 bytes, 0x20 in all).
#include "OC3Ent/Face/FxNamedObject.h"

namespace OC3Ent {
namespace Face {
class FxAnimSet : public FxNamedObject {
public:
    FxAnimSet();  // 0x00A0B560
    virtual ~FxAnimSet();  // 0x00A0B780

    // the FxAnimGroup constructor 0x00A0CC80 sets its vftable and zeroes +0x8, +0xC, +0x10: the group is 0x14 bytes
    char group[0x14 + 4];  // +0x8 an FxName (4 bytes), then the FxAnimGroup at +0xC
};
}
}

typedef char FxAnimSet_size[sizeof(OC3Ent::Face::FxAnimSet) == 0x20 ? 1 : -1];
