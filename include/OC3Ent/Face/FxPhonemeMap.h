#pragma once
#include "OC3Ent/Face/FxName.h"
// OC3Ent::Face::FxPhonemeMap: 0x1C bytes. Base FxObject only (RTTI: FxObject,
// FxUseAllocator). Size: the scalar deleting destructor 0x00A17800 frees 0x1C;
// the constructor 0x00A177A0 is called after an allocation of push 28. Slots
// (vftable 0x00B579F8): 0 0x00A17960, 1 0x00A17980, 2 0x00A17800 (scalar
// deleting destructor), 3 0x00A17820. Members from the constructor 0x00A177A0
// (FxObject::FxObject 0x00A12A00, +4..+0x18 zeroed) and the destructor
// 0x00A17730: +4 an FxArray of 12-byte records each holding an FxName at record
// offset 4 (destroy loop 0x00A17350), +0x10 an FxArray of FxName (4-byte
// elements, destroy loop 0x00A173B0).
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxArray.h"

namespace OC3Ent
{
namespace Face
{
class FxPhonemeMap : public FxObject
{
  public:
    static FxClass *ConstructClassDesc();   // 0x00A178D0
    virtual void Serialize(FxArchive &arc); // 0x00A17820
    virtual FxClass *vf00();                // 0x00A17960
    virtual void vf04();                    // 0x00A17980
    struct Record
    {
        unsigned int phoneme;
        FxName name;
        float weight; // +0x8 serialized by 0x00A17400
    };

    FxPhonemeMap();          // 0x00A177A0
    virtual ~FxPhonemeMap(); // body 0x00A17730, deleting 0x00A17800

    FxArray<Record> records; // +0x4
    FxArray<FxName> names;   // +0x10
};
} // namespace Face
} // namespace OC3Ent
