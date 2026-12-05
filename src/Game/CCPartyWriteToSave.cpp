#include <Gff4/BlockRef.h>
#include <ECBase/ECDynArray.h>
#include <CCParty.h>
#include <CClientExoApp.h>
#include <SaveGame.h>
#include <CCCreature.h>
#include <PlotManager.h>
#include <Inventory.h>
#include <Backpack.h>
#include <PlotItems.h>
#include <CCItem.h>
#include <PartyMemberApproval.h>
#include <Gff4/Block.h>
#include <Gff4/Field.h>
#include <Gff4/FieldIds.h>
#include <Gff4/File.h>
#include <Gff4/TemplateView.h>
#include <string.h>
template __forceinline void std::vector<unsigned int>::push_back(const unsigned int &);

// Keep the integer writers visible to VC8 so it can reuse both approval field temporaries.
inline __declspec(noinline) void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int *value)
{
    memcpy(static_cast<unsigned char *>(data) + offset, value, sizeof(*value));
}
inline __declspec(noinline) void Gff4::BlockRef::SetInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int w = field->typeWord;
        bool neg = ((w >> 0x1f) & 1) != 0;
        bool b29 = ((w >> 0x1d) & 1) != 0;
        bool b30 = ((w >> 0x1e) & 1) != 0;
        if (!neg && !b29 && !b30 && (w & 0xffff) == 5)
        {
            block->WriteUint32(field->offset + blockOffset, static_cast<const unsigned int *>(value));
        }
    }
}
inline __declspec(noinline) void Gff4::BlockRef::SetUInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        unsigned char a = (unsigned char)(flags >> 31) & 1;
        if (a)
            return;
        unsigned char b = (unsigned char)(flags >> 29) & 1;
        if (b)
            return;
        unsigned char c = (unsigned char)(flags >> 30) & 1;
        if (c)
            return;
        if ((flags & 0xffff) == 4)
        {
            block->WriteUint32(field->offset + blockOffset, static_cast<const unsigned int *>(value));
        }
    }
}

// FUNCTION: 0x006343A0
void CCParty::WriteToSave()
{
    Gff4::BlockRef root;
    SaveGame *save = g_clientExoApp->saveGame;
    save->GetPartyListStruct(&root);
    if (!root.block)
        return;
    CGameObject::SaveToStruct(&root);
    Gff4::BlockRef memberList;
    root.GetStructListField(&memberList, Gff4::FieldId::SavegamePartyPoolMembers);
    memberList.ResizeList(0);
    {
        unsigned hero = g_clientExoApp->GetParty()->GetHero();
        ECBase::ECDynArray<unsigned> *pool = poolMembers.GetValueAddress();
        ECBase::ECDynArray<unsigned> *active = &activePartyIds;
        memberList.ResizeList(pool->InlineSize() - 1);
        unsigned writtenMembers = 0;
        for (unsigned i = 0; i < active->size(); ++i)
        {
            if ((*active)[i] != hero)
            {
                CCObject *object = g_clientExoApp->GetObjectById((*active)[i]);
                if (object)
                {
                    Gff4::BlockRef entry;
                    memberList.GetStructListElement(&entry, writtenMembers);
                    if (entry.block)
                    {
                        object->GetCreature()->SaveToStruct(&entry);
                        ++writtenMembers;
                    }
                }
            }
        }
        for (unsigned i = 0; i < pool->size(); ++i)
        {
            if ((*pool)[i] != hero && !active->VectorContains((*pool)[i]))
            {
                CCObject *object = g_clientExoApp->GetObjectById((*pool)[i]);
                if (object)
                {
                    Gff4::BlockRef entry;
                    memberList.GetStructListElement(&entry, writtenMembers);
                    if (entry.block)
                    {
                        object->GetCreature()->SaveToStruct(&entry);
                        ++writtenMembers;
                    }
                }
            }
        }
    }
    {
        unsigned leaderId = leader.Get();
        root.SetUInt32(Gff4::FieldId::SavegamePartyLeader, &leaderId);
    }
    {
        unsigned controlledId;
        if (!g_clientExoApp)
            controlledId = -1;
        else
            controlledId = g_clientExoApp->GetControlledCreatureId();
        root.SetUInt32(Gff4::FieldId::SavegameSelectedCharacter, &controlledId);
    }
    Gff4::BlockRef plot = root.GetStructField(Gff4::FieldId::SavegamePlotManager);
    if (plot.block && plotManager)
        plotManager->WriteToSave(&plot);
    if (inventory)
        inventory->Save(&root);
    Gff4::BlockRef seen;
    root.GetStructFieldRef(&seen, Gff4::FieldId::SavegamePartySeenLines);
    if (seen.block)
    {
        unsigned n = seenLines.InlineSize();
        seen.ResizeList(n);
        for (unsigned i = 0; i < n; ++i)
        {
            seen.SetListElementDword(i, reinterpret_cast<int *>(&seenLines[i]));
        }
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyAutoLevelDefault))
    {
        unsigned char value = autoLevelDefault.Get();
        root.SetUInt8(Gff4::FieldId::SavegamePartyAutoLevelDefault, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyQuickbarLocked))
    {
        unsigned char value = quickbarLocked.Get();
        root.SetUInt8(Gff4::FieldId::SavegamePartyQuickbarLocked, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyHoldPositions))
    {
        unsigned char value = holdPositions.Get();
        root.SetUInt8(Gff4::FieldId::SavegamePartyHoldPositions, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegamePartyRunInDriveMode))
    {
        unsigned char value = runWalk;
        root.SetUInt8(Gff4::FieldId::SavegamePartyRunInDriveMode, &value);
    }
    if (root.HasField(Gff4::FieldId::SavegameQbarExpansionValue))
    {
        float value = quickbarExpandValue.Get();
        root.SetFloat(Gff4::FieldId::SavegameQbarExpansionValue, &value);
    }
    {
        unsigned value = partyPickerGuiStatus.Get();
        root.SetUInt32(Gff4::FieldId::SavegamePartyPickerGUIStatus, &value);
    }
    {
        unsigned char value = inventory->backpack.Get()->GetSortMode();
        root.SetUInt8(Gff4::FieldId::SavegamePartyBackpackSort, &value);
    }

    if (root.HasField(Gff4::FieldId::SavegamePartyApprovalList))
    {
        Gff4::BlockRef approvals;
        root.GetStructListField(&approvals, Gff4::FieldId::SavegamePartyApprovalList);
        ECBase::ECDynArray<PartyMemberApproval *> entries(*approval.GetValueAddress());
        unsigned n = entries.InlineSize();
        approvals.ResizeList(n);
        Gff4::BlockRef entry(0, 0, 0);
        for (unsigned i = 0; i < n; i++)
        {
            Gff4::BlockRef result;
            entry = *static_cast<Gff4::BlockRef *>(approvals.GetStructListElement(&result, i));
            unsigned objectId = entries[i]->objectId.Get();
            entry.SetUInt32(Gff4::FieldId::SavegamePartyApprovalID, &objectId);
            int value = entries[i]->approval.Get();
            entry.SetInt32(Gff4::FieldId::SavegamePartyApprovalLevel, &value);
            if (entry.HasField(Gff4::FieldId::SavegamePartyApprovalDesc))
                entry.SetTlkString(Gff4::FieldId::SavegamePartyApprovalDesc, entries[i]->desc.GetValueAddress());
        }
    }

    if (root.HasField(Gff4::FieldId::SavegamePartyItemStorageList))
    {
        Gff4::BlockRef items;
        root.GetStructListField(&items, Gff4::FieldId::SavegamePartyItemStorageList);
        Map<unsigned, PartyStoredItem> *stored = &storedItems;
        items.ResizeList(stored->entries.size());
        Map<unsigned, PartyStoredItem>::Iterator cursor;
        if (stored->entries.size() == 0)
            cursor.valid = false;
        else
        {
            cursor.it = stored->entries.begin();
            cursor.valid = true;
        }
        unsigned index = 0;
        while (cursor.valid)
        {
            Gff4::BlockRef entry;
            items.GetStructListElement(&entry, index);
            const PartyStoredItem &item = storedItems.Value(cursor);
            const unsigned &key = storedItems.Key(cursor);
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageItem, const_cast<unsigned *>(&key));
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageOwner, const_cast<unsigned *>(&item.ownerId));
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageSlot, const_cast<unsigned *>(&item.slot));
            entry.SetUInt32(Gff4::FieldId::SavegamePartyItemStorageWeaponset, const_cast<int *>(&item.weaponSet));
            stored->Next(cursor);
            ++index;
        }
    }

    if (root.HasField(Gff4::FieldId::SavegamePartyNewItemList))
    {
        ECBase::ECDynArray<unsigned int> ids(0);
        {
            unsigned n = inventory->backpack.Get()->ItemLocation::GetItemCount();
            for (unsigned i = 0; i < n; ++i)
            {
                CCItem *item = inventory->backpack.Get()->GetItemByIndex(i);
                if (item && item->newlyAcquired.Get())
                {
                    unsigned int id = item->CGameObject_data.Get();
                    ids.push_back(id);
                }
            }
        }
        {
            unsigned n = inventory->plotItems.Get()->ItemLocation::GetItemCount();
            for (unsigned i = 0; i < n; ++i)
            {
                CCItem *item = inventory->plotItems.Get()->GetItemByIndex(i);
                if (item && item->newlyAcquired.Get())
                {
                    unsigned int id = item->CGameObject_data.Get();
                    ids.push_back(id);
                }
            }
        }
        Gff4::BlockRef acquiredItems;
        root.GetStructListField(&acquiredItems, Gff4::FieldId::SavegamePartyNewItemList);
        unsigned acquiredCount = ids.InlineSize();
        acquiredItems.ResizeList(acquiredCount);
        for (unsigned i = 0; i < acquiredCount; ++i)
        {
            Gff4::BlockRef element;
            acquiredItems.GetStructListElement(&element, i);
            element.SetUInt32(Gff4::FieldId::SavegamePartyNewItemID, &ids[i]);
        }
    }
}
