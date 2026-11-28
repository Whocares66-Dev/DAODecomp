#pragma once
// OC3Ent::Face::FxClampedLinearLinkFn: 0x3C bytes. Base FxLinkFn (RTTI:
// FxLinkFn, FxNamedObject, FxObject, FxUseAllocator). Size: the scalar deleting
// destructor 0x00A12430 frees 0x3C. Slots (vftable 0x00B57664): 0 0x00A115E0, 1
// 0x00A11600, 2 0x00A12430 (scalar deleting destructor), 3 0x00455850, 4
// 0x00A11390, 5 0x00870300, 6 0x00A111F0, 7 0x00A11050, 8 0x00564940. Members
// from the constructor 0x00A122C0 (calls FxLinkFn::FxLinkFn 0x00A11950) and
// destructor body 0x00A11560: +0x24 an FxString built from the literal "y = m *
// x" (FxString(const char*, unsigned) 0x0084C930, length -1), +0x30 an FxArray
// of 8-byte parameter records (destroy loop 0x00A0CCF0, zeroed by the
// constructor).
#include "OC3Ent/Face/FxLinkFn.h"

namespace OC3Ent
{
namespace Face
{
class FxClampedLinearLinkFn : public FxLinkFn
{
  public:
    virtual FxClass *vf00();                    // 0x00A115E0
    virtual void vf04();                        // 0x00A11600
    FxClampedLinearLinkFn();                    // 0x00A122C0
    virtual ~FxClampedLinearLinkFn();           // body 0x00A11560, deleting 0x00A12430
    virtual const FxString &vf10() const;       // 0x00A11390 (slot 4)
    virtual unsigned int vf14();                // 0x00870300
    virtual FxString &vf18(unsigned int index); // 0x00A111F0
    virtual float vf1C(unsigned int index);     // 0x00A11050
    virtual int vf20();                         // Slot 8, folded with GraphicsStructures::GetKind at 00564940

    FxString description;       // +0x24
    FxArray<Param> extraParams; // +0x30
};
} // namespace Face
} // namespace OC3Ent
