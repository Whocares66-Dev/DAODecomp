#pragma once
// OC3Ent::Face::FxAnimSet: a named object holding an FxName and an FxAnimGroup
// (+0xC, 0x14 bytes, 0x20 in all). The constructor 0x00A0B560 runs FxName's
// default constructor 0x00A08BA0 on +8 and FxAnimGroup's 0x00A0CC80 on +0xC;
// the scalar deleting destructor 0x00A0B780 frees 0x20.
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxAnimGroup.h"

namespace OC3Ent
{
namespace Face
{
class FxAnimSet : public FxNamedObject
{
  public:
    static FxObject *CreateObject();         // 0x00A0B680
    static FxClass *ConstructClassDesc();    // 0x00A0B6F0
    FxAnimSet();                             // 0x00A0B560
    virtual FxClass *vf00();                 // 0x00A0B7A0
    virtual void vf04();                     // 0x00A0B7C0
    virtual ~FxAnimSet();                    // body 0x00A0B5D0, deleting 0x00A0B780
    virtual void Serialize(FxArchive &arc);  // 0x00A0B640
    const FxAnimGroup &GetAnimGroup() const; // 0x00403C70 (lea eax, [ecx+0xC]; ret: a folded getter)

    FxName owningActorName; // +0x8
    FxAnimGroup animGroup;  // +0xC
};
} // namespace Face
} // namespace OC3Ent
