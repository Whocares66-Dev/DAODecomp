#pragma once
// OC3Ent::Face::FxAnimSet: a named object holding an FxName and an FxAnimGroup (+0xC, 0x10 bytes, 0x1C in all).
#include "OC3Ent/Face/FxNamedObject.h"

namespace OC3Ent {
namespace Face {
class FxAnimSet : public FxNamedObject {
public:
    FxAnimSet();  // 0x00A0B560
    virtual ~FxAnimSet();  // 0x00A0B780

    char group[0x10 + 4];  // +0x8 an FxName (4 bytes), then the FxAnimGroup at +0xC
};
}
}
