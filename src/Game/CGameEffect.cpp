#include "PCH/CorePCH.h"
#include "Math/MathEpsilon.h"
#include "CGameEffect.h"
#include "CRules.h"
#include "Gff4/RootedFile.h"
#include "CResGFF.h"
#include "Gff4/BlockRef.h"

#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"

extern CRules *g_rules;

// FUNCTION: 0x00424030
void CGameEffect::SetInvalidWord(int word)
{
    invalid = word;
}

// FUNCTION: 0x00A650C0
void CGameEffect::ReadEffectRow()
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x88);
    if (table != 0 && effectType >= 12)
    {
        table->GetIntByRowId(effectType, 0x76e5bbcb, &animationPriority);
        table->GetIntByRowId(effectType, 0x43c8d895, &animation);
        table->GetIntByRowId(effectType, 0xd97c90c5, &flags);
    }
}

// FUNCTION: 0x00A65130
CGameEffect::CGameEffect(const CGameEffect &other)
    : CDataArrays(other), id(other.id), effectType(other.effectType), durationType(other.durationType),
      duration(other.duration), elapsed(other.elapsed), animation(other.animation),
      animationPriority(other.animationPriority), flags(other.flags), creatorId(other.creatorId),
      abilityId(other.abilityId), invalid(other.invalid), syncState(other.syncState), started(other.started),
      engineParams(other.engineParams), vfxHandle(other.vfxHandle), aoeObjectId(other.aoeObjectId)
{
}

// FUNCTION: 0x00A651F0
CGameEffect::~CGameEffect()
{
}

// FUNCTION: 0x00A65250
void CGameEffect::SetCreator(int id)
{
    creatorId = id;
}

// FUNCTION: 0x00A65260
int CGameEffect::GetEffectsTableInt(unsigned int columnHash, int defaultValue)
{
    if (g_rules != 0)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x88);
        if (table != 0)
        {
            table->GetIntByRowId(effectType, columnHash, &defaultValue);
        }
    }
    return defaultValue;
}

// FUNCTION: 0x00A652A0
CGameEffect::CGameEffect(int type)
    : id(0), effectType(type), durationType(ScriptConst::EFFECT_DURATION_TYPE_INVALID), duration(0), elapsed(0),
      animation(0), animationPriority(0), flags(0), creatorId(-1), abilityId(0), invalid(0), syncState(-1), started(0),
      vfxHandle(-1), aoeObjectId(-1)
{
    if (effectType != ScriptConst::EFFECT_TYPE_INVALID)
    {
        id = NextEffectId();
        ReadEffectRow();
    }
}

// Folded with Pathfinding::FineSearch::HeapSize (0x00A53690).
int CGameEffect::GetAnimation()
{
    return animation;
}

// FUNCTION: 0x00A65380
int CGameEffect::GetAnimationPriority()
{
    if (durationType == ScriptConst::EFFECT_DURATION_TYPE_DEATH)
        return 999;
    if (GetAnimation() == 0 && effectType >= 12)
        return 0;
    return animationPriority;
}

// FUNCTION: 0x00A653A0
int CGameEffect::GetIgnoreDeath()
{
    return GetEffectsTableInt(0xb2b84870, 0);
}

// FUNCTION: 0x00A653B0
bool CGameEffect::ConsidersHostile()
{
    return GetEffectsTableInt(0x1f420294, 0) != 0;
}

// FUNCTION: 0x00A653D0
bool CGameEffect::IsSync()
{
    if (syncState != -1)
        return syncState == 1;
    syncState = 0;
    if (effectType == 7)
        syncState = GetInteger(0) > 0;
    else
    {
        int ability = abilityId;
        if (ability != 0 && GetAnimationPriority() > 0 && GetAnimation() != 0)
        {
            C2DASource *table = g_rules->gdaStore->FindTable(0x65);
            float value;
            if (table && table->GetFloatByRowId(ability, 0x414a699c, &value))
                syncState = value > 0.0f;
        }
    }
    return syncState == 1;
}

static inline void WriteEffectInt(Gff4::BlockRef *block, unsigned int field, int value)
{
    block->SetInt32(field, value);
}

// FUNCTION: 0x00A65490
void CGameEffect::WriteToSave(CResGFF *resGff, unsigned int *parentStruct, Gff4::BlockRef *blockRef)
{
    Gff4::BlockRef dataBlock(0, 0, 0);
    Gff4::BlockRef engineBlock(0, 0, 0);
    if (blockRef->block != 0)
    {
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectID, id);
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectType, effectType);
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectDurationType, durationType);
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectDuration, duration);
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectTimeIndex, elapsed);
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectAnimation, GetAnimation());
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectPriority, GetAnimationPriority());
        blockRef->SetUInt32(Gff4::FieldId::SavegameEffectCreator, creatorId);
        WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectAbilityID, abilityId);
        if (blockRef->HasField(Gff4::FieldId::SavegameEffectResource2))
        {
            WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectResource2, aoeObjectId);
        }
        if (blockRef->HasField(Gff4::FieldId::SavegameEffectFlags))
        {
            WriteEffectInt(blockRef, Gff4::FieldId::SavegameEffectFlags, GetFlags());
        }
        dataBlock = blockRef->GetStructField(Gff4::FieldId::SavegameDataarray);
        engineBlock = blockRef->GetStructField(Gff4::FieldId::SavegameEffectEngineData);
    }
    else
    {
        resGff->WriteFieldDWORD(parentStruct, id, "Id");
        resGff->WriteFieldWORD(parentStruct, effectType, "Type");
        resGff->WriteFieldBYTE(parentStruct, durationType, "DurationType");
        resGff->WriteFieldDWORD(parentStruct, duration, "Duration");
        resGff->WriteFieldDWORD(parentStruct, elapsed, "Time");
        resGff->WriteFieldDWORD(parentStruct, creatorId, "CreatorId");
        resGff->WriteFieldDWORD(parentStruct, abilityId, "AbilityId");
    }
    CDataArrays::WriteToSave(resGff, parentStruct, &dataBlock);
    engineParams.WriteToSave(resGff, parentStruct, &engineBlock);
}

// FUNCTION: 0x00A656F0
void CGameEffect::ReadFromSave(CResGFF *resGff, unsigned int *parentStruct, Gff4::BlockRef *blockRef)
{
    Gff4::BlockRef dataBlock(0, 0, 0);
    Gff4::BlockRef engineBlock(0, 0, 0);
    if (blockRef->block != 0)
    {
        id = blockRef->GetRawDword(Gff4::FieldId::SavegameEffectID, 0);
        effectType = blockRef->GetUInt32(Gff4::FieldId::SavegameEffectType, effectType);
        durationType = blockRef->GetUInt32(Gff4::FieldId::SavegameEffectDurationType, durationType);
        duration = blockRef->GetUInt32(Gff4::FieldId::SavegameEffectDuration, duration);
        elapsed = blockRef->GetUInt32(Gff4::FieldId::SavegameEffectTimeIndex, elapsed);
        animation = blockRef->GetRawDword(Gff4::FieldId::SavegameEffectAnimation, GetAnimation());
        animationPriority = blockRef->GetRawDword(Gff4::FieldId::SavegameEffectPriority, GetAnimationPriority());
        SetCreator(blockRef->GetUInt32(Gff4::FieldId::SavegameEffectCreator, creatorId));
        abilityId = blockRef->GetUInt32(Gff4::FieldId::SavegameEffectAbilityID, abilityId);
        if (blockRef->HasField(Gff4::FieldId::SavegameEffectResource2))
        {
            aoeObjectId = blockRef->GetUInt32(Gff4::FieldId::SavegameEffectResource2, aoeObjectId);
        }
        if (!blockRef->IsFieldUnset(Gff4::FieldId::SavegameEffectFlags))
        {
            flags = blockRef->GetRawDword(Gff4::FieldId::SavegameEffectFlags, GetFlags());
        }
        dataBlock = blockRef->GetStructField(Gff4::FieldId::SavegameDataarray);
        if (blockRef->HasField(Gff4::FieldId::SavegameEffectEngineData))
        {
            engineBlock = blockRef->GetStructField(Gff4::FieldId::SavegameEffectEngineData);
            engineParams.ReadFromSave(resGff, parentStruct, &engineBlock);
        }
    }
    else
    {
        int success;
        id = resGff->ReadFieldDWORD(parentStruct, "Id", &success, 0);
        effectType = resGff->ReadFieldWORD(parentStruct, "Type", &success, 0);
        durationType = resGff->ReadFieldBYTE(parentStruct, "DurationType", &success, 0);
        duration = resGff->ReadFieldDWORD(parentStruct, "Duration", &success, 0);
        elapsed = resGff->ReadFieldDWORD(parentStruct, "Time", &success, 0);
        SetCreator(resGff->ReadFieldDWORD(parentStruct, "CreatorId", &success, 0));
        abilityId = resGff->ReadFieldDWORD(parentStruct, "AbilityId", &success, 0);
    }
    CDataArrays::ReadFromSave(resGff, parentStruct, &dataBlock);
}

// Folded getter of +0x3C (0x004F6A90); placed after ReadFromSave so VC8 keeps the call out of line.
int CGameEffect::GetFlags()
{
    return flags;
}

// FUNCTION: 0x00A659C0
unsigned int __cdecl CGameEffect::DefineSaveStruct(Gff4::RootedFile *templateSet)
{
    Gff4::Template t(0x31454d47);
    AddField(t, Gff4::FieldId::SavegameEffectID, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectType, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectDurationType, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectDuration, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectTimeIndex, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectAnimation, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectPriority, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectCreator, Gff4::kFieldTypeUint32);
    AddField(t, Gff4::FieldId::SavegameEffectAbilityID, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectResource2, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SavegameEffectFlags, Gff4::kFieldTypeSint32);
    unsigned int r = CDataArrays::DefineSaveStruct(templateSet);
    AddField(t, Gff4::FieldId::SavegameDataarray, r | 0x40000000);
    AddField(t, Gff4::FieldId::SavegameEffectEngineData, r | 0x40000000);
    r = templateSet->AddTemplate(&t);
    return r;
}

int CGameEffect::s_nextEffectId = 1;
