// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/UserManagerImpl.h"
#include "Fesl/UserManagerListener.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_00443450.h"

namespace Fesl
{

// Searches the list for an object and updates its tree and registration.
// From src/ThirdParty_Fesl/0x004432C0_FUN_004432C0.cpp
// FUNCTION: 0x004432C0
void UserManagerImpl::FUN_004432C0(FeslUnknown_004424B0 *value, FeslUnknown_0041E270 *entry)
{
    if (entry && value)
    {
        FeslUnknown_004425C0 *list = &entries;
        if (list->head)
        {
            FeslUnknown_00422490 *node = list->head;
            do
            {
                FeslUnknown_00443450 *found = 0;
                if (node)
                {
                    found = static_cast<FeslUnknown_00443450 *>(node->GetValue());
                    node = node->next;
                }
                if (reinterpret_cast<void *>(entry) == found)
                {
                    found->keys.FUN_00442E80(*value);
                    listeners.FUN_004380E0(ListenerSlot(&UserManagerListener::vf08), reinterpret_cast<int>(value),
                                           reinterpret_cast<int>(&entry), 1);
                    if (found->keys.Count() == 0)
                        list->FUN_004425C0(found, true);
                    return;
                }
            } while (node);
        }
    }
}

} // namespace Fesl
