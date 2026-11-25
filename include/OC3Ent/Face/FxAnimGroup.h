#pragma once
// OC3Ent::Face::FxAnimGroup: 0x14 bytes. Base FxNamedObject (name at +4) (RTTI: FxNamedObject, FxObject, FxUseAllocator).
// Size: the scalar deleting destructor 0x00A0CCD0 frees 0x14.
// Slots (vftable 0x00B57374): 0 0x00A0D230, 1 0x00A0D250, 2 0x00A0CCD0 (scalar deleting destructor), 3 0x00A0DB50.
// Members from the constructor 0x00A0CC80 (FxNamedObject::FxNamedObject 0x00A12B60, then +8/+0xC/+0x10 zeroed) and
// the destructor 0x00A0CC20 (0x00A0C980 destroys the +8 array: 0x54-byte elements through the virtual deleting
// destructor, FxAnim).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxAnim.h"

namespace OC3Ent {
namespace Face {
class FxAnimGroup : public FxNamedObject {
public:
    FxAnimGroup();  // 0x00A0CC80
    virtual ~FxAnimGroup();  // body 0x00A0CC20, deleting 0x00A0CCD0

    FxArray<FxAnim> anims;  // +0x8
};
}
}
