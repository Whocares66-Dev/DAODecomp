// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00437050.h"
#include <string.h>

typedef eastl::list<Fesl::FeslUnknown_00436F30> AwardList;
template <>
template <>
void AwardList::DoInsert<AwardList::const_iterator>(eastl::ListNodeBase *, AwardList::const_iterator,
                                                    AwardList::const_iterator, eastl::false_type);
template <> void eastl::ListBase<Fesl::FeslUnknown_00437050, eastl::allocator>::DoClear();

namespace Fesl
{
static __forceinline FeslUnknown_00429F00 *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<FeslUnknown_00429F00 *>(service->vf00()) : 0;
}

__forceinline FeslUnknown_00436F30::~FeslUnknown_00436F30()
{
    if (Transactions())
        Transactions()->FUN_0042E390(this);
}
} // namespace Fesl

struct FeslU12Record
{
    char pad[0x28];
    char name[32];
    char pad48[4];
    int state;
    char rest[0x14];
};
struct FeslU12Obj
{
    char pad[0x64];
    eastl::list<Fesl::FeslUnknown_00437050> list;
    char pad70[0x70];
    FeslU12Record *first;
    FeslU12Record *last;
    void FUN_0043FB30() throw();
};
// Rebuilds the achievement groups from the current records.
// From src/ThirdParty_Fesl/0x0043FB30_FUN_0043FB30.cpp
// FUNCTION: 0x0043FB30
void FeslU12Obj::FUN_0043FB30() throw()
{
    list.clear();
    for (FeslU12Record *it = first; it != last; ++it)
    {
        if (it->state != 1)
        {
            do
            {
                Fesl::FeslUnknown_00437050 value;
                if (it->name == 0)
                    value.name[0] = 0;
                else
                    strncpy(value.name, it->name, 32);
                list.push_back(value);
            } while (false);
        }
    }
}
