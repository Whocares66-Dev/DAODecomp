#pragma once
#include <hash_map>
#include "ECBase/ECString.h"

// One model use counted by CountModelUses (CRoom 0x005D3430, CExteriorChunk): the model name with its node and
// primitive totals, keyed case-insensitively by name.
struct RoomModelUse
{
    ECBase::ECString name;
    unsigned int renderableNodes;
    int primitives;
};

struct RoomModelUseCompare : stdext::hash_compare<RoomModelUse>
{
    size_t operator()(const RoomModelUse &key) const
    {
        return const_cast<ECBase::ECString &>(key.name).LowerCaseCrc32();
    }

    bool operator()(const RoomModelUse &left, const RoomModelUse &right) const
    {
        return const_cast<ECBase::ECString &>(left.name).LowerCaseCrc32() <
               const_cast<ECBase::ECString &>(right.name).LowerCaseCrc32();
    }
};

typedef stdext::hash_map<RoomModelUse, int, RoomModelUseCompare> RoomModelCounts;
