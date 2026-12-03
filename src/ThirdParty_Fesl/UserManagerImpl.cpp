// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/UserManagerImpl.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

// Searches the list at +0x18 for the entry whose slot-3 value (GetUnkAC) equals value.
// FUNCTION: 0x00442890
UserInfo *UserManagerImpl::FUN_00442890(int value)
{
    UserInfo *result = 0;
    PoolNode *node = entries.head;
    if (node)
    {
        PoolNode *current = node;
        while (current && !result)
        {
            UserInfo *entry = 0;
            if (current)
            {
                entry = static_cast<UserInfo *>(current->GetValue());
                current = current->next;
            }
            if (entry->GetUnkAC() == value)
                result = entry;
        }
    }
    return result;
}

void UserManagerImpl::vf48(int, int, int)
{
}

} // namespace Fesl
