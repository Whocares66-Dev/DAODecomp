#include "CAmbientDialogManager.h"
#include "AmbientDialogEntry.h"
#include "Conversation.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "FloatyLayer.h"
#include "SoundManager.h"
#include "AnimBase.h"

static __forceinline void SetUInt32Const(Gff4::BlockRef& ref, unsigned int fieldId, const unsigned int& value)
{
    ref.SetUInt32(fieldId, (void*)&value);
}

static __forceinline void UnloadBank(const ECBase::ECString& bank) { SoundManager::Get()->UnloadProject((void*)&bank, 0); }

// FUNCTION: 0x006FE900
void CAmbientDialogManager::WriteToSave(Gff4::BlockRef* saveStruct)
{
    if (!saveStruct->block)
        return;

    Gff4::BlockRef list;
    saveStruct->GetStructListField(&list, 0x4092);
    if (!list.block)
        return;

    list.ResizeList(entries.size());
    unsigned int index = 0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry*>::Cursor it = entries.First();
    while (it.second) {
        AmbientDialogEntry* entry = entries.GetValue(it);
        if (entry) {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, index++);
            elem.SetUInt32(0x4093, &entry->owner);
            elem.SetUInt32(0x4094, &entry->speaker);
            elem.SetStringById(0x4095, &entry->conversation->GetResRef());
            Conversation* conv = entry->conversation;
            unsigned int line = (unsigned int)conv->currentLine;
            SetUInt32Const(elem, 0x4096, conv->GetLineLocString(line).stringId + 0u);
        }
        entries.Next(it);
    }
}

// FUNCTION: 0x006FF020
void CAmbientDialogManager::EndEntry(unsigned int id, bool flag)
{
    AmbientDialogEntry* entry = *entries.Find(id);
    if (entry) {
        CGameObject* gameObject = g_clientExoApp->GetGameObjectById(entry->speaker);
        unsigned int floatyId = entry->floatyId;
        if (floatyId != 0xffffffff) {
            FloatyLayer::Get()->RemoveFloaty(floatyId);
            entry->floatyId = 0xffffffff;
        }
        if (gameObject) {
            CCObject* object = (CCObject*)gameObject->vf18();
            if (object) object->GetAnimation()->StopVoice(true, flag);
        }
        UnloadBank((const wchar_t*)entry->conversation->GetVOBank());
        CCCreature* creature = g_clientExoApp->GetCreatureById(id);
        if (creature) creature->SetLookAtTarget(-1, 1);
        unsigned int otherId = entry->conversation->otherId;
        creature = g_clientExoApp->GetCreatureById(otherId);
        if (creature) creature->SetLookAtTarget(-1, 1);
        entries.erase(id);
        Conversation* conversation = entry->conversation;
        if (conversation) {
            delete conversation;
            entry->conversation = 0;
        }
        delete entry;
    }
}
