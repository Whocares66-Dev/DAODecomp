#pragma once

#include "Animation/KeyedEntryList.h"

namespace Graphics { class IBaseObject; }

// std::find at 0x00706470 compares all three fields and advances by 12 bytes.
struct KeyedEntryList::Entry
{
    unsigned key;
    Graphics::IBaseObject *obj;
    unsigned value;

    bool operator==(const Entry &other) const
    {
        return key == other.key && obj == other.obj && value == other.value;
    }
};
