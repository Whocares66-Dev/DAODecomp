#pragma once
// OC3Ent::Face::FxSqrtLinkFn: 0x3C bytes. Base FxLinkFn (RTTI: FxLinkFn, FxNamedObject, FxObject, FxUseAllocator).
// Size: the scalar deleting destructor 0x00A11E70 frees 0x3C.
// Slots (vftable 0x00B57574): 0 0x00A11130, 1 0x00A11150, 2 0x00A11E70 (scalar deleting destructor), 3 0x00455850,
// 4 0x00A11390, 5 0x00870300, 6 0x00A111F0, 7 0x00A11050, 8 0x00A11120.
// Members from the constructor 0x00A11DA0 (calls FxLinkFn::FxLinkFn 0x00A11950) and destructor body 0x00A110A0:
// +0x24 an FxString built from the literal "y = a * sqrt( x )" (FxString(const char*, unsigned) 0x0084C930, length -1),
// +0x30 an FxArray of 8-byte parameter records (destroy loop 0x00A0CCF0, zeroed by the constructor).
#include "OC3Ent/Face/FxLinkFn.h"

namespace OC3Ent {
namespace Face {
class FxSqrtLinkFn : public FxLinkFn {
public:
    FxSqrtLinkFn();  // 0x00A11DA0
    virtual ~FxSqrtLinkFn();  // body 0x00A110A0, deleting 0x00A11E70
    virtual void vf20();  // slot 8

    FxString description;        // +0x24
    FxArray<Param> extraParams;  // +0x30
};
}
}
