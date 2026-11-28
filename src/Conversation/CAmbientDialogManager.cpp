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
#include "EclipseGame.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"

typedef ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> EntryMap;
typedef EntryMap::Base::value_type EntryPair;
typedef EntryMap::Base::_Mybase EntryHash;

template <> std::pair<EntryMap::Iterator, bool> EntryHash::insert(const EntryPair &);

static __forceinline void AddSaveField(Gff4::Template &saveTemplate, unsigned int id, unsigned int type)
{
    Gff4::FieldType typeWord(type);
    saveTemplate.AddField(id, typeWord);
}

static __forceinline double CurrentTime(EclipseGame *game)
{
    return game->timerB4->GetTotalSeconds();
}

static __forceinline void SetUInt32Const(Gff4::BlockRef &ref, unsigned int fieldId, const unsigned int &value)
{
    ref.SetUInt32(fieldId, (void *)&value);
}

static __forceinline void UnloadBank(const ECBase::ECString &bank)
{
    SoundManager::Get()->UnloadProject((void *)&bank, 0);
}

// FUNCTION: 0x006FE900
void CAmbientDialogManager::WriteToSave(Gff4::BlockRef *saveStruct)
{
    if (!saveStruct->block)
        return;

    Gff4::BlockRef list;
    saveStruct->GetStructListField(&list, 0x4092);
    if (!list.block)
        return;

    list.ResizeList(entries.size());
    unsigned int index = 0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *>::Cursor it = entries.First();
    while (it.second)
    {
        AmbientDialogEntry *entry = entries.GetValue(it);
        if (entry)
        {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, index++);
            elem.SetUInt32(0x4093, &entry->owner);
            elem.SetUInt32(0x4094, &entry->speaker);
            elem.SetStringById(0x4095, &entry->conversation->GetResRef());
            Conversation *conv = entry->conversation;
            unsigned int line = (unsigned int)conv->currentLine;
            SetUInt32Const(elem, 0x4096, conv->GetLineLocString(line).stringId + 0u);
        }
        entries.Next(it);
    }
}

// FUNCTION: 0x006FECA0
int CAmbientDialogManager::DefineSaveStruct(Gff4::Template *saveTemplate, Gff4::RootedFile *file)
{
    Gff4::Template barkTemplate(0x44424d41);
    AddSaveField(barkTemplate, 0x4093, 4);
    AddSaveField(barkTemplate, 0x4094, 4);
    AddSaveField(barkTemplate, 0x4095, 0xe);
    AddSaveField(barkTemplate, 0x4096, 4);
    unsigned int barkType = file->AddTemplate(&barkTemplate);
    AddSaveField(*saveTemplate, 0x4092, barkType | 0xc0000000);
    return 0;
}

// From src/Conversation/0x006FEF20_CAmbientDialogManager_CAmbientDialogManager.cpp
// FUNCTION: 0x006FEF20
CAmbientDialogManager::CAmbientDialogManager() : gateWasShut(false), savedBarks(0)
{
}

// FUNCTION: 0x006FEFA0
CAmbientDialogManager *CAmbientDialogManager::Get()
{
    if (s_instance == 0)
    {
        s_instance = new CAmbientDialogManager();
    }
    return s_instance;
}

// FUNCTION: 0x006FF020
void CAmbientDialogManager::EndEntry(unsigned int id, bool flag)
{
    AmbientDialogEntry *entry = *entries.Find(id);
    if (entry)
    {
        CGameObject *gameObject = g_clientExoApp->GetGameObjectById(entry->speaker);
        unsigned int floatyId = entry->floatyId;
        if (floatyId != 0xffffffff)
        {
            FloatyLayer::Get()->RemoveFloaty(floatyId);
            entry->floatyId = 0xffffffff;
        }
        if (gameObject)
        {
            CCObject *object = (CCObject *)gameObject->AsObject();
            if (object)
                object->GetAnimation()->StopVoice(true, flag);
        }
        UnloadBank((const wchar_t *)entry->conversation->GetVOBank());
        CCCreature *creature = g_clientExoApp->GetCreatureById(id);
        if (creature)
            creature->SetLookAtTarget(-1, 1);
        unsigned int otherId = entry->conversation->otherId;
        creature = g_clientExoApp->GetCreatureById(otherId);
        if (creature)
            creature->SetLookAtTarget(-1, 1);
        entries.erase(id);
        Conversation *conversation = entry->conversation;
        if (conversation)
        {
            delete conversation;
            entry->conversation = 0;
        }
        delete entry;
    }
}

// FUNCTION: 0x006FF8E0
void CAmbientDialogManager::Clear(unsigned int objectId, bool all, bool flag)
{
    EntryMap::Cursor cursor = entries.First();
    if (cursor.second)
    {
        do
        {
            AmbientDialogEntry *entry = entries.GetValue(cursor);
            unsigned int id = entries.GetKey(cursor);
            entries.Next(cursor);
            if (all || objectId == id || (entry && entry->conversation->HasParticipant(objectId)))
            {
                EndEntry(id, flag);
            }
        } while (cursor.second);
    }
}

// FUNCTION: 0x006FF9E0
void CAmbientDialogManager::StartAmbient(unsigned int ownerId, Conversation *conversation, bool loadFlag)
{
    Clear(ownerId, false, false);
    AmbientDialogEntry *entry = new AmbientDialogEntry(ownerId, conversation, CurrentTime(EclipseGame::Get()));
    entry->projectLoaded = loadFlag;
    entries.insert(EntryPair(ownerId, entry));
}

// FUNCTION: 0x006FFAA0
bool CAmbientDialogManager::RequestLine(unsigned int key, int speakerId, int listenerId, int line)
{
    AmbientDialogEntry *entry = *entries.Find(key);
    if (entry == 0)
    {
        return false;
    }
    if (!Arm(entry, speakerId, listenerId, line))
    {
        return false;
    }
    if (entry->IsReady())
    {
        return PlayLine(entry);
    }
    return true;
}

// From src/Conversation/0x006FED90_CAmbientDialogManager_ReadFromSave.cpp
#include "SavedBark.h"
#include "ECBase/ECDynArray.h"

static __forceinline void ReadSavedBarkFields(SavedBark *bark, Gff4::BlockRef &element)
{
    unsigned int defaultValue;
    defaultValue = 0;
    bark->owner = (List *)element.GetRawDword(0x4093, &defaultValue);
    defaultValue = 0;
    bark->unk4 = element.GetRawDword(0x4094, &defaultValue);
    defaultValue = 0;
    bark->text = element.GetStringById(0x4095, (void **)&defaultValue);
    defaultValue = 0;
    bark->unk24 = element.GetRawDword(0x4096, &defaultValue);
}

// FUNCTION: 0x006FED90
void CAmbientDialogManager::ReadFromSave(Gff4::BlockRef *saveStruct)
{
    Gff4::BlockRef element;
    Gff4::BlockRef list;
    Gff4::BlockRef temporary;

    if (!saveStruct->block)
        return;
    saveStruct->GetStructListField(&list, 0x4092);
    if (!list.block)
        return;

    const unsigned int count = list.GetListCount();
    // The original reuses the incoming save pointer slot for the loop index.
    unsigned int &index = reinterpret_cast<unsigned int &>(saveStruct);
    for (index = 0; index < count; ++index)
    {
        const Gff4::BlockRef *__restrict source = (const Gff4::BlockRef *)list.GetStructListElement(&temporary, index);
        element = *source;
        if (element.block)
        {
            SavedBark *bark = new SavedBark();
            ReadSavedBarkFields(bark, element);
            savedBarks.push_back(bark);
        }
    }
}
