#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "CameraControllerExplore.h"
#include "PartyMemberRecord.h"
#include "SmartData/Attribute.h"

class SoundEventInstance;

using ECBase::ECDynArray;
using SmartData::Attribute;

// FUNCTION: 0x006336A0 std::operator==<SmartData::Attribute<bool>>
// FUNCTION: 0x00633730 ECBase::ECDynArray<Attribute<bool> >::operator==
template bool ECBase::ECDynArray<Attribute<bool> >::operator==(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633750 ECBase::ECDynArray<Attribute<bool> >::operator!=
template bool ECBase::ECDynArray<Attribute<bool> >::operator!=(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633D90 ECBase::ECDynArray<Attribute<bool> >::ECDynArray
template ECBase::ECDynArray<Attribute<bool> >::ECDynArray(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633DF0 ECBase::ECDynArray<Attribute<bool> >::operator=
template ECBase::ECDynArray<Attribute<bool> > &ECBase::ECDynArray<Attribute<bool> >::operator=(
    const ECBase::ECDynArray<Attribute<bool> > &);

// SoundEmitter's instance list uses the executable's folded Clear for 4-byte
// elements.
// FUNCTION: 0x00634F20
template <> inline __declspec(noinline) void ECDynArray<SoundEventInstance *>::Clear(bool freeMemory)
{
    if (freeMemory)
    {
        clear();
        std::vector<SoundEventInstance *>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}
extern __declspec(selectany) void (ECDynArray<SoundEventInstance *>::*const g_emit_SoundEventInstancePtr_Clear)(bool) =
    &ECDynArray<SoundEventInstance *>::Clear;

// FUNCTION: 0x00635100 ECBase::ECDynArray<Attribute<bool> >::ECDynArray
template ECBase::ECDynArray<Attribute<bool> >::ECDynArray(unsigned int);

// FUNCTION: 0x00635180 ECBase::ECDynArray<Attribute<bool> >::Resize
template void ECBase::ECDynArray<Attribute<bool> >::Resize(unsigned int);

// Folded identically with 0x006352C0 (std::vector<void *>::~vector is inlined here).
template void ECBase::ECDynArray<void *>::DeleteAll(bool);

// FUNCTION: 0x006352C0 ECBase::ECDynArray<PartyMemberRecord *>::DeleteAll
template void ECBase::ECDynArray<PartyMemberRecord *>::DeleteAll(bool);
template void ECBase::ECDynArray<ActivePartyMember *>::DeleteAll(bool);
