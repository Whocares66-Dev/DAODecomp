#pragma once
// OC3Ent::Face::FxLinearLinkFn: 0x3C bytes. Base FxLinkFn (RTTI: FxLinkFn, FxNamedObject, FxObject, FxUseAllocator).
// Size: the scalar deleting destructor 0x00A11BA0 frees 0x3C.
// Slots (vftable 0x00B574FC): 0 0x00A10ED0, 1 0x00A10EF0, 2 0x00A11BA0 (scalar deleting destructor), 3 0x00455850,
// 4 0x00A11390, 5 0x00870300, 6 0x00A111F0, 7 0x00A11050, 8 0x0079B310.
// Members from the constructor 0x00A11A90 (calls FxLinkFn::FxLinkFn 0x00A11950) and destructor body 0x00A10E50:
// +0x24 an FxString built from the literal "y = m * x + b" (FxString(const char*, unsigned) 0x0084C930, length -1),
// +0x30 an FxArray of 8-byte parameter records (destroy loop 0x00A0CCF0, zeroed by the constructor).
#include "OC3Ent/Face/FxLinkFn.h"

namespace OC3Ent {
namespace Face {
class FxLinearLinkFn : public FxLinkFn {
public:
    FxLinearLinkFn();  // 0x00A11A90
    virtual ~FxLinearLinkFn();  // body 0x00A10E50, deleting 0x00A11BA0
    virtual void vf20();  // slot 8

    FxString description;        // +0x24
    FxArray<Param> extraParams;  // +0x30
};
}
}
