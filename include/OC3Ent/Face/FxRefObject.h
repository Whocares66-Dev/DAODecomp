#pragma once
// OC3Ent::Face::FxRefObject: 8 bytes. Base FxObject (RTTI: FxObject,
// FxUseAllocator): a reference-counted object. Size: the scalar deleting
// destructor 0x00A17D40 frees 8. Slots (vftable 0x00B57A4C): 0 0x00A17D70, 1
// 0x00A17D90, 2 0x00A17D40 (scalar deleting destructor), 3 0x00455850
// (Stub::NoOp_4). Member from the constructor 0x00A17C00 (FxObject::FxObject
// 0x00A12A00, vftable, +4 = 0): a dword, zero at construction.
#include "OC3Ent/Face/FxObject.h"

namespace OC3Ent
{
namespace Face
{
class FxRefObject : public FxObject
{
  public:
    FxRefObject();                          // 0x00A17C00
    static FxClass *ConstructClassDesc();   // 0x00A17CB0
    virtual FxClass *vf00();                // 0x00A17D70
    virtual void vf04();                    // 0x00A17D90
    virtual ~FxRefObject();                 // body 0x00A17C20, deleting 0x00A17D40
    virtual void Serialize(FxArchive &arc); // 0x00455850 (the folded empty body)

    unsigned int referenceCount; // +0x4 zeroed by the constructor
};
} // namespace Face
} // namespace OC3Ent
