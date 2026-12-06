#include "PCH/GamePCH.h"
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
#include "Gff4/FieldIds.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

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
        root.GetStructListField(&creatures, Gff4::FieldId::SavegamePartyPoolMembers);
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
                    unsigned int id = entry.GetRawDword(Gff4::FieldId::ObjectID, &noId);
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
            SetLeader(root.GetRawDword(Gff4::FieldId::SavegamePartyLeader, &current));
        }
        {
            unsigned int noId = 0xffffffff;
            controlledIdAcrossLoad = root.GetRawDword(Gff4::FieldId::SavegameSelectedCharacter, &noId);
        }

        Gff4::BlockRef plot = root.GetStructField(Gff4::FieldId::SavegamePlotManager);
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
        root.GetStructFieldRef(&seen, Gff4::FieldId::SavegamePartySeenLines);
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
        if (root.HasField(Gff4::FieldId::SavegamePartyAutoLevelDefault))
        {
            flag = 0;
            autoLevelDefault.Set(root.GetUInt8(Gff4::FieldId::SavegamePartyAutoLevelDefault, &flag) == 1);
        }
        if (root.HasField(Gff4::FieldId::SavegamePartyQuickbarLocked))
        {
            flag = 0;
            quickbarLocked.Set(root.GetUInt8(Gff4::FieldId::SavegamePartyQuickbarLocked, &flag) == 1);
        }
        if (root.HasField(Gff4::FieldId::SavegamePartyHoldPositions))
        {
            flag = 0;
            holdPositions.Set(root.GetUInt8(Gff4::FieldId::SavegamePartyHoldPositions, &flag) == 1);
        }
        if (root.HasField(Gff4::FieldId::SavegamePartyRunInDriveMode) &&
            !root.IsFieldUnset(Gff4::FieldId::SavegamePartyRunInDriveMode))
        {
            flag = 0;
            runWalk = root.GetUInt8(Gff4::FieldId::SavegamePartyRunInDriveMode, &flag) == 1;
        }
        if (root.HasField(Gff4::FieldId::SavegameQbarExpansionValue) &&
            !root.IsFieldUnset(Gff4::FieldId::SavegameQbarExpansionValue))
        {
            float expand = 0.0f;
            quickbarExpandValue.Set(root.GetFloat(Gff4::FieldId::SavegameQbarExpansionValue, expand));
        }
        {
            unsigned int status = 2;
            partyPickerGuiStatus.Set(root.GetRawDword(Gff4::FieldId::SavegamePartyPickerGUIStatus, &status));
        }

        if (!root.IsFieldUnset(Gff4::FieldId::SavegamePartyBackpackSort))
        {
            unsigned int noSort = 0;
            unsigned char sort =
                root.GetUInt8(Gff4::FieldId::SavegamePartyBackpackSort, reinterpret_cast<unsigned char *>(&noSort));
            Backpack *backpack = *inventory->backpack.GetValueAddress();
            backpack->sortMode.Set(sort);
        }

        if (root.HasField(Gff4::FieldId::SavegamePartyApprovalList))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SavegamePartyApprovalList);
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
                        int follower = approvalEntry.GetRawDword(Gff4::FieldId::SavegamePartyApprovalID, &noFollower);
                        int approvalValue =
                            approvalEntry.GetRawDword(Gff4::FieldId::SavegamePartyApprovalLevel, &noApproval);
                        if (approvalEntry.HasField(Gff4::FieldId::SavegamePartyApprovalDesc) &&
                            !approvalEntry.IsFieldUnset(Gff4::FieldId::SavegamePartyApprovalDesc))
                        {
                            unsigned int noText = 0;
                            approvalEntry
                                .GetTlkString(Gff4::FieldId::SavegamePartyApprovalDesc,
                                              *reinterpret_cast<const LocString *>(&noText))
                                .CopyTo(&description);
                        }
                        SetApprovalEnabled(follower, true);
                        ModifyFollowerApproval(follower, approvalValue);
                        ForScript_SetFollowerApprovalDescription(follower, description);
                    } while (++i < count);
                }
            }
        }

        if (root.HasField(Gff4::FieldId::SavegamePartyItemStorageList))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SavegamePartyItemStorageList);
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
                    unsigned int key = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageItem, &noKey);
                    unsigned int ownerId = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageOwner, &noOwner);
                    unsigned int slot = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageSlot, &noSlot);
                    int weaponSet = element.GetRawDword(Gff4::FieldId::SavegamePartyItemStorageWeaponset, &noWeaponSet);
                    PartyStoredItem item;
                    item.ownerId = ownerId;
                    item.slot = slot;
                    item.weaponSet = weaponSet;
                    storedItems.entries[key] = item;
                } while (++i < count);
            }
        }

        if (root.HasField(Gff4::FieldId::SavegamePartyNewItemList))
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SavegamePartyNewItemList);
            unsigned int count = list.GetListCount();
            unsigned int i = 0;
            if (i < count)
            {
                unsigned int noItem = 0;
                do
                {
                    Gff4::BlockRef element;
                    list.GetStructListElement(&element, i);
                    unsigned int id = element.GetRawDword(Gff4::FieldId::SavegamePartyNewItemID, &noItem);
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
