#pragma once
// OC3Ent::Face::FxAnimGroup: 0x14 bytes. Base FxNamedObject (name at +4) (RTTI:
// FxNamedObject, FxObject, FxUseAllocator). Size: the scalar deleting
// destructor 0x00A0CCD0 frees 0x14. Slots (vftable 0x00B57374): 0 0x00A0D230, 1
// 0x00A0D250, 2 0x00A0CCD0 (scalar deleting destructor), 3 0x00A0DB50. Members
// from the constructor 0x00A0CC80 (FxNamedObject::FxNamedObject 0x00A12B60,
// then +8/+0xC/+0x10 zeroed) and the destructor 0x00A0CC20 (0x00A0C980 destroys
// the +8 array: 0x54-byte elements through the virtual deleting destructor,
// FxAnim).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxAnim.h"

namespace OC3Ent
{
namespace Face
{
class FxAnimGroup : public FxNamedObject
{
  public:
    FxAnimGroup();                                    // 0x00A0CC80
    FxAnimGroup(const FxAnimGroup &other);            // 0x00A0D910
    virtual FxClass *vf00();                          // 0x00A0D230
    virtual void vf04();                              // 0x00A0D250
    virtual ~FxAnimGroup();                           // body 0x00A0CC20, deleting 0x00A0CCD0
    virtual void Serialize(FxArchive &arc);           // 0x00A0DB50
    FxAnimGroup &operator=(const FxAnimGroup &other); // 0x00A0D980

    FxArray<FxAnim> anims; // +0x8

    __forceinline unsigned FindAnimIndex(const FxName &animation)
    {
        const unsigned count = anims.count;
        for (unsigned index = 0; index < count; ++index)
        {
            FxAnim &candidate = anims[index];
            if (candidate.name == animation)
                return index;
        }
        return ~0u;
    }

    // 0x00C4BD5C: the name FxActor::FxActor 0x00A0AF20 gives the actor's default
    // group; FxActor::Serialize 0x00A0AD00 moves the group of this name out of an
    // old archive's array into the default group.
    static FxName Default;
};

template <> inline FxArray<FxAnimGroup>::~FxArray()
{
    Clear();
}
} // namespace Face
} // namespace OC3Ent
