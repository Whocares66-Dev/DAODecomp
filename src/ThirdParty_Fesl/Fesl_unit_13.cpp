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
void UserManagerImpl::FUN_004432C0(UserKey *value, UserInfo *entry)
{
    if (entry && value)
    {
        PoolNodeList *list = &entries;
        if (list->head)
        {
            PoolNode *node = list->head;
            do
            {
                UserRecordEntry *found = 0;
                if (node)
                {
                    found = static_cast<UserRecordEntry *>(node->GetValue());
                    node = node->next;
                }
                if (static_cast<void *>(entry) == found)
                {
                    found->keys.Erase(*value);
                    listeners.Notify3(&UserManagerListener::vf08, static_cast<void *>(value),
                                      static_cast<void *>(&entry), 1);
                    if (found->keys.Count() == 0)
                        list->Append(found, true);
                    return;
                }
            } while (node);
        }
    }
}

} // namespace Fesl
