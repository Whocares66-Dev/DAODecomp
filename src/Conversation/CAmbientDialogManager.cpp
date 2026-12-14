// The original translation unit of the object 0x006FE200..0x006FFB00 (cambientdialogmanager.cpp).

#include "PCH/GamePCH.h"
#include "CAmbientDialogManager.h"
#include "AmbientDialogEntry.h"
#include "Conversation.h"
#include "Gff4/ZeroWordDefault.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "Game/ScriptConstants.h"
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
#include "ConversationLine.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "CClientOptions.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "SavedBark.h"
#include "ECBase/ECDynArray.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "Resources.h"
#include "Map.h"
#include "GameModeDialog.h"
#include "LocString.h"
#include "Math/Vector3.h"
#include "Diagnostics.h"

extern CClientOptions *g_ClientOptions;

typedef ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> EntryMap;

static inline double CurrentTime(EclipseGame *game)
{
    return game->timerB4->GetTotalSeconds();
}

static inline void UnloadBank(const ECBase::ECString &bank)
{
    SoundManager::Get()->UnloadProject(&bank, 0);
}

// 0x005C5E80 (xor al,al; ret) is an ICF-folded stub standing for both "logging enabled" and "logging suppressed" in
// different callers.

extern const unsigned int DAT_00AF0468;

// From src/Conversation/0x006FE200_AmbientDialogEntry_AmbientDialogEntry.cpp
// FUNCTION: 0x006FE200
AmbientDialogEntry::AmbientDialogEntry(unsigned int owner, Conversation *conversation, double time)
    : owner(owner), speaker(0xffffffff), listener(0xffffffff), conversation(conversation), timer(0.0f), startTime(time),
      floatyId(-1), revertAnim(false), line(-1), armed(false), projectLoaded(false)
{
}

// From src/Conversation/0x006FE290_AmbientDialogEntry_ReleaseResources.cpp
// FUNCTION: 0x006FE290
AmbientDialogEntry::~AmbientDialogEntry()
{
}

// From src/Conversation/0x006FE2F0_AmbientDialogEntry_IsReady.cpp
// FUNCTION: 0x006FE2F0
bool AmbientDialogEntry::IsReady()
{
    if (armed == false)
    {
        return false;
    }
    if (faceResource.resource != 0)
    {
        int state = faceResource.State();
        if (state < 2 || state > 3)
        {
            return false;
        }
    }
    if (projectLoaded == false && bankResource.resource != 0)
    {
        int state = bankResource.State();
        if (state < 2 || state > 3)
        {
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x006FE340 std::list<std::pair<unsigned int const,AmbientDialogEntry *> >::_Const_iterator<1>::operator++

// FUNCTION: 0x006FE370 stdext::_Hash<stdext::_Hmap_traits<unsigned int,AmbientDialogEntry *> >::lower_bound

// FUNCTION: 0x006FE4A0
bool CAmbientDialogManager::PlayLine(AmbientDialogEntry *entry)
{
    static const float s_lineDelay = 7.0f;
    if (entry == 0)
    {
        return false;
    }
    if (!entry->IsReady())
    {
        return false;
    }
    entry->timer = s_lineDelay;
    entry->armed = false;
    CGameObject *object = g_clientExoApp->GetGameObjectById(entry->speaker);
    if (object == 0)
    {
        return true;
    }
    CCObject *speakerObject = object->AsObject();
    if (speakerObject == 0)
    {
        return true;
    }
    LocString line = entry->conversation->GetLineLocString(entry->line);
    ECBase::ECString bank(entry->conversation->GetVOBank());
    // 0x005C5E80 (xor al,al; ret) is an ICF-folded stub standing for both "logging enabled" and "logging suppressed" in
    // different callers.
    if (IsLogSuppressed())
    {
        ECLog::Log(EngineServices::GetLog(), L".\\cambientdialogmanager.cpp", 0x19d, 0x2b,
                   L"RESREF: %ls AMBIENT_STATEMENT (%ls): %ls", entry->conversation->GetResRef().c_str(),
                   speakerObject->tagText.c_str(), line.GetText()->c_str());
    }
    ECBase::ECString name;
    ECBase::ECString lineName;
    ECBase::ECString eventPath;
    if (!entry->projectLoaded)
    {
        SoundManager::Get()->LoadProject(&bank, false);
        entry->projectLoaded = true;
    }
    name.Assign(entry->conversation->GetVOBank());
    Conversation::BuildVoiceOverName(line.stringId, bank, &eventPath, &lineName);
    name = lineName;
    CCCreature *creature = g_clientExoApp->GetCreatureById(entry->speaker);
    if (creature != 0)
    {
        AnimBase *anim = creature->GetAnimation();
        if (!entry->conversation->IsLineNoVOIngame(entry->line))
        {
            if (entry->faceResource.resource != 0)
            {
                FacialAnimation::FacialAnimationManager::Get()->LoadAnimSetFromHandle(&name, &entry->faceResource);
            }
            if (anim->PlayVoice(name, lineName, eventPath, !(unsigned char)GetEclipseGame()->IsCapturingMovie(), true,
                                &creature->soundEmitter.reverbPreset))
            {
                entry->timer = 2.0f;
            }
        }
        if (!anim->HasVoice() || g_ClientOptions->subtitlesLevel.Get() > 1)
        {
            FloatyLayer::Get()->RemoveFloaty(entry->floatyId);
            entry->floatyId = FloatyLayer::Get()->AddMessageFloaty(speakerObject, line.GetText(), 3, 0xffffff, 0.0f);
        }
    }
    int animId = entry->conversation->GetAnimation(entry->line);
    if (animId != -1)
    {
        speakerObject->Play(animId, 1.0f, -2.0f, true);
    }
    entry->revertAnim = entry->conversation->GetRevertAnim(entry->line);
    if (entry->speaker != entry->listener)
    {
        CCCreature *listener = g_clientExoApp->GetCreatureById(entry->listener);
        if (listener != 0 && creature != 0)
        {
            creature->SetLookAtTarget(listener->CGameObject_data.Get(), 1);
            listener->SetLookAtTarget(creature->CGameObject_data.Get(), 1);
        }
    }
    return true;
}

// From src/Conversation/0x006FE8A0_CAmbientDialogManager_ResetEntryTimers.cpp
// FUNCTION: 0x006FE8A0
void CAmbientDialogManager::ResetEntryTimers()
{
    EntryMap::Cursor c = entries.First();
    while (c.second)
    {
        AmbientDialogEntry *entry = entries.GetValue(c);
        if (entry)
            entry->timer = 0.0;
        entries.Next(c);
    }
}

// FUNCTION: 0x006FE900
void CAmbientDialogManager::WriteToSave(Gff4::BlockRef *saveStruct)
{
    if (!saveStruct->block)
        return;

    Gff4::BlockRef list;
    saveStruct->GetStructListField(&list, Gff4::FieldId::SavegameAmbientDialogList);
    if (!list.block)
        return;

    list.ResizeList(entries.size());
    unsigned int index = 0;
    EntryMap::Cursor it = entries.First();
    while (it.second)
    {
        AmbientDialogEntry *entry = entries.GetValue(it);
        if (entry)
        {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, index++);
            elem.SetUInt32(Gff4::FieldId::SavegameAmbientDialogOwner, entry->owner);
            elem.SetUInt32(Gff4::FieldId::SavegameAmbientDialogSpeaker, entry->speaker);
            elem.SetStringById(Gff4::FieldId::SavegameAmbientDialogResRef, &entry->conversation->GetResRef());
            Conversation *conv = entry->conversation;
            unsigned int line = conv->currentLine;
            elem.SetUInt32(Gff4::FieldId::SavegameAmbientDialogLine, conv->GetLineLocString(line).stringId);
        }
        entries.Next(it);
    }
}

// FUNCTION: 0x0068F180 std::list<std::pair<unsigned int const,AmbientDialogEntry *> >::_Buynode

// FUNCTION: 0x0068F1C0 std::fill<std::_Vector_iterator<stdext::_Hash<stdext::_Hmap_traits<unsigned int,AmbientDialogEntry *> >::_List_position>,std::list<std::pair<unsigned int const,AmbientDialogEntry *> >::_Iterator<1> >

// FUNCTION: 0x0068F300 std::list<std::pair<unsigned int const,AmbientDialogEntry *> >::_Insert<std::list<std::pair<unsigned int const,AmbientDialogEntry *> >::_Const_iterator<1> >

// FUNCTION: 0x006FEAB0 stdext::_Hash<stdext::_Hmap_traits<unsigned int,AmbientDialogEntry *> >::_Copy

// FUNCTION: 0x006FECA0
int CAmbientDialogManager::DefineSaveStruct(Gff4::Template *saveTemplate, Gff4::RootedFile *file)
{
    Gff4::Template barkTemplate(0x44424d41);
    AddField(barkTemplate, Gff4::FieldId::SavegameAmbientDialogOwner, Gff4::kFieldTypeUint32);
    AddField(barkTemplate, Gff4::FieldId::SavegameAmbientDialogSpeaker, Gff4::kFieldTypeUint32);
    AddField(barkTemplate, Gff4::FieldId::SavegameAmbientDialogResRef, Gff4::kFieldTypeString);
    AddField(barkTemplate, Gff4::FieldId::SavegameAmbientDialogLine, Gff4::kFieldTypeUint32);
    unsigned int barkType = file->AddTemplate(&barkTemplate);
    AddField(*saveTemplate, Gff4::FieldId::SavegameAmbientDialogList, barkType | 0xc0000000);
    return 0;
}

// From src/Conversation/0x006FED90_CAmbientDialogManager_ReadFromSave.cpp
// FUNCTION: 0x006FED90
void CAmbientDialogManager::ReadFromSave(Gff4::BlockRef *saveStruct)
{
    Gff4::BlockRef element;
    Gff4::BlockRef list;
    Gff4::BlockRef temporary;

    if (!saveStruct->block)
        return;
    saveStruct->GetStructListField(&list, Gff4::FieldId::SavegameAmbientDialogList);
    if (!list.block)
        return;

    const unsigned int count = list.GetListCount();
    for (unsigned int index = 0; index < count; ++index)
    {
        const Gff4::BlockRef *__restrict source = list.GetStructListElement(&temporary, index);
        element = *source;
        if (element.block)
        {
            SavedBark *bark = new SavedBark();
            bark->owner = element.GetUInt32(Gff4::FieldId::SavegameAmbientDialogOwner, 0u);
            bark->otherId = element.GetUInt32(Gff4::FieldId::SavegameAmbientDialogSpeaker, 0u);
            // The original passes the same four-byte zero default as the surrounding integer fields.
            bark->text = element.GetStringById(Gff4::FieldId::SavegameAmbientDialogResRef,
                                               Gff4::ZeroWordDefault<ECBase::ECString>());
            bark->startStrref = element.GetUInt32(Gff4::FieldId::SavegameAmbientDialogLine, 0u);
            savedBarks.push_back(bark);
        }
    }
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
            CCObject *object = gameObject->AsObject();
            if (object)
                object->GetAnimation()->StopVoice(true, flag);
        }
        UnloadBank(entry->conversation->GetVOBank());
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

// FUNCTION: 0x006FF190
bool CAmbientDialogManager::Arm(AmbientDialogEntry *entry, unsigned int speakerId, unsigned int listenerId, int line)
{
    static const float s_triggerRange = 35.0f;
    if (g_clientExoApp->GetGameModeController()->GetGameMode() == ScriptConst::GM_DIALOG &&
        !g_clientExoApp->GetGameModeController()->currentModeObject->IsFinished())
    {
        GameModeDialog *dialog = GameModeDialog::FromController(*g_clientExoApp->GetGameModeController());
        if (dialog->IsParticipant(speakerId))
            return false;
    }

    EntryMap::Cursor cursor = entries.First();
    while (cursor.second)
    {
        AmbientDialogEntry *other = entries.GetValue(cursor);
        unsigned int id = entries.GetKey(cursor);
        entries.Next(cursor);
        if (id != entry->owner && other && (speakerId == id || other->conversation->HasParticipant(speakerId)))
        {
            if (entry->startTime > other->startTime)
                EndEntry(id, true);
            else
                return false;
        }
    }

    CCCreature *controlled = g_clientExoApp->GetControlledCreature();
    CGameObject *object = g_clientExoApp->GetGameObjectById(speakerId);
    if (!object)
        return true;
    CCObject *speaker = object->AsObject();
    if (!speaker || speaker->GetArea() != controlled->GetArea())
        return true;

    const Math::Vector4f separation(_mm_sub_ps(controlled->position.v, speaker->position.v));
    if (Vector3::Magnitude(separation) <= s_triggerRange)
    {
        entry->speaker = speakerId;
        entry->listener = listenerId;
        entry->line = line;
        LocString loc = entry->conversation->GetLineLocString(line);
        ECBase::ECString faceName = ECBase::ECString(static_cast<unsigned long>(loc.stringId), 0) + L"_m.fxe";
        entry->faceResource = Resources::FindNoWait(faceName, DAT_00AF0468);
        if (!entry->projectLoaded)
        {
            ECBase::ECString bankName = ECBase::ECString(entry->conversation->GetVOBank()) + L".fev";
            entry->bankResource = Resources::FindNoWait(bankName, DAT_00AF0468);
        }
        entry->armed = true;
    }
    return true;
}

static inline bool CanUpdateMode(GameModeController *ctrl)
{
    return ctrl->currentModeObject->RunsAmbientDialog();
}

static inline bool UpdateGate(CAmbientDialogManager *self, CClientExoApp *app)
{
    if (!app->pausedFlag.Get() && CanUpdateMode(g_clientExoApp->gameModeController))
    {
        self->gateWasShut = false;
        return true;
    }
    if (!self->gateWasShut)
        self->ResetEntryTimers();
    self->gateWasShut = true;
    return false;
}

// FUNCTION: 0x006FF570
void CAmbientDialogManager::Update(float dt)
{
    CClientExoApp *app = g_clientExoApp;
    if (!UpdateGate(this, app))
        return;
    {
        EntryMap copy;
        copy.Base::operator=(Get()->entries);
        EntryMap::Cursor it = copy.First();
        if (it.second)
        {
            do
            {
                const unsigned &key = copy.GetKey(it);
                EntryMap &cur = Get()->entries;
                bool has = false;
                if (!cur.empty())
                {
                    EntryMap::Iterator last = cur.end();
                    EntryMap::Iterator found = cur.lower_bound(key);
                    if (found != last)
                        has = true;
                }
                if (has)
                {
                    AmbientDialogEntry *entry = copy.GetValue(it);
                    if (entry)
                    {
                        if (entry->armed)
                        {
                            if (entry->IsReady() && !PlayLine(entry))
                                EndEntry(entry->owner, false);
                        }
                        else
                        {
                            entry->timer -= dt;
                            CGameObject *gameObject = g_clientExoApp->GetGameObjectById(entry->speaker);
                            CCObject *object;
                            if (!gameObject)
                                object = 0;
                            else
                                object = gameObject->AsObject();
                            if (entry->timer <= 0.0f)
                            {
                                if (object)
                                {
                                    AnimBase *anim = object->GetAnimation();
                                    if (anim->HasVoice() && !anim->IsVoiceFinished())
                                        goto nextEntry;
                                }
                                FloatyLayer::Get()->RemoveFloaty(entry->floatyId);
                                entry->floatyId = -1;
                                if (entry->revertAnim && gameObject)
                                    object->Play(1, 1.0f, -2.0f, 1);
                                if (!entry->conversation->Advance(-1))
                                    EndEntry(entry->owner, false);
                            }
                        }
                    }
                }
            nextEntry:
                copy.Next(it);
            } while (it.second);
        }
        while (savedBarks.InlineSize() != 0)
        {
            Conversation *c = 0;
            SavedBark *bark = savedBarks[0];
            if (bark)
            {
                c = new Conversation;
                if (c && c->Open(bark->owner, bark->otherId, &bark->text))
                {
                    c->startStrref = bark->startStrref;
                    c->Start();
                    c->PlayStartLine();
                }
                delete bark;
            }
            savedBarks.SwapRemoveAt(0);
        }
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
    entries.insert(EntryMap::value_type(ownerId, entry));
}

// FUNCTION: 0x006FFAA0
bool CAmbientDialogManager::RequestLine(unsigned int key, unsigned int speakerId, unsigned int listenerId, int line)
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

CAmbientDialogManager *CAmbientDialogManager::s_instance;
