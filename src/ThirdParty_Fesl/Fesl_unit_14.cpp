#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_00443450.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/UserManagerListener.h"
#include <string.h>

// Finds or creates an entry and adds a value to its tree, notifying on
// insertion.
// From src/ThirdParty_Fesl/0x00443630_FUN_00443630.cpp
// FUNCTION: 0x00443630
Fesl::UserInfo *Fesl::UserManagerImpl::FUN_00443630(UserKey *value, __int64 id, const char *name)
{
    if (!value || id < 0)
        return 0;

    bool inserted = false;
    PoolNode *head = entries.head;
    UserRecordEntry *entry;
    if (head)
    {
        PoolNode *node = head;
        do
        {
            entry = 0;
            if (node)
            {
                entry = static_cast<UserRecordEntry *>(node->GetValue());
                node = node->next;
            }
            if (id > 0 && static_cast<__int64>(entry->user.GetUnk88()) == id)
                goto found;
            if (strcmp(entry->user.GetUnk04(), name) == 0)
                goto found;
        } while (node);
    }
    entry = static_cast<UserRecordEntry *>(entries.SetAt(-1, 0));
found:
    entry->user.FUN_004255D0(name, static_cast<int>(id), static_cast<int>(static_cast<unsigned __int64>(id) >> 32));
    {
        bool absent;
        {
            UserKeySet::Iterator it = entry->keys.Find(*value);
            absent = (it.node == entry->keys.EndNode());
        }
        if (absent)
        {
            int flag;
            *(bool *)&flag = false;
            entry->keys.Insert(*value, flag);
            inserted = true;
        }
    }
    if (!value->highKey)
        unk30 = entry;
    if (inserted)
    {
        UserRecordEntry *notified = entry;
        listeners.Notify3((ListenerList::Callback3)ListenerSlot(&UserManagerListener::vf04),
                          reinterpret_cast<int>(value), reinterpret_cast<int>(&notified), 1);
    }
    return &entry->user;
}
