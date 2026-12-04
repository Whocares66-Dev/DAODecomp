#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Array.h"
#include "Math/Point4f.h"
#include "Math/Vector4f.h"
#include "CSAreaList.h"
#include "Elem8.h"
#include <vector>

// From
// src/Core/0x00573200_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
// FUNCTION: 0x00573200
template <> GraphicsStructures::Array<Math::Point4f>::Array(const Array &other) : data(0)
{
    operator=(other);
}

// From src/Core/0x00573250_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00573250
template <> GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> >::~Array()
{
    if (data)
    {
        delete[] data;
    }
}

// From src/Core/0x005FEAD0_ECBase_ECDynArray_GetCount.cpp
// FUNCTION: 0x005FEAD0
unsigned CSAreaList::GetEntryCount()
{
    return entries.InlineSize();
}

// From src/Core/0x0062D2A0_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x0062D2A0
// The (ability, item) entries of AbilityChains::CollectEntriesNotIn, CreatureAbilities' queued abilities and
// CCCreatureStats::RefreshQueuedAbilities; the default entry is AbilityChains::s_outOfRangeEntry's {0, -1}.
template <> inline __declspec(noinline) ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        Elem8 value(0, 0xffffffff);
        resize(count, value);
    }
}

void dao_emit_ECDynArray_Elem8_ctor(ECBase::ECDynArray<Elem8> *p, unsigned int count)
{
    p->ECBase::ECDynArray<Elem8>::ECDynArray(count);
}
