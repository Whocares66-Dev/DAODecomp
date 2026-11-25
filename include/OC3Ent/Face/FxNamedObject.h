#pragma once
// OC3Ent::Face::FxNamedObject: an FxObject with a name; 8 bytes (FxAnimSet's own FxName sits at +8).
#include "OC3Ent/Face/FxObject.h"

namespace OC3Ent {
namespace Face {
class FxNamedObject : public FxObject {
public:
    FxNamedObject();  // 0x00A12B60
    virtual ~FxNamedObject();  // 0x00A12E50

    char name[4];  // +0x4 the FxName
};
}
}
