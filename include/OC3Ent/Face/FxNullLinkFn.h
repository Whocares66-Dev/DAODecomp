#pragma once
// OC3Ent::Face::FxNullLinkFn: 0x3C bytes. Base FxLinkFn (RTTI: FxLinkFn,
// FxNamedObject, FxObject, FxUseAllocator). Size: the scalar deleting
// destructor 0x00A11A70 frees 0x3C. Slots (vftable 0x00B574D4): 0 0x00A10E10, 1
// 0x00A10E30, 2 0x00A11A70 (scalar deleting destructor), 3 0x00455850, 4
// 0x00A11390, 5 0x00870300, 6 0x00A111F0, 7 0x00A11050, 8 0x004137B0. Members
// from the constructor 0x00A119D0 (calls FxLinkFn::FxLinkFn 0x00A11950) and
// destructor body 0x00A10D90: +0x24 an FxString built from the literal "This
// link function type has been deprecated." (FxString(const char*, unsigned)
// 0x0084C930, length -1), +0x30 an FxArray of 8-byte parameter records (destroy
// loop 0x00A0CCF0, zeroed by the constructor).
#include "OC3Ent/Face/FxLinkFn.h"

namespace OC3Ent
{
namespace Face
{
class FxNullLinkFn : public FxLinkFn
{
  public:
    virtual float vf1C(unsigned int index);     // 0x00A11050
    virtual FxClass *vf00();                    // 0x00A10E10
    virtual void vf04();                        // 0x00A10E30
    virtual FxString &vf18(unsigned int index); // 0x00A111F0
    explicit FxNullLinkFn(const char *name);    // 0x00A119D0
    virtual ~FxNullLinkFn();                    // body 0x00A10D90, deleting 0x00A11A70
    virtual const FxString &vf10() const;       // 0x00A11390
    virtual unsigned int vf14();                // 0x00870300
    virtual int vf20();                         // 0x004137B0

    FxString description;       // +0x24
    FxArray<Param> extraParams; // +0x30
};
} // namespace Face
} // namespace OC3Ent
