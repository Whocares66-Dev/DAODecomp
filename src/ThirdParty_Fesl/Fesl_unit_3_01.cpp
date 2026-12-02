// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00442710.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

// Searches the list at +0x18 for the entry whose slot-3 value (GetUnkAC) equals value.
// FUNCTION: 0x00442890
FeslUnknown_0041E270 *FeslUnknown_00442710::FUN_00442890(int value)
{
    FeslUnknown_0041E270 *result = 0;
    FeslUnknown_00422490 *node = entries.head;
    if (node)
    {
        FeslUnknown_00422490 *current = node;
        while (current && !result)
        {
            FeslUnknown_0041E270 *entry = 0;
            if (current)
            {
                entry = static_cast<FeslUnknown_0041E270 *>(current->GetValue());
                current = current->next;
            }
            if (entry->GetUnkAC() == value)
                result = entry;
        }
    }
    return result;
}

} // namespace Fesl
