// The original translation unit of the object 0x0069D200..0x0069E280 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "ECBase/ECDynArray.h"
#include "CCPlayer.h"
#include "AIMaster.h"
#include "CCArea.h"
#include "CCAreaOfEffectObject.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CExoGFF.h"
#include "CScriptEvent.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "GameModeLoadingState.h"
#include "Gff4/BlockRef.h"
#include "CResRef.h"
#include "ResRef.h"
#include "SaveGame.h"

// Defined in src/Data/Attribute.cpp; keeps VC8 from CSE-ing the two
// nameAttribute.GetValueAddress() calls in LoadFromSavegame.
template <> TlkString *SmartData::Attribute<TlkString>::GetValueAddress();

#include "CAppearance.h"
#include "CCCombatData.h"
#include "CCCreatureStats.h"
#include "CGameEffect.h"
#include "CItem.h"
#include "CCItem.h"
#include "CommandParameterBlock.h"
#include "CRules.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "Equipment.h"
#include "GUI/GUILoading.h"
#include "MessageRegistry.h"
#include "OnlineFeatures.h"
#include "QuickslotEntry.h"
#include "ScriptVariableTable.h"
#include "SetFullScreenGUIMessage.h"
#include "SlotItemLocation.h"
#include "WorldMap.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "SmartData/Attribute.h"

// Out of line in the exe (the folded getter 0x0053CC40); its body is visible to
// the unit, so the ability id stays in edi across the calls.
template <>
inline __declspec(noinline) CCCreatureStats *SmartData::Attribute<CCCreatureStats *,
                                                                  SmartData::PointerMemberLookup>::Get() const throw()
{
    return this->value;
}

#include "CVirtualMachine.h"
#include "ClientScriptCommand.h"
#pragma intrinsic(_ReadWriteBarrier)

extern const int DAT_00B5940C;

extern ECBase::ECString g_emptyString;

extern CRules *g_rules;

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int);

template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type);

#include <string.h>
#include "Math/PointUA4f.h"
#include "GroupHostility.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "CAmbientDialogManager.h"
#include "CGameObject.h"
#include "MapObject.h"
#include "SaveSchema.h"
#include "Endian.h"
#include "Gff4/Field.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Block.h"
#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "StringTable.h"
#include "Gff4/FieldIds.h"

// GFF4 primitive field type codes (low 16 bits of a type word).

namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};

} // namespace

namespace Gff4
{
struct SaveprofileTemplateArg
{
    Template *builder;
};

struct SaveprofileFileArg
{
    RootedFile *file;
};

int __fastcall DefineSaveprofileProfileStruct(void *context, void *, RootedFile *file);

void *ReadStringPtrAt(void *base, int offset);

int __fastcall DefineSaveprofileAchievementStruct(void *context, SaveprofileFileArg arg);

unsigned int __cdecl DefineMapTravelPointStruct(void *builder);

unsigned int __cdecl DefinePlayerStruct(void *builder);

unsigned int __cdecl DefineWorldMapStruct(RootedFile *file);

unsigned int __cdecl DefineMapLocationStruct(RootedFile *file);

unsigned int __cdecl DefineModuleStruct(RootedFile *file);

int __fastcall DefineSaveprofileAddinStruct(void *context, void *, RootedFile *file);

int __fastcall DefineSaveprofileAddinTokenStruct(void *context, SaveprofileFileArg arg);

int __fastcall DefineSaveprofileOfferStruct(void *context, void *, RootedFile *file);

void __cdecl SwapMatrix4x4fArray(void *data, int count);

} // namespace Gff4

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x0069D200
CCParty *CCPlayer::CreateParty(unsigned int arg)
{
    CCParty *p = new CCParty(GetPlayerId(), arg);
    party = p;
    party->RegisterWithTokenManager();
    party->EnsurePlotManager();
    attrFloat64.Set(1.0f);
    attrBool74.Set(false);
    return party;
}

// FUNCTION: 0x0069D2B0
void CCPlayer::ResetPlayTime()
{
    secondsPlayed = 0;
    EclipseGame *game = EclipseGame::Get();
    playTime = static_cast<int>(game->timerB4->GetTotalSeconds());
}

// FUNCTION: 0x0069D2E0
CCCreature *CCPlayer::GetControlledCreature()
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(controlledId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            return static_cast<CCCreature *>(obj->AsObject());
        }
    }
    return 0;
}

// FUNCTION: 0x0069D320
unsigned int CCPlayer::GetControlledCreatureAreaId()
{
    if (GetControlledCreature() != 0)
    {
        return GetControlledCreature()->areaId;
    }
    return 0xffffffff;
}

// FUNCTION: 0x0069D340
int CCPlayer::ForScript_GetPlayTime()
{
    EclipseGame *game = EclipseGame::Get();
    EC::ITimer *timer = game->timerB4;
    int now = static_cast<int>(timer->GetTotalSeconds());
    int delta = now - playTime;
    playTime = now;
    secondsPlayed += delta;
    return secondsPlayed;
}

// FUNCTION: 0x0069D380
CCPlayer::~CCPlayer()
{
    if (party != 0)
    {
        delete party;
        party = 0;
    }
}

// FUNCTION: 0x0069D450
void CCPlayer::WriteToSave()
{
    union {
        float f;
        int i;
    } fieldValue;
    Gff4::BlockRef playerRecord;
    g_clientExoApp->saveGame->GetPlayerCharStruct(&playerRecord);
    if (playerRecord.block != 0)
    {
        Gff4::BlockRef creatureRecord = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
        if (creatureRecord.block != 0)
        {
            CClientExoApp *app = g_clientExoApp;
            CCParty *party = g_clientExoApp->GetParty();
            unsigned int heroId = party->GetHero();
            CCCreature *hero = app->GetCreatureById(heroId);
            if (hero != 0)
            {
                hero->SaveToStruct(&creatureRecord);
            }
            if (playerRecord.HasField(Gff4::FieldId::SavegamePlayerMapZoom))
            {
                fieldValue.f = attrFloat64.Get();
                playerRecord.SetFloat(Gff4::FieldId::SavegamePlayerMapZoom, &fieldValue.f);
                unsigned char legendVisible = attrBool74.Get();
                playerRecord.SetUInt8(Gff4::FieldId::SavegamePlayerMapLegend, &legendVisible);
            }
            fieldValue.i = this->ForScript_GetPlayTime();
            playerRecord.SetInt32(Gff4::FieldId::SavegamePlayerTimePlayed, &fieldValue.i);
        }
    }
}

// FUNCTION: 0x0069D540
void CCPlayer::SetControlled(void *creature)
{
    CCObject *cur = GetControlledCreature();
    if (creature == 0 || creature == (void *)cur)
    {
        return;
    }
    CCArea *oldArea = 0;
    CCArea *newArea = 0;
    if (cur != 0 && cur->AsObject() != 0)
    {
        oldArea = cur->Area();
    }
    CCObject *c = (CCObject *)creature;
    controlledId = c->CGameObject_data.Get();
    if (c->AsObject() != 0)
    {
        newArea = c->Area();
    }
    if (cur != 0 && cur->AsObject() != 0)
    {
        cur->UpdateAILevel();
    }
    c->UpdateAILevel();
    if (oldArea != newArea)
    {
        if (newArea != 0)
        {
            newArea->SetCurrent(true);
        }
        if (oldArea != 0)
        {
            oldArea->SetCurrent(false);
        }
    }
}

// FUNCTION: 0x0069D600
CCPlayer::CCPlayer(void *arg) : party(0), controlledId(-1), playerId(0), attrFloat64(1.0f), attrBool74(false)
{
    playTime = 0;
    secondsPlayed = 0;
    AddNamedMember(L"MapZoom", &attrFloat64);
    AddNamedMember(L"LegendVisible", &attrBool74);
}

// FUNCTION: 0x0069D790
unsigned int CCPlayer::LoadCreatureFromTemplate(void *templateName, CCCreature *cr, Gff4::BlockRef *gffStruct, int flag)
{
    CExoGFF *reader = 0;
    unsigned int root;
    if (cr == 0)
    {
        return 0xf917;
    }
    {
        reader = new CExoGFF(templateName, 0x7eb);
        if (reader != 0)
        {
            if (reader->loaded != 0)
            {
                reader->GetRootStruct(&root);
                int loaded = cr->Load(reader, &root, gffStruct, flag);
                if (!loaded)
                {
                    delete reader;
                    return 0xf917;
                }
                {
                    delete reader;
                    ResRef *name = (ResRef *)templateName;
                    char *text = name->ToCString();
                    ECBase::ECString tmp(text);
                    cr->wsA = tmp;
                    cr->RestoreState();
                    ECBase::ECString result;
                    void *data = const_cast<wchar_t *>(tmp.c_str());
                    ECBase::ECString::Format(&result, L"(%u)%ls", cr->CGameObject_data.Get(), data);
                    return 0;
                }
            }
            delete reader;
        }
    }
    return 0xf917;
}

// FUNCTION: 0x0069D910
CCCreature *CCPlayer::CreateHero(unsigned int arg, Gff4::BlockRef *record, int arg3)
{
    CResRef tmpl;
    CCCreature *hero = 0;
    tmpl.FromWideCString((unsigned short *)L"default_player");
    if (record->block != 0)
    {
        void *const defaultValue = 0;
        tmpl.CopyLowered(CResRef(record->GetStringById(3, *reinterpret_cast<const ECBase::ECString *>(&defaultValue))));
    }
    hero = new CCCreature(arg, 1, 1);
    hero->playerId = playerId;
    hero->SetIsPlayerCharacter(1);
    if (LoadCreatureFromTemplate(&tmpl, hero, record, arg3) != 0)
    {
        SetControlled(0);
        delete hero;
        return 0;
    }
    return hero;
}

// FUNCTION: 0x0069DA70
void CCPlayer::RaiseEntryEvents(void *creature)
{
    CCModule *module = g_clientExoApp->GetModule();
    CScriptEvent *ev = 0;
    if (module != 0)
    {
        // This call site checks the full EAX result from IsEventEnabled.
        typedef int (CCModule::*EventEnabled)(unsigned int);
        EventEnabled enabled = reinterpret_cast<EventEnabled>(&CCModule::IsEventEnabled);
        if ((module->*enabled)(8) == 1)
        {
            ev = new CScriptEvent();
            ev->type = 8;
            ev->creator = ((CCObject *)creature)->CGameObject_data.Get();
            int a = module->CGameObject_data.Get();
            int pid = playerId;
            AIMaster *am = g_clientExoApp->aiMaster;
            am->AddEventDeltaTime(0, 0, pid, a, 10, ev);
        }
        CCObject *obj = (CCObject *)creature;
        if (obj->ForScript_IsDead() == 1)
        {
            if (obj->IsEventEnabled(4) == 1)
            {
                CScriptEvent *ev2 = new CScriptEvent();
                ev2->type = 4;
                CCCreature *c = GetControlledCreature();
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, -1, c->CGameObject_data.Get(), 10, ev2);
            }
        }
    }
}

// FUNCTION: 0x0069DBB0
int CCPlayer::LoadFromSavegame(int arg)
{
    register unsigned int heroId = 0xffffffff;
    Gff4::BlockRef rec(0, 0, 0);
    const unsigned int zero = 0;

    if (static_cast<GameModeLoadingState *>(g_clientExoApp->GetLoadingData())->loadedFromSave != 0)
    {
        Gff4::BlockRef root;
        g_clientExoApp->saveGame->GetPlayerCharStruct(&root);
        if (root.block != zero)
        {
            SaveGame *save = g_clientExoApp->saveGame;
            rec = save->GetPlayerCharCharStruct();
            if (rec.block != zero)
            {
                unsigned int tmp = heroId;
                heroId = rec.GetRawDword(Gff4::FieldId::ObjectID, &tmp);
            }
            if (root.HasField(Gff4::FieldId::SavegamePlayerMapZoom))
            {
                SmartData::Attribute<float> *fa = &attrFloat64;
                float def = fa->Get();
                fa->Set(root.GetFloat(Gff4::FieldId::SavegamePlayerMapZoom, def));
                SmartData::Attribute<bool> *ba = &attrBool74;
                unsigned char def8 = ba->Get();
                ba->Set(root.GetUInt8(Gff4::FieldId::SavegamePlayerMapLegend, &def8) != 0);
            }
            if (!root.IsFieldUnset(Gff4::FieldId::SavegamePlayerTimePlayed))
            {
                unsigned int z = zero;
                secondsPlayed = root.GetRawDword(Gff4::FieldId::SavegamePlayerTimePlayed, &z);
            }
            else
            {
                secondsPlayed = zero;
            }
            EclipseGame *game = EclipseGame::Get();
            playTime = static_cast<int>(game->timerB4->GetTotalSeconds());
        }
    }
    CCCreature *hero = CreateHero(heroId, &rec, arg);
    CClientExoApp *app = g_clientExoApp;
    CCObject *creature = app->GetObjectById(g_clientExoApp->GetParty()->GetHero());
    if (hero != 0 && creature == hero)
    {
        SmartData::Attribute<TlkString> *obj = &hero->nameAttribute;
        LocString *name = obj->GetValueAddress();
        obj->GetValueAddress()->SetText(*name->GetText());
        obj->NotifyObservers();
        RaiseEntryEvents(creature);
        return true;
    }
    return false;
}

// FUNCTION: 0x0069DDA0
void CCPlayer::DestroyParty()
{
    CCParty *p = g_clientExoApp->GetParty();
    if (p != 0)
    {
        ECBase::ECDynArray<unsigned int> ids(*p->poolMembers.GetValueAddress());
        unsigned int count = ids.InlineSize();
        unsigned int i = 0;
        if (count > 0)
        {
            do
            {
                unsigned int *idp = ids.RawFirst() != 0 && i < ids.InlineSize()
                                        ? ids.RawFirst() + i
                                        : &ECBase::ECDynArray<unsigned int>::s_default;
                CCCreature *c = g_clientExoApp->GetCreatureById(*idp);
                if (c != 0)
                {
                    unsigned int n = c->ownedAreasOfEffect.InlineSize();
                    unsigned int j = 0;
                    while (j < n)
                    {
                        unsigned int *aidp = c->ownedAreasOfEffect.GetOrDefault(j);
                        CCAreaOfEffectObject *a =
                            static_cast<CCAreaOfEffectObject *>(g_clientExoApp->GetAreaOfEffectObjectById(*aidp));
                        if (a != 0)
                        {
                            delete a;
                        }
                        ++j;
                    }
                    delete c;
                }
                ++i;
            } while (i < count);
        }
    }
    CCParty *pp = party;
    if (pp != 0)
    {
        delete pp;
    }
    party = 0;
}

// FUNCTION: 0x0069DF10
int CCPlayer::CreateHeroFromChargen(void *saveGame, bool appearanceOnly)
{
    int result = 1;
    SaveGame *save = static_cast<SaveGame *>(saveGame);
    Gff4::BlockRef creatureRecord = save->GetPlayerCharCharStruct();
    Gff4::BlockRef partyRecord;
    if (creatureRecord.block == 0)
    {
        return 0;
    }
    save->GetPartyListStruct(&partyRecord);
    if (partyRecord.block == 0)
    {
        return 0;
    }
    CClientExoApp *app = g_clientExoApp;
    CCCreature *creature = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
    if (creature != 0)
    {
        delete creature;
    }
    this->DestroyParty();
    CCParty *party = this->CreateParty(0xffffffff);
    CCCreature *hero = this->CreateHero(0xffffffff, &creatureRecord, 0);
    if (party->GetActiveCount() == 0)
    {
        if (hero != 0)
        {
            // one full expression: the name's temporary is destroyed after the flag
            // is set
            hero->eventScriptName = L"player_core", hero->eventScriptSet = 1;
            party->SetFollowerState(hero->CGameObject_data.Get(), 1);
        }
        if (party->GetActiveCount() == 0)
        {
            return 0;
        }
    }
    if (!appearanceOnly && party != 0)
    {
        party->LoadFromSave(&partyRecord);
    }
    app = g_clientExoApp;
    CCObject *obj = app->GetObjectById(g_clientExoApp->GetParty()->GetHero());
    if (hero == 0 || obj != hero)
    {
        result = 0;
    }
    else if (!appearanceOnly)
    {
        this->RaiseEntryEvents(obj);
        CCModule *mod = g_clientExoApp->GetModule();
        if (mod != 0)
        {
            CScriptEvent *ev = new CScriptEvent();
            ev->type = 0x35;
            ev->creator = obj->CGameObject_data.Get();
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, this->playerId, mod->CGameObject_data.Get(), 10, ev);
        }
    }
    return result;
}

// FUNCTION: 0x0069E120
void CCPlayer::ResetForCharGen()
{
    ResetPlayTime();
    CClientExoApp *app = g_clientExoApp;
    unsigned int hero = party->GetHero();
    CCCreature *c = app->GetCreatureById(hero);
    if (c != 0)
    {
        delete c;
    }
    DestroyParty();
    CreateParty(0xffffffff);
    LoadFromSavegame(0);
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
CCPlayer *CCPlayer::vf14()
{
    return this;
}

namespace Gff4
{
// FUNCTION: 0x0069E170
unsigned int __cdecl DefinePlayerStruct(void *builder)
{
    Template t(0x52594c50);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerCharChar, SaveSchema::MakeCRP1Template(builder) | 0x60000000);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerMapZoom, kFieldTypeFloat32);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerMapLegend, kFieldTypeUint8);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerTimePlayed, kFieldTypeSint32);
    return ((RootedFile *)builder)->AddTemplate(&t);
}

unsigned int __cdecl DefineWorldMapStruct(RootedFile *schemaBuilder);

unsigned int __cdecl DefineMapLocationStruct(RootedFile *schemaBuilder);
} // namespace Gff4
