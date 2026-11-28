#pragma once
// Physics::SCtrlCapsuleDesc: capsule controller description. RTTI base:
// SCtrlDesc (+0). Vftable 0x00B0F418, 2 slots: 0 the base's scalar deleting
// destructor 0x0069E260, 1 0x004137B0 (Stub::ReturnZero) over the base's
// _purecall slot. The exe settles no size: the only object is a local of the
// function around 0x006B20A7 (its vftable pointer is stored at esp+0x44 there),
// with no allocation or standalone constructor, and its stack extent is not
// bounded by any other local that is proven; so the size and the members are
// not written, only the vptr at +0.
#include "Physics/SCtrlDesc.h"

namespace Physics
{
struct SCtrlCapsuleDesc : public SCtrlDesc
{
  public:
    virtual /*?*/ void _purecall(); // slot 1, 0x004137B0 (Stub::ReturnZero);
                                    // named as the base declares it
};
} // namespace Physics
