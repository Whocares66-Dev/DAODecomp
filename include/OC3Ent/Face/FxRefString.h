#pragma once
// OC3Ent::Face::FxRefString: 0x14 bytes. Base FxRefObject (RTTI: FxRefObject,
// FxObject, FxUseAllocator). Size: the scalar deleting destructor 0x00A100C0
// frees 0x14; the constructors 0x00A0FEA0 and 0x00A0FEF0 are called after an
// allocation of push 20. Slots (vftable 0x00B573B8): 0 0x00A100E0, 1
// 0x00A10100, 2 0x00A100C0 (scalar deleting destructor), 3 0x00455850
// (Stub::NoOp_4). Members from the constructors: 0x00A0FEA0
// (FxRefObject::FxRefObject 0x00A17C00, then +8/+0xC/+0x10 zeroed) and
// 0x00A0FEF0 (from a string: FxString(const char*, unsigned) 0x0084C930 at +8):
// a 12-byte FxString.
#include "OC3Ent/Face/FxRefObject.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{
class FxRefString : public FxRefObject
{
  public:
    static FxObject *CreateObject();      // 0x00A0FFC0
    static FxClass *ConstructClassDesc(); // 0x00A10030
    FxRefString();                        // 0x00A0FEA0
    FxRefString(const char *str);         // 0x00A0FEF0
    virtual FxClass *vf00();              // 0x00A100E0
    virtual void vf04();                  // 0x00A10100
    virtual ~FxRefString();               // body 0x00A0FF50, deleting 0x00A100C0

    FxString string; // +0x8
};
} // namespace Face
} // namespace OC3Ent
