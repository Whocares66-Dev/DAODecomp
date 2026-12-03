#include "Gff4/BlockRef.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCCreatureStats.h"
#include "CAppearance.h"
#include "PartyTactics.h"
#include "Equipment.h"
#include "Inventory.h"
#include "PortraitProperties.h"
#include "SaveLoadProxy.h"
#include "CCPlayer.h"
#include "Math/Vector3.h"

// The folded attribute accessor at 0x00403C70 is visible in this translation unit.
template <>
inline __declspec(noinline) CCCreatureStats **SmartData::Attribute<CCCreatureStats *,
                                                                   SmartData::PointerMemberLookup>::GetValueAddress()
{
    return &value;
}

static __forceinline CCPlayer *GetPlayer(CClientExoApp *app)
{
    return app->player;
}

static __forceinline float ReadPortraitFloat(Gff4::BlockRef &block, unsigned field)
{
    union {
        unsigned bits;
        float value;
    } fallback;
    fallback.bits = 0;
    return block.GetFloat(field, fallback.value);
}

// FUNCTION: 0x006BE980
int CCCreature::LoadFromStruct(void *saveStruct)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(saveStruct);
    if (block->block)
    {
        SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
        const unsigned char loadingNow = proxy->importingHero;
        _ReadWriteBarrier();
        if (!loadingNow && !proxy->importingAppearanceOnly)
            spawnEventSent = 1;
        else
            spawnEventSent = 0;
        CCObject::LoadFromStruct(block);
        importance = -1;
        if (block->HasField(0x3f87) && !block->IsFieldUnset(0x3f87))
            importance = block->GetRawDword(0x3f87, reinterpret_cast<unsigned int *>(&importance));
        unsigned savedValue;
        if (block->HasField(0x3f4b))
        {
            unsigned char def = 0;
            unsigned char state = block->GetUInt8(0x3f4b, &def);
            if (state == 1 || state == 7)
                active = 1;
            if (state && g_clientExoApp->GetParty())
            {
                unsigned id = CGameObject_data.Get();
                g_clientExoApp->GetParty()->SetFollowerState(id, static_cast<signed char>(state));
                playerId = GetPlayer(g_clientExoApp)->GetPlayerId();
            }
        }
        if (block->HasField(0x3f97))
        {
            unsigned char def = 0;
            if (block->GetUInt8(0x3f97, &def) && g_clientExoApp->GetParty())
            {
                unsigned id = CGameObject_data.Get();
                g_clientExoApp->GetParty()->ForScript_AddNonPartyFollower(id);
            }
        }
        {
            if (combatantType == 0)
            {
                Gff4::Handle ref = block->GetReferenceField(0x3f51);
                Gff4::BlockRef data(0, 0, 0);
                if (ref.block)
                    data = *reinterpret_cast<const Gff4::BlockRef *>(
                        &reinterpret_cast<Gff4::BlockRef &>(ref).ResolveReference());
                else
                    data = block->GetStructField(0x3f51);
                if (data.block && stats.Get())
                    (*stats.GetValueAddress())->LoadFromStruct(&data);
                UpdateCanLevelUp();
            }
            if (HasTopDeathEffect(false) && GetHealth() > 0)
                SetCurrentHealth(0, 1);
            if (block->HasField(0x3f98))
            {
                savedValue = 0;
                unsigned id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowerSubState(id, block->GetRawDword(0x3f98, &savedValue));
                unsigned char def8 = 0;
                id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowerLocked(id, block->GetUInt8(0x3f99, &def8) != 0);
                def8 = 1;
                id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowPartyLeader(id, block->GetUInt8(0x3f9a, &def8) != 0);
            }
            if (block->HasField(0x41b5))
            {
                unsigned char def = 0;
                bool enabled = block->GetUInt8(0x41b5, &def) != 0;
                _ReadWriteBarrier();
                if (enabled)
                {
                    EnsurePartyTactics();
                    if (tactics.Get())
                        tactics.Get()->Load(block);
                }
            }
            {
                unsigned char def = (unsigned char)stealthMode;
                SetStealthEnabled(block->GetUInt8(0x4046, &def));
            }
            {
                unsigned def = groupId;
                ForScript_SetGroupId(block->GetRawDword(0x4043, &def));
            }
            {
                unsigned char def = isPlotGiver;
                SetPlotGiver(block->GetUInt8(0x4047, &def) != 0);
            }
            {
                unsigned char def = (unsigned char)ghost;
                ghost = block->GetUInt8(0x4053, &def);
            }
            if (block->HasField(0x4056))
            {
                unsigned char def = 0;
                isStatue = block->GetUInt8(0x4056, &def) != 0;
            }
            if (block->HasField(0x405a))
            {
                unsigned char def = 0;
                equippedItemsScaled = block->GetUInt8(0x405a, &def) != 0;
            }
            {
                unsigned char def = (unsigned char)trackable;
                trackable = block->GetUInt8(0x4049, &def);
            }
            if (block->HasField(0x404c))
            {
                unsigned char def = (unsigned char)GetRacialType();
                SetRacialType(block->GetUInt8(0x404c, &def));
            }
            if (block->HasField(0x404b))
            {
                unsigned char def = interactive;
                SetObjectInteractive(block->GetUInt8(0x404b, &def) != 0);
            }
            {
                unsigned char def = controllable;
                ForScript_SetControllable(block->GetUInt8(0x404a, &def) != 0);
            }
            if (block->HasField(0x4050))
            {
                Gff4::BlockRef list;
                block->GetStructListField(&list, 0x4050);
                if (list.block)
                {
                    unsigned count = list.GetListCount();
                    unsigned i = 0;
                    if (count > 0)
                    {
                        unsigned defClass = 0;
                        unsigned &defRank = savedValue;
                        defRank = 0;
                        do
                        {
                            const Gff4::BlockRef *__restrict element =
                                static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&Gff4::BlockRef(), i));
                            Gff4::BlockRef data = *element;
                            unsigned classId = data.GetRawDword(0x4051, &defClass);
                            unsigned classRank = data.GetRawDword(0x4052, &defRank);
                            ForScript_SetClassRank(classId, classRank);
                            ++i;
                        } while (i < count);
                    }
                }
            }
            equipment.Get()->Load(block);
            inventory.Get()->Load(block);
            bodyBagId = block->GetRawDword(0x40d8, &bodyBagId);
            {
                unsigned def = rank.Get();
                unsigned value = block->GetRawDword(0x40e4, &def);
                rank.Set(value);
            }
            if (block->HasField(0x3f7e))
                treasureCategory = block->GetRawDword(0x3f7e, reinterpret_cast<unsigned int *>(&treasureCategory));
            if (block->HasField(0x3fc0))
            {
                Gff4::BlockRef list = block->GetStructField(0x3fc0);
                appearance->LoadFromStruct(&list);
            }
        }
        if (block->HasField(0x4238))
            soundSetName_988 = block->GetStringById(0x4238, soundSetName);
        if (block->HasField(0x4237))
        {
            ECBase::ECString name = block->GetStringById(0x4237, soundSetName);
            ForScript_SetSoundSet(&name, 0);
        }
        if (block->HasField(0x3fcc))
        {
            float value = ReadPortraitFloat(*block, 0x3fcc);
            (*portraitProperties.GetValueAddress())->f58 = value;
        }
        if (block->HasField(0x3fcd))
        {
            float value = ReadPortraitFloat(*block, 0x3fcd);
            (*portraitProperties.GetValueAddress())->f5c = value;
        }
        if (block->HasField(0x3fd0))
        {
            float value = ReadPortraitFloat(*block, 0x3fd0);
            (*portraitProperties.GetValueAddress())->f60 = value;
        }
        if (block->HasField(0x3fd1))
        {
            float value = ReadPortraitFloat(*block, 0x3fd1);
            (*portraitProperties.GetValueAddress())->f64 = value;
        }
        if (block->HasField(0x3fd2))
        {
            float value = ReadPortraitFloat(*block, 0x3fd2);
            (*portraitProperties.GetValueAddress())->f68 = value;
        }
        if (block->HasField(0x3fce))
        {
            union {
                unsigned bits;
                float value;
            } def;
            def.bits = 0;
            (*portraitProperties.GetValueAddress())->portraitTint.Set(block->GetFloat(0x3fce, def.value));
        }
        if (block->HasField(0x3fcf))
        {
            float value = ReadPortraitFloat(*block, 0x3fcf);
            (*portraitProperties.GetValueAddress())->expressionTime = value;
        }
        {
            unsigned char def = canChangeEquipment.Get();
            canChangeEquipment.Set(block->GetUInt8(0x404f, &def) != 0);
        }
        if (block->HasField(0x4055))
        {
            unsigned char def = showAsAllyOnMap.Get();
            bool value = block->GetUInt8(0x4055, &def) != 0;
            showAsAllyOnMap.Set(value);
        }
        if (block->HasField(0x4057))
        {
            Gff4::BlockRef list;
            block->GetStructListField(&list, 0x4057);
            if (list.block)
            {
                unsigned &count = savedValue;
                count = list.GetListCount();
                unsigned i = 0;
                if (count > 0)
                {
                    short def = 0;
                    ECBase::ECDynArray<SmartData::Attribute<short> > *headers = minimizedSkillHeaders.GetValueAddress();
                    do
                    {
                        const Gff4::BlockRef *__restrict element =
                            static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&Gff4::BlockRef(), i));
                        Gff4::BlockRef data = *element;
                        short value = data.GetUInt16(0x4059, &def);
                        {
                            SmartData::Attribute<short> header(value);
                            headers->push_back(header);
                        }
                        ++i;
                    } while (i < count);
                }
            }
        }
        if (block->HasField(0x4058))
        {
            Gff4::BlockRef list;
            block->GetStructListField(&list, 0x4058);
            if (list.block)
            {
                unsigned &count = savedValue;
                count = list.GetListCount();
                unsigned i = 0;
                if (count > 0)
                {
                    short def = 0;
                    ECBase::ECDynArray<SmartData::Attribute<short> > *headers =
                        minimizedTalentHeaders.GetValueAddress();
                    do
                    {
                        const Gff4::BlockRef *__restrict element =
                            static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&Gff4::BlockRef(), i));
                        Gff4::BlockRef data = *element;
                        short value = data.GetUInt16(0x4059, &def);
                        {
                            SmartData::Attribute<short> header(value);
                            headers->push_back(header);
                        }
                        ++i;
                    } while (i < count);
                }
            }
        }
        proxy = g_clientExoApp->saveLoadProxy;
        if (!proxy->importingHero && !proxy->importingAppearanceOnly && block->HasField(0x405b))
            heartbeatPeriod = block->GetFloat(0x405b, heartbeatPeriod);
        if (block->HasField(0x405d) && !block->IsFieldUnset(0x405d))
        {
            Math::Vector4f def;
            def.x = roamCenter.x;
            def.y = roamCenter.y;
            def.z = roamCenter.z;
            roamCenter.v = static_cast<Math::Vector4f *>(block->ReadVector3ById(&Math::Vector4f(), 0x405d, &def))->v;
        }
        if (block->HasField(0x405c) && !block->IsFieldUnset(0x405c))
        {
            float def = roamDistance;
            roamDistance = block->GetFloat(0x405c, def);
        }
        if (block->HasField(0x405e) && !block->IsFieldUnset(0x405e))
        {
            void *const def = 0;
            ECBase::ECString name = block->GetStringById(0x405e, *reinterpret_cast<const ECBase::ECString *>(&def));
            if (!name.empty())
            {
                creaturePoolRef.Ensure(name);
                if (block->HasField(0x405f))
                {
                    unsigned def = 0;
                    creaturePoolRef.SetAvailable(block->GetUInt8(0x405f, (unsigned char *)&def) != 0);
                }
            }
        }
        if (block->HasField(0x4060) && !block->IsFieldUnset(0x4060))
        {
            unsigned def = 0;
            canDiePermanently = block->GetUInt8(0x4060, (unsigned char *)&def);
        }
        if (block->HasField(0x4061) && !block->IsFieldUnset(0x4061))
        {
            unsigned int def = 0;
            decayTime = block->GetRawDword(0x4061, &def);
        }
        return 1;
    }
    spawnEventSent = 0;
    return 0;
}
