#pragma once
#include <stddef.h>
#include "OC3Ent/Face/FxObject.h"

namespace OC3Ent {
namespace Face {
// FaceFX RTTI class inheriting OC3Ent::Face::FxObject (size 0x20, 4 vftable slots; scalar deleting dtor at slot 2, 0x00A167E0).
class FxFaceGraph : public FxObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxFaceGraph();  // 0x00A167E0
    virtual void vf0C();
    char pad_0004[0x1C];
};
typedef char FxFaceGraph_size[sizeof(FxFaceGraph) == 0x20 ? 1 : -1];
}
}
