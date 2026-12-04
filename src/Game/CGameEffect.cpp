#include "CGameEffect.h"
#include "ScriptCommand.h"
#include "CClientExoApp.h"
#include "CCAreaOfEffectObject.h"
#include "CRules.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "CResGFF.h"
#include "Gff4/BlockRef.h"
#include "SEffectsHolder.h"
#include "VisualEffectParams.h"
#include "Math/VectorUA4f.h"
#include "CGameObject.h"
#include <windows.h>
#undef GetObject

#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"

extern CRules *g_rules;
bool IsLogSuppressed();

static __forceinline void AddSaveField(Gff4::Template &schema, unsigned int id, unsigned int value)
{
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    (schema.*reinterpret_cast<AddTypeWord>(static_cast<AddField>(&Gff4::Template::AddField)))(id, value);
}

// FUNCTION: 0x00424030
void CGameEffect::SetInvalidWord(int param_1)
{
    invalid = param_1;
}

// FUNCTION: 0x0065C760
void ScriptCommand::Prepare(CGameEffect *self, int type, float f, unsigned int creatorId, int ability)
{
    if (type > ScriptConst::EFFECT_DURATION_TYPE_INVALID &&
        (type <= 4 || type == ScriptConst::EFFECT_DURATION_TYPE_DEATH))
        self->durationType = (unsigned char)type;
    else
        self->durationType = ScriptConst::EFFECT_DURATION_TYPE_PERMANENT;
    if (type == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
    {
        int r = (int)((double)f * 1000.0);
        if (r == 0)
            IsLogSuppressed();
        self->duration = r;
    }
    CGameEffect::SetCreatorFromObjectId(self, (int)creatorId);
    self->abilityId = ability;
}

// FUNCTION: 0x007023D0
CGameEffect &CGameEffect::operator=(const CGameEffect &source)
{
    const CGameEffect *s = &source;
    CDataArrays::integers = s->CDataArrays::integers;
    CDataArrays::floats = s->CDataArrays::floats;
    CDataArrays::flags = s->CDataArrays::flags;
    CDataArrays::objects = s->CDataArrays::objects;
    CDataArrays::strings = s->CDataArrays::strings;
    CDataArrays::vectors = s->CDataArrays::vectors;
    CDataArrays::quaternions = s->CDataArrays::quaternions;
    id = s->id;
    effectType = s->effectType;
    durationType = s->durationType;
    duration = s->duration;
    elapsed = s->elapsed;
    animation = s->animation;
    animationPriority = s->animationPriority;
    flags = s->flags;
    creatorId = s->creatorId;
    abilityId = s->abilityId;
    invalid = s->invalid;
    syncState = s->syncState;
    started = s->started;
    engineParams.integers = s->engineParams.integers;
    engineParams.floats = s->engineParams.floats;
    engineParams.flags = s->engineParams.flags;
    engineParams.objects = s->engineParams.objects;
    engineParams.strings = s->engineParams.strings;
    engineParams.vectors = s->engineParams.vectors;
    engineParams.quaternions = s->engineParams.quaternions;
    vfxHandle = s->vfxHandle;
    aoeObjectId = s->aoeObjectId;
    return *this;
}

// FUNCTION: 0x0079F2A0
void CGameEffect::AddElapsed(int delta)
{
    elapsed = (duration < elapsed + delta) ? duration : elapsed + delta;
}

// FUNCTION: 0x0079F410
void __cdecl CGameEffect::SetCreatorFromObjectId(CGameEffect *effect, int creatorId)
{
    CCObject *obj = g_clientExoApp->GetObjectById(creatorId);
    if (obj != 0)
    {
        if (obj->AsAreaOfEffectObject() != 0)
        {
            creatorId = reinterpret_cast<CCAreaOfEffectObject *>(obj->AsAreaOfEffectObject())->creatorId;
        }
    }
    effect->SetCreator(creatorId);
}

// FUNCTION: 0x0079F4F0
bool SEffectsHolder::IsHolderCreator(CGameEffect *effect)
{
    int c = effect->creatorId;
    return c == (int)Get();
}

// FUNCTION: 0x0079F510
int SEffectsHolder::SyncPartner(CGameEffect *effect)
{
    if (!IsHolderCreator(effect))
        return effect->creatorId;
    return effect->GetObject(1);
}

// FUNCTION: 0x0079F540
void CGameObject::GetVisualParams(CGameEffect *self, VisualEffectParams *param_2, int *param_3)
{
    CDataArrays *a = &self->engineParams;
    if (a->GetInteger(4) != 0)
    {
        float local[4];
        float w = 1.0f;
        void *t = ((Math::VectorUA4f *)local)->SetFromVector3W((const float *)a->GetVector(3), w);
        param_2->SetTint(t);
    }
    float s = a->GetFloat(3);
    param_2->scale = s;
    if (s < 0.000001f)
    {
        param_2->scale = 1.0f;
    }
    param_2->f0 = a->GetInteger(2);
    *param_3 = a->GetInteger(5);
}

// FUNCTION: 0x00A53690
int CGameEffect::GetAnimation()
{
    return animation;
}

// FUNCTION: 0x00A650C0
void CGameEffect::ReadEffectRow()
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x88);
    if (table != 0 && effectType >= 0xc)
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

// From src/Game/0x00A65250_CGameEffect_SetCreator.cpp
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
    int r = GetEffectsTableInt(0xb2b84870, 0);
    return r;
}

// FUNCTION: 0x00A653B0
bool CGameEffect::ConsidersHostile()
{
    return GetEffectsTableInt(0x1f420294, 0) != 0;
}

// FUNCTION: 0x00A653D0
bool CGameEffect::IsSync()
{
    float f;
    if (syncState != -1)
        return syncState == 1;
    syncState = 0;
    if (effectType == 7)
    {
        syncState = GetInteger(0) > 0;
    }
    else
    {
        int ability = abilityId;
        if (ability != 0)
        {
            if (GetAnimationPriority() > 0)
            {
                if (GetAnimation() != 0)
                {
                    C2DASource *table = g_rules->gdaStore->FindTable(0x65);
                    if (table != 0)
                    {
                        if (table->GetFloatByRowId(ability, 0x414a699c, &f))
                        {
                            int nv;
                            if (f > 0.0f)
                                nv = 1;
                            else
                                nv = 0;
                            syncState = nv;
                        }
                    }
                }
            }
        }
    }
    return syncState == 1;
}

// FUNCTION: 0x00A65490
void CGameEffect::WriteToSave(void *resGff, unsigned int parentStruct, void *blockRef)
{
    Gff4::BlockRef *this_00 = (Gff4::BlockRef *)blockRef;
    Gff4::BlockRef a;
    Gff4::BlockRef b;

    void *ps = (void *)parentStruct;

    if ((*(int *)blockRef != 0)
            ? (a.block = 0, a.blockOffset = 0, a.offset = 0, b.block = 0, b.blockOffset = 0, b.offset = 0, true)
            : (a.block = 0, a.blockOffset = 0, a.offset = 0, b.block = 0, b.blockOffset = 0, b.offset = 0, false))
    {
        blockRef = (void *)(unsigned int)id;
        this_00->SetInt32(Gff4::FieldId::SavegameEffectID, &blockRef);
        blockRef = (void *)(unsigned int)effectType;
        this_00->SetInt32(Gff4::FieldId::SavegameEffectType, &blockRef);
        blockRef = (void *)(unsigned int)durationType;
        this_00->SetInt32(Gff4::FieldId::SavegameEffectDurationType, &blockRef);
        blockRef = (void *)(unsigned int)duration;
        this_00->SetInt32(Gff4::FieldId::SavegameEffectDuration, &blockRef);
        blockRef = (void *)(unsigned int)elapsed;
        this_00->SetInt32(Gff4::FieldId::SavegameEffectTimeIndex, &blockRef);
        blockRef = (void *)(unsigned int)GetAnimation();
        this_00->SetInt32(Gff4::FieldId::SavegameEffectAnimation, &blockRef);
        blockRef = (void *)(unsigned int)GetAnimationPriority();
        this_00->SetInt32(Gff4::FieldId::SavegameEffectPriority, &blockRef);
        blockRef = (void *)(unsigned int)creatorId;
        this_00->SetUInt32(Gff4::FieldId::SavegameEffectCreator, &blockRef);
        blockRef = (void *)(unsigned int)abilityId;
        this_00->SetInt32(Gff4::FieldId::SavegameEffectAbilityID, &blockRef);
        if (this_00->HasField(Gff4::FieldId::SavegameEffectResource2))
        {
            blockRef = (void *)(unsigned int)aoeObjectId;
            this_00->SetInt32(Gff4::FieldId::SavegameEffectResource2, &blockRef);
        }
        if (this_00->HasField(Gff4::FieldId::SavegameEffectFlags))
        {
            blockRef = (void *)(unsigned int)GetFlags();
            this_00->SetInt32(Gff4::FieldId::SavegameEffectFlags, &blockRef);
        }
        a = this_00->GetStructField(Gff4::FieldId::SavegameDataarray);
        b = this_00->GetStructField(Gff4::FieldId::SavegameEffectEngineData);
    }
    else
    {
        ((CResGFF *)resGff)->WriteFieldDWORD(ps, id, "Id");
        ((CResGFF *)resGff)->WriteFieldWORD(ps, (unsigned short)effectType, "Type");
        ((CResGFF *)resGff)->WriteFieldBYTE(ps, (unsigned char)durationType, "DurationType");
        ((CResGFF *)resGff)->WriteFieldDWORD(ps, duration, "Duration");
        ((CResGFF *)resGff)->WriteFieldDWORD(ps, elapsed, "Time");
        ((CResGFF *)resGff)->WriteFieldDWORD(ps, creatorId, "CreatorId");
        ((CResGFF *)resGff)->WriteFieldDWORD(ps, abilityId, "AbilityId");
    }
    ((CDataArrays *)this)->WriteToSave(resGff, parentStruct, &a);
    engineParams.WriteToSave(resGff, parentStruct, &b);
}

// FUNCTION: 0x00A656F0
void CGameEffect::ReadFromSave(CResGFF *resGff, unsigned int parentStruct, Gff4::BlockRef *blockRef)
{
    Gff4::BlockRef *block = blockRef;
    Gff4::BlockRef v1;
    Gff4::BlockRef v2;
    if (*(int *)block != 0)
    {
        v1.block = 0;
        v1.blockOffset = 0;
        v1.offset = 0;
        v2.block = 0;
        v2.blockOffset = 0;
        v2.offset = 0;
        blockRef = 0;
        this->id = block->GetRawDword(Gff4::FieldId::SavegameEffectID, (unsigned int *)&blockRef);
        blockRef = (Gff4::BlockRef *)this->effectType;
        this->effectType = block->GetRawDword(Gff4::FieldId::SavegameEffectType, (unsigned int *)&blockRef);
        blockRef = (Gff4::BlockRef *)this->durationType;
        this->durationType = block->GetRawDword(Gff4::FieldId::SavegameEffectDurationType, (unsigned int *)&blockRef);
        blockRef = (Gff4::BlockRef *)this->duration;
        this->duration = block->GetRawDword(Gff4::FieldId::SavegameEffectDuration, (unsigned int *)&blockRef);
        blockRef = (Gff4::BlockRef *)this->elapsed;
        this->elapsed = block->GetRawDword(Gff4::FieldId::SavegameEffectTimeIndex, (unsigned int *)&blockRef);
        blockRef = (Gff4::BlockRef *)GetAnimation();
        this->animation = block->GetRawDword(Gff4::FieldId::SavegameEffectAnimation, (unsigned int *)&blockRef);
        blockRef = (Gff4::BlockRef *)this->GetAnimationPriority();
        this->animationPriority = block->GetRawDword(Gff4::FieldId::SavegameEffectPriority, (unsigned int *)&blockRef);
        blockRef = (Gff4::BlockRef *)this->creatorId;
        this->SetCreator(block->GetRawDword(Gff4::FieldId::SavegameEffectCreator, (unsigned int *)&blockRef));
        blockRef = (Gff4::BlockRef *)this->abilityId;
        this->abilityId = block->GetRawDword(Gff4::FieldId::SavegameEffectAbilityID, (unsigned int *)&blockRef);
        if (block->HasField(Gff4::FieldId::SavegameEffectResource2))
        {
            blockRef = (Gff4::BlockRef *)this->aoeObjectId;
            this->aoeObjectId = block->GetRawDword(Gff4::FieldId::SavegameEffectResource2, (unsigned int *)&blockRef);
        }
        if (!block->IsFieldUnset(Gff4::FieldId::SavegameEffectFlags))
        {
            blockRef = (Gff4::BlockRef *)GetFlags();
            this->flags = block->GetRawDword(Gff4::FieldId::SavegameEffectFlags, (unsigned int *)&blockRef);
        }
        v1 = block->GetStructField(Gff4::FieldId::SavegameDataarray);
        if (block->HasField(Gff4::FieldId::SavegameEffectEngineData))
        {
            v2 = block->GetStructField(Gff4::FieldId::SavegameEffectEngineData);
            engineParams.ReadFromSave(resGff, parentStruct, &v2);
        }
    }
    else
    {
        v1.block = 0;
        v1.blockOffset = 0;
        v1.offset = 0;
        v2.block = 0;
        v2.blockOffset = 0;
        v2.offset = 0;
        this->id = resGff->ReadFieldDWORD((void *)parentStruct, "Id", (int *)&blockRef, 0);
        this->effectType = resGff->ReadFieldWORD((unsigned int *)parentStruct, "Type", (int *)&blockRef, 0);
        this->durationType = resGff->ReadFieldBYTE((unsigned int *)parentStruct, "DurationType", (int *)&blockRef, 0);
        this->duration = resGff->ReadFieldDWORD((void *)parentStruct, "Duration", (int *)&blockRef, 0);
        this->elapsed = resGff->ReadFieldDWORD((void *)parentStruct, "Time", (int *)&blockRef, 0);
        this->SetCreator(resGff->ReadFieldDWORD((void *)parentStruct, "CreatorId", (int *)&blockRef, 0));
        this->abilityId = resGff->ReadFieldDWORD((void *)parentStruct, "AbilityId", (int *)&blockRef, 0);
    }
    CDataArrays::ReadFromSave(resGff, parentStruct, &v1);
}

// Folded getter of +0x3C (0x004F6A90); placed after ReadFromSave so VC8 keeps the call out of line.
int CGameEffect::GetFlags()
{
    return flags;
}

// FUNCTION: 0x00A659C0
unsigned int __cdecl CGameEffect::DefineSaveStruct(void *templateSet)
{
    Gff4::Template t(0x31454d47);
    AddSaveField(t, Gff4::FieldId::SavegameEffectID, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectType, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectDurationType, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectDuration, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectTimeIndex, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectAnimation, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectPriority, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectCreator, 4);
    AddSaveField(t, Gff4::FieldId::SavegameEffectAbilityID, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectResource2, 5);
    AddSaveField(t, Gff4::FieldId::SavegameEffectFlags, 5);
    unsigned int r = CDataArrays::DefineSaveStruct(templateSet);
    AddSaveField(t, Gff4::FieldId::SavegameDataarray, r | 0x40000000);
    AddSaveField(t, Gff4::FieldId::SavegameEffectEngineData, r | 0x40000000);
    r = ((Gff4::RootedFile *)templateSet)->AddTemplate(&t);
    return r;
}

int CGameEffect::s_nextEffectId = 1;
