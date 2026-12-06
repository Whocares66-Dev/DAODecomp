// The original translation unit of the object 0x006FE200..0x006FFB00 (cambientdialogmanager.cpp;
// AmbientDialogEntry 0x006FE200..0x006FE2F0 are its Pass-1 methods preceding hash_map::lower_bound 0x006FE370
// and CAmbientDialogManager::PlayLine 0x006FE4A0).

#include "PCH/GamePCH.h"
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
#include "MessageRegistry.h"
#include "ConversationData.h"
#include <xmmintrin.h>
#include "Gff4/StructReader.h"
#include "Quaternion.h"
#include "Stage.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include "ResourceHandle.h"
#include "CutscenePlayer.h"
#include "Map.h"
#include "GameModeDialog.h"
#include "LocString.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"

extern CClientOptions *g_ClientOptions;

typedef ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> EntryMap;

typedef EntryMap::Base::value_type EntryPair;

typedef EntryMap::Base::_Mybase EntryHash;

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

// 0x005C5E80 (xor al,al; ret) is an ICF-folded stub standing for both "logging enabled" and "logging suppressed" in
// different callers.
bool IsLogSuppressed();

// Vector3::Magnitude (0x00451990, src/Core/Vector3.cpp): its body visible here lets VC8 lay out
// the stack slots in Arm identically to the original (same pattern as GameModeDialog.cpp / CCCreature.cpp).
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

extern const unsigned int DAT_00AF0468;

static __forceinline float MagnitudeXYZ(const __m128 &delta)
{
    return Vector3::Magnitude(reinterpret_cast<const Vector3 &>(delta));
}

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
        int iVar1 = faceResource.State();
        if (iVar1 < 2)
        {
            return false;
        }
        if (3 < iVar1)
        {
            return false;
        }
    }
    if (projectLoaded == false && bankResource.resource != 0)
    {
        int iVar1 = bankResource.State();
        if (iVar1 < 2)
        {
            return false;
        }
        if (3 < iVar1)
        {
            return false;
        }
    }
    return true;
}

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
    ECBase::ECString bank((const wchar_t *)entry->conversation->GetVOBank());
    // 0x005C5E80 (xor al,al; ret) is an ICF-folded stub standing for both "logging enabled" and "logging suppressed" in
    // different callers.
    if (IsLogSuppressed())
    {
        ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\cambientdialogmanager.cpp", 0x19d, 0x2b,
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
    name.Assign((const wchar_t *)entry->conversation->GetVOBank());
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
            if (anim->PlayVoice(name, lineName, eventPath, !(unsigned char)EclipseGame::Get()->IsCapturingMovie(), true,
                                &creature->soundEmitter.reverbPreset))
            {
                entry->timer = 2.0f;
            }
        }
        if (anim->HasVoice())
        {
            if (g_ClientOptions->attr78.Get() <= 1)
            {
                goto skipFloaty;
            }
        }
        FloatyLayer::Get()->RemoveFloaty(entry->floatyId);
        entry->floatyId = FloatyLayer::Get()->AddMessageFloaty(speakerObject, line.GetText(), 3, 0xffffff, 0.0f);
    }
skipFloaty:
    int animId = reinterpret_cast<ConversationLine *>(entry->conversation)->GetAnimation(entry->line);
    if (animId != -1)
    {
        speakerObject->Play(animId, 1.0f, -2.0f, true);
    }
    entry->revertAnim = reinterpret_cast<ConversationLine *>(entry->conversation)->GetRevertAnim(entry->line);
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
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *>::Cursor c = entries.First();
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

// From src/Conversation/0x006FED90_CAmbientDialogManager_ReadFromSave.cpp
static __forceinline void ReadSavedBarkFields(SavedBark *bark, Gff4::BlockRef &element)
{
    unsigned int defaultValue;
    defaultValue = 0;
    bark->owner = (List *)element.GetRawDword(0x4093, &defaultValue);
    defaultValue = 0;
    bark->otherId = element.GetRawDword(0x4094, &defaultValue);
    defaultValue = 0;
    bark->text = element.GetStringById(0x4095, *reinterpret_cast<const ECBase::ECString *>(&defaultValue));
    defaultValue = 0;
    bark->startStrref = element.GetRawDword(0x4096, &defaultValue);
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

// FUNCTION: 0x006FF190
bool CAmbientDialogManager::Arm(AmbientDialogEntry *entry, int speakerId, int listenerId, int line)
{
    static const float s_triggerRange = 35.0f;
    if (g_clientExoApp->GetGameModeController()->GetGameMode() == 4 &&
        !g_clientExoApp->GetGameModeController()->currentModeObject->IsFinished())
    {
        GameModeDialog *dialog = static_cast<GameModeDialog *>(g_clientExoApp->GetGameModeController()->modes[4]);
        if (dialog->IsParticipant(speakerId))
            return false;
    }

    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *>::Cursor cursor = entries.First();
    while (cursor.second)
    {
        AmbientDialogEntry *other = entries.GetValue(cursor);
        unsigned int id = entries.GetKey(cursor);
        entries.Next(cursor);
        if (static_cast<int>(id) != entry->owner && other &&
            (speakerId == static_cast<int>(id) || other->conversation->HasParticipant(speakerId)))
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

    if (MagnitudeXYZ(_mm_sub_ps(controlled->position.v, speaker->position.v)) <= s_triggerRange)
    {
        entry->speaker = speakerId;
        entry->listener = listenerId;
        entry->line = line;
        LocString loc = entry->conversation->GetLineLocString(line);
        ECBase::ECString faceName = ECBase::ECString(static_cast<unsigned long>(loc.stringId), 0) + L"_m.fxe";
        entry->faceResource = Resources::FindNoWait(faceName, DAT_00AF0468);
        if (!entry->projectLoaded)
        {
            ECBase::ECString bankName =
                ECBase::ECString(static_cast<const wchar_t *>(entry->conversation->GetVOBank())) + L".fev";
            entry->bankResource = Resources::FindNoWait(bankName, DAT_00AF0468);
        }
        entry->armed = true;
    }
    return true;
}

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

static __forceinline bool CanUpdateMode(GameModeController *ctrl)
{
    return ctrl->currentModeObject->RunsAmbientDialog();
}

static __forceinline bool UpdateGate(CAmbientDialogManager *self, CClientExoApp *app)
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

static __forceinline void CopyEntries(EntryMap &dst, const EntryMap &src)
{
    static_cast<EntryMap::Base &>(dst) = src;
}

// FUNCTION: 0x006FF570
void CAmbientDialogManager::Update(float dt)
{
    CClientExoApp *app = g_clientExoApp;
    if (!UpdateGate(this, app))
        return;
    {
        EntryMap copy;
        CopyEntries(copy, Get()->entries);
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
                if (c && c->Open(reinterpret_cast<unsigned int>(bark->owner), bark->otherId, &bark->text))
                {
                    c->startStrref = bark->startStrref;
                    c->Start();
                    c->PlayStartLine();
                }
                delete bark;
            }
            // the pointer arrays share one SwapRemoveAt (<void*> 0x0071D580)
            reinterpret_cast<ECBase::ECDynArray<void *> &>(savedBarks).SwapRemoveAt(0);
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

CAmbientDialogManager *CAmbientDialogManager::s_instance;

// FUNCTION: 0x0071D580 ECBase::ECDynArray<void *>::SwapRemoveAt
