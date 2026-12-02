#pragma once

#include "Animation/KeyedEntryList.h"

class AnimModel;

// std::find at 0x00706470 compares all three fields and advances by 12 bytes.
struct KeyedEntryList::Entry
{
    unsigned key;
    AnimModel *obj;
    unsigned value;

    bool operator==(const Entry &other) const
    {
        return key == other.key && obj == other.obj && value == other.value;
    }
};
