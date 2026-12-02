#pragma once
#include "GameModePartyPicker.h"

// The sort at 0x0076ABD0 passes a one-byte comparator to the STL heap helpers.
// The comparison in 0x00766890 takes the entries by value.
struct PartyPickerEntryLess
{
    __forceinline bool operator()(GameModePartyPicker::StageEntry left, GameModePartyPicker::StageEntry right) const
    {
        return left.sortKey < right.sortKey;
    }
};
