#include "CCParty.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "SaveGame.h"
#include "PlotManager.h"
#include "Inventory.h"
#include "Backpack.h"
#include "LocString.h"
#include "Gff4/BlockRef.h"

extern CClientExoApp *g_clientExoApp;
extern unsigned int g_inventoryFlags;

struct InventoryFlagsLoadGuard
{
    unsigned int saved;
    __forceinline InventoryFlagsLoadGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= 2;
    }
    __forceinline ~InventoryFlagsLoadGuard()
    {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x00637D50
void CCParty::Load()
{
    SaveGame *saveGame = g_clientExoApp->saveGame;
    Gff4::BlockRef root;
    saveGame->GetPartyListStruct(&root);
    if (root.block)
    {
        Gff4::BlockRef entry;
        entry.block = 0;
        entry.blockOffset = 0;
        entry.offset = 0;
        Gff4::BlockRef creatures;
        root.GetStructListField(&creatures, 0x3f4c);
        if (creatures.block)
        {
            unsigned int count = creatures.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef element;
                entry = *static_cast<Gff4::BlockRef *>(creatures.GetStructListElement(&element, i));
                if (entry.block)
                {
                    unsigned int noId = 0xffffffff;
                    unsigned int id = entry.GetRawDword(0x17, &noId);
                    if (!g_clientExoApp->GetCreatureById(id))
                    {
                        CCCreature *creature = new CCCreature(id, 0, 1);
                        if (creature)
                        {
                            if (!creature->Load(0, 0, &entry, 1))
                                delete creature;
                            else
                                creature->RestoreState();
                        }
                    }
                }
            }
        }

        {
            unsigned int current = leader.Get();
            SetLeader(root.GetRawDword(0x3f96, &current));
        }
        {
            unsigned int noId = 0xffffffff;
            controlledIdAcrossLoad = root.GetRawDword(0x3f8e, &noId);
        }

        Gff4::BlockRef plot = root.GetStructField(0x4010);
        if (plot.block)
        {
            EnsurePlotManager();
            if (plotManager)
                plotManager->Load(&plot);
        }

        if (inventory)
        {
            InventoryFlagsLoadGuard guard;
            inventory->Load(&root);
        }

        Gff4::BlockRef seen;
        root.GetStructFieldRef(&seen, 0x4077);
        if (seen.block)
        {
            unsigned int count = seen.GetListCount();
            seenLines.resize(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                unsigned int *line = seenLines.GetOrDefault(i);
                *line = seen.GetListElementDword(i);
            }
        }

        unsigned char flag;
        if (root.HasField(0x3fa3))
        {
            flag = 0;
            autoLevelDefault.Set(root.GetUInt8(0x3fa3, &flag) == 1);
        }
        if (root.HasField(0x3fa4))
        {
            flag = 0;
            quickbarLocked.Set(root.GetUInt8(0x3fa4, &flag) == 1);
        }
        if (root.HasField(0x3fa5))
        {
            flag = 0;
            holdPositions.Set(root.GetUInt8(0x3fa5, &flag) == 1);
        }
        if (root.HasField(0x3fa6) && !root.IsFieldUnset(0x3fa6))
        {
            flag = 0;
            runWalk = root.GetUInt8(0x3fa6, &flag) == 1;
        }
        if (root.HasField(0x3fb6) && !root.IsFieldUnset(0x3fb6))
        {
            float expand = 0.0f;
            quickbarExpandValue.Set(root.GetFloat(0x3fb6, expand));
        }
        {
            unsigned int status = 2;
            partyPickerGuiStatus.Set(root.GetRawDword(0x3f92, &status));
        }

        if (!root.IsFieldUnset(0x3fab))
        {
            unsigned int noSort = 0;
            unsigned char sort = root.GetUInt8(0x3fab, reinterpret_cast<unsigned char *>(&noSort));
            Backpack *backpack = *inventory->backpack.GetValueAddress();
            backpack->sortMode.Set(sort);
        }

        if (root.HasField(0x3f93))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x3f93);
            if (list.block)
            {
                Gff4::BlockRef approvalEntry;
                approvalEntry.block = 0;
                approvalEntry.blockOffset = 0;
                approvalEntry.offset = 0;
                unsigned int count = list.GetListCount();
                unsigned int i = 0;
                if (i < count)
                {
                    unsigned int noFollower = 0;
                    unsigned int noApproval = 0;
                    do
                    {
                        Gff4::BlockRef element;
                        approvalEntry = *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&element, i));
                        LocString description;
                        int follower = approvalEntry.GetRawDword(0x3f94, &noFollower);
                        int approvalValue = approvalEntry.GetRawDword(0x3f95, &noApproval);
                        if (approvalEntry.HasField(0x3fa9) && !approvalEntry.IsFieldUnset(0x3fa9))
                        {
                            unsigned int noText = 0;
                            approvalEntry.GetTlkString(0x3fa9, *reinterpret_cast<const LocString *>(&noText))
                                .CopyTo(&description);
                        }
                        SetApprovalEnabled(follower, true);
                        ModifyFollowerApproval(follower, approvalValue);
                        ForScript_SetFollowerApprovalDescription(follower, description);
                    } while (++i < count);
                }
            }
        }

        if (root.HasField(0x3fa0))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x3fa0);
            unsigned int count = list.GetListCount();
            unsigned int i = 0;
            if (i < count)
            {
                unsigned int noKey = 0;
                unsigned int noOwner = 0;
                unsigned int noSlot = 0;
                unsigned int noWeaponSet = 0;
                do
                {
                    Gff4::BlockRef element;
                    list.GetStructListElement(&element, i);
                    unsigned int key = element.GetRawDword(0x3f9c, &noKey);
                    unsigned int ownerId = element.GetRawDword(0x3f9d, &noOwner);
                    unsigned int slot = element.GetRawDword(0x3f9e, &noSlot);
                    int weaponSet = element.GetRawDword(0x3f9f, &noWeaponSet);
                    PartyStoredItem item;
                    item.ownerId = ownerId;
                    item.slot = slot;
                    item.weaponSet = weaponSet;
                    storedItems.entries[key] = item;
                } while (++i < count);
            }
        }

        if (root.HasField(0x3fa2))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x3fa2);
            unsigned int count = list.GetListCount();
            unsigned int i = 0;
            if (i < count)
            {
                unsigned int noItem = 0;
                do
                {
                    Gff4::BlockRef element;
                    list.GetStructListElement(&element, i);
                    unsigned int id = element.GetRawDword(0x3fa1, &noItem);
                    if (g_clientExoApp)
                    {
                        CCItem *item = g_clientExoApp->GetItemById(id);
                        if (item)
                            item->newlyAcquired.Set(true);
                    }
                } while (++i < count);
            }
        }
    }
    vf64();
}
