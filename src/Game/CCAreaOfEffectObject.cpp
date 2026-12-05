// The original translation unit of the object 0x007E45E0..0x007E6630 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)
#include "CCAreaOfEffectObject.h"
#include "AIMaster.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CRules.h"
#include "CResGFF.h"
#include "CScriptEvent.h"
#include "Clock.h"
#include "EC/WorldTimer.h"
#include "ECBase/ECString.h"
#include "ECMemory/ECMemory.h"
#include "Gff4/BlockRef.h"
#include "Math/Vector3f.h"
#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/Grid.h"
#include "Pathfinding/World.h"
#include "ObjectTimer.h"
#include "Quaternion.h"
#include "Geometry.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <intrin.h>
#include <math.h>

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

// Object-ID lists use the pointer-element push_back (0x006F1340), also seen in
// CCTrigger::SetLocation. Packed grid cells use the unsigned overload (0x0049D170).
static __forceinline void AppendAreaEffectId(ECBase::ECDynArray<unsigned int> &ids, const unsigned int &id)
{
    reinterpret_cast<std::vector<void *> *>(&ids)->push_back(reinterpret_cast<void *const &>(id));
}

extern const int DAT_00B5940C;

extern const bool DAT_00B59409;

extern CRules *g_rules;

static __forceinline void SetAreaEffectTag(CCAreaOfEffectObject &object, const ECBase::ECString &tag)
{
    object.SetTag(const_cast<ECBase::ECString *>(&tag));
}

static __forceinline int *AsObjectOut(CGameObject *&raw)
{
    return reinterpret_cast<int *>(&raw);
}

static __forceinline CCCreature *LookupCreature(CGameObjectArray *objects, unsigned int id, CGameObject *&raw)
{
    if (objects->GetGameObject(id, AsObjectOut(raw)) == DAT_00B59409 && raw)
        return raw->GetCreature();
    return 0;
}

static __forceinline const Vector3 &AsVector3(const Math::Vector4f &v)
{
    return *reinterpret_cast<const Vector3 *>(&v);
}

static __forceinline void *AsAbilityArg(const unsigned int &abilityId)
{
    return reinterpret_cast<void *>(abilityId);
}

static __forceinline Math::Vector4f Difference(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f result;
    result.v = _mm_sub_ps(a.v, b.v);
    return result;
}

#include "CCObject.h"
#include "CResRef.h"
#include "CCCombatData.h"
#include "AnimationEvent.h"
#include "CCPlaceable.h"
#include "ItemMove.h"
#include "SmartData/Attribute.h"
#include <xmmintrin.h>
#include "CGameObject.h"
#include "AnimBase.h"
#include "EffectsHolder.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "CRoom.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "Gff4/StructReader.h"
#include "ECBase/ECDynArray.h"
#include <dao_x87.h>
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectMatcherVector.h"
#include "CurrentActionQueue.h"
#include "CSCommandHandler.h"
#include "CDataArrays.h"
#include "CSSubActionHandler.h"
#include "SubAction.h"
#include "EclipseGame.h"
#include "ClientAIMaster.h"
#include "VisualEffectParams.h"
#include "SEffectsHolder.h"
#include "ResRef.h"
#include "GameModeDialogData.h"
#include "LodManager.h"
#include "AnimationRequest.h"
#include "Command.h"
#include "CVirtualMachine.h"
#include "LocString.h"
#include "Animation/AnimationManager.h"
#include "VfxManager.h"
#include "GraphicsStructures/Object.h"
#include "GdaTables.h"
#include "CAmbientDialogManager.h"
#include "FloatyLayer.h"
#include "ObjectMap.h"
#include "EventListener.h"
#include "CCCreatureStats.h"
#include "SubActionPool.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "AnimationPlacement.h"
#include "GameModeController.h"
#include "CProjectile.h"
#include "ItemRepository.h"
#include "Journal.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "LookAt.h"
#include "Graphics/IAnimatable.h"
#include <stdlib.h>
#include "CameraControllerExplore.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Plane.h"
#include <float.h>

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientOptions *g_ClientOptions;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

#include "World.h"
#include "WideStringStream.h"
#include "GameModeLoadingState.h"
#include "Gff4/Field.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "AnimEvent.h"
#include "CommandParameterBlock.h"

template __declspec(noinline)
WideStringStream &WideStringStream::operator<< <unsigned long>(unsigned long); // 0x00705A30

namespace
{
class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};

} // namespace

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2(void *object);

}

extern LodManager g_lodManager;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

namespace std
{
template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const;

template __declspec(noinline) void list<unsigned int>::pop_front();

} // namespace std

class Commands
{
  public:
    int Start(void *a, void *b); // 0x0064A500
    void End(int a);             // 0x0064A510
};

bool IsLogSuppressed();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CClientExoApp *g_clientExoApp;

extern CVirtualMachine *g_pVirtualMachine;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

extern ECBase::ECString g_emptyString;

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

template __declspec(noinline) std::list<Command *>::size_type std::list<Command *>::size() const;

static __forceinline Command *&ReadCurrentCommand(Core::ListQueue<Command *> &queue,
                                                  const ECBase::ECList<Command *>::Cursor *__restrict position)
{
    if (position->second)
    {
        return *position->first;
    }
    return queue.defaultValue;
}

// FUNCTION: 0x007E45E0
void CCAreaOfEffectObject::FreeStateBuffers()
{
    if (this->stateFlags != 0)
    {
        ECMemory::Free(this->stateFlags);
        this->stateFlags = 0;
    }
    if (this->stateAnimIds != 0)
    {
        ECMemory::Free(this->stateAnimIds);
        this->stateAnimIds = 0;
    }
    if (this->stateBuffer2 != 0)
    {
        ECMemory::Free(this->stateBuffer2);
        this->stateBuffer2 = 0;
    }
    if (this->stateBuffer1 != 0)
    {
        ECMemory::Free(this->stateBuffer1);
        this->stateBuffer1 = 0;
    }
    if (this->stateBuffer0 != 0)
    {
        ECMemory::Free(this->stateBuffer0);
        this->stateBuffer0 = 0;
    }
    if (this->stateAnimator != 0)
    {
        // The animator's first virtual slot is its scalar deleting destructor.
        typedef void(__thiscall * DeletingDestructor)(StateAnimator *, unsigned int);
        (*reinterpret_cast<DeletingDestructor **>(stateAnimator))[0](stateAnimator, 1);
        this->stateAnimator = 0;
    }
}

// FUNCTION: 0x007E4680
int CCAreaOfEffectObject::SetStateAnimation(unsigned short state, unsigned char index)
{
    ECBase::ECString name;
    this->stateAnimIds[index] = state;
    ECBase::ECString::Format(&name, L"anim_%2.2d", (unsigned int)state);
    return 0;
}

// FUNCTION: 0x007E4720
void CCAreaOfEffectObject::SetCreatorId(unsigned int creatorId)
{
    this->creatorId = creatorId;
}

// FUNCTION: 0x007E4730
void CCAreaOfEffectObject::CornerFromLocal(__m128 *base, const Quaternion *q, float x, float y, __m128 *out)
{
    Math::Vector4f v;
    Math::Vector4f r;
    v.x = x;
    v.y = y;
    v.z = 0.0f;
    Math::Vector4f *rot = Quaternion::RotateVector(&r, q, &AsVector3(v));
    __m128 sum = _mm_add_ps(*base, rot->v);
    *out = sum;
}

// FUNCTION: 0x007E4780
void CCAreaOfEffectObject::AIUpdate(float arg)
{
    unsigned char index = 0;
    if (0 < this->stateCount)
    {
        unsigned int i = 0;
        do
        {
            if (this->stateFlags[i] > 0)
            {
                this->stateFlags[i] = 0;
                if (this->stateAnimIds[i] == 1)
                {
                    this->SetStateAnimation(2, index);
                }
            }
            index = index + 1;
            i = index;
        } while ((int)i < this->stateCount);
    }
    if (this->stateAnimator != 0 && this->stateAnimatorReady == 0)
    {
        this->stateAnimatorReady = 1;
    }
}

// FUNCTION: 0x007E4810
int CCAreaOfEffectObject::ContainsPoint(const float *point)
{
    const Math::Vector4f &pt = *reinterpret_cast<const Math::Vector4f *>(point);
    Math::Vector4f d = Difference(pt, this->position);
    float dist = (d.x * d.x + d.y * d.y) + d.z * d.z;
    float r2 = this->radius * this->radius;
    if (dist <= r2)
    {
        if (this->shape == 'S')
        {
            return 1;
        }
        if (this->shape == 'R')
        {
            Math::Vector4f *c = this->corners;
            if (c != 0)
            {
                float zero = 0.0f;
                for (int i = 0; i < 4; ++i)
                {
                    int j = (i == 3) ? 0 : i + 1;
                    Math::Vector4f p = Difference(pt, c[i]);
                    Math::Vector4f edge = Difference(this->corners[j], this->corners[i]);
                    float cross = edge.x * p.y - p.x * edge.y;
                    if (cross > zero)
                    {
                        return 0;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x007E4920
void CCAreaOfEffectObject::SetShape(char shape, float a, float b)
{
    this->shape = (unsigned char)shape;
    switch ((unsigned char)shape)
    {
    case 'R':
        this->width = a;
        this->length = b;
        {
            float ha = a * 0.5f;
            float hb = b * 0.5f;
            this->radius = sqrtf((float)(ha * ha) + (float)(hb * hb));
        }
        this->corners = reinterpret_cast<Math::Vector4f *>(new Vector3f[4]);
        break;
    case 'S':
        this->radius = a;
        return;
    }
}

// From src/Game/0x007E4A30_CCAreaOfEffectObject_RaiseEnterOrExitEvent.cpp
// FUNCTION: 0x007E4A30
void CCAreaOfEffectObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void *otherObject,
                                                 unsigned char runNow)
{
    a = this->creatorId;
    otherObject = (void *)this->abilityId;
    CCObject::RaiseEnterOrExitEvent(enter, a, b, otherObject, runNow);
}

// FUNCTION: 0x007E4A50
void CCAreaOfEffectObject::EventHandler(int eventId, int a, void *b, int c, int d)
{
    if (eventId == 0xb && this->effectId >= 0)
    {
        unsigned int id = this->attachedToId;
        CCArea *area = g_clientExoApp->GetAreaById(id);
        this->destroyRequested = 0;
        if (area != 0)
        {
            area->RemoveEffectById(this->effectId);
            return;
        }
        CCObject *obj = g_clientExoApp->GetObjectById(id);
        if (obj != 0)
        {
            obj->RemoveEffectById(this->effectId);
            return;
        }
    }
    CCObject::EventHandler(eventId, a, b, c, d);
}

// FUNCTION: 0x007E4AF0
void CCAreaOfEffectObject::Update()
{
    if (this->placeAtOwnerPending != 0 && this->attachedToId != 0xffffffff)
    {
        CCObject *owner = g_clientExoApp->GetObjectById(this->attachedToId);
        if (owner != 0)
        {
            SetLocation(owner->Area(), &owner->position, 0);
            this->placeAtOwnerPending = 0;
        }
    }
    if (this->heartbeatPending)
    {
        this->heartbeatPending = false;
        CScriptEvent *ev = new CScriptEvent();
        ev->type = 0x4a;
        unsigned int creator = static_cast<const volatile unsigned int &>(creatorId);
        static_cast<CScriptEvent *volatile &>(ev)->creator = creator;
        ev->SetObject(0, CGameObject_data.Get());
        ev->SetInteger(0, this->abilityId);
        RunEventScript(ev);
    }
    unsigned __int64 t = Clock::Microseconds();
    this->objectTimer->Update();
    if (this->durationType == 2)
    {
        unsigned int r = this->objectTimer->deltaMilliseconds;
        if (this->durationMs <= r)
        {
            ForScript_DestroyObject(0);
            return;
        }
        this->durationMs = this->durationMs - r;
    }
    UpdateEffects();
    StepCommands(static_cast<int>(t), static_cast<int>(t >> 32));
}

// From src/Game/0x007E4C70_CCAreaOfEffectObject_SaveToStruct.cpp
// FUNCTION: 0x007E4C70
void CCAreaOfEffectObject::SaveToStruct(void *saveStruct)
{
    Gff4::BlockRef *this_00 = (Gff4::BlockRef *)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    this_00->SetInt32(Gff4::FieldId::SavegameAOEID, &this->areaEffectId);
    *(unsigned char *)&saveStruct = this->shape;
    this_00->SetUInt8(Gff4::FieldId::SavegameAOEShape, &saveStruct);
    this_00->SetFloat(Gff4::FieldId::SavegameAOERadius, &this->radius);
    this_00->SetFloat(Gff4::FieldId::SavegameAOEWidth, &this->width);
    this_00->SetFloat(Gff4::FieldId::SavegameAOELength, &this->length);
    saveStruct = (void *)this->creatorId;
    this_00->SetInt32(Gff4::FieldId::SavegameAOECreator, &saveStruct);
    saveStruct = (void *)this->durationMs;
    this_00->SetUInt32(Gff4::FieldId::SavegameAOEDuration, &saveStruct);
    this_00->SetUInt8(Gff4::FieldId::SavegameAOEDurationType, &this->durationType);
    *(unsigned char *)&saveStruct = (unsigned char)this->placeAtOwnerPending;
    this_00->SetUInt8(Gff4::FieldId::SavegameAOELinked, &saveStruct);
    this_00->SetInt32(Gff4::FieldId::SavegameAOEAbilityID, &this->abilityId);
    this_00->SetInt32(Gff4::FieldId::SavegameAOEFlags, &this->flags);
    if (this_00->HasField(Gff4::FieldId::SavegameAOEStationary))
    {
        *(unsigned char *)&saveStruct = (unsigned char)this->stationary;
        this_00->SetUInt8(Gff4::FieldId::SavegameAOEStationary, &saveStruct);
    }
}

int CCObject::ContainsPoint(const float *)
{
    return 0;
}

void CCObject::AIUpdate(float)
{
}

// FUNCTION: 0x007E4DA0
void CCAreaOfEffectObject::SetAreaEffectId(int areaEffectId)
{
    this->vf68();
    this->areaEffectId = areaEffectId;
    C2DASource *table = g_rules->gdaStore->FindTable(0x60);
    ECBase::ECString rowName;
    table->GetStringByRowId(this->areaEffectId, 0x4de70e62, &rowName);
    bool isS = rowName == "C";
    if (isS)
    {
        float v;
        table->GetFloatByRowId(this->areaEffectId, 0xae283c02, &v);
        this->SetShape('S', v, 0.0f);
    }
    else
    {
        bool isR = rowName == "R";
        if (isR)
        {
            float fa;
            float fb;
            table->GetFloatByRowId(this->areaEffectId, 0xe2a7d62f, &fa);
            table->GetFloatByRowId(this->areaEffectId, 0xf8aa73dd, &fb);
            this->SetShape('R', fa, fb);
        }
    }
    ECBase::ECString tagStr;
    table->GetStringByRowId(this->areaEffectId, 0xb49ca166, &tagStr);
    SetAreaEffectTag(*this, tagStr.ToIdentifier());
    int b = CGameObject_data.Get();
    ECBase::ECString *tagTextPtr = &this->tagText;
    g_clientExoApp->GetModule()->SetNamedSlot(tagTextPtr, b);
    ECBase::ECString text;
    const wchar_t *p = tagTextPtr->c_str();
    ECBase::ECString::Format(&text, L"(%u)%ls", CGameObject_data.Get(), p);
    const wchar_t *q = text.c_str();
    this->vf70(q);
    this->vf64();
}

// FUNCTION: 0x007E5060
int CCAreaOfEffectObject::ReadFields(void *gff3Struct, void *resGff, void *gff4Struct)
{
    int local_74 = 0;
    unsigned char local_75;
    bool local_6d = false;
    float local_6c;
    float local_68;

    if (gff3Struct != 0)
    {
        CCObject::ReadFields((CResGFF *)gff3Struct, (unsigned int *)resGff, 2);
        CResGFF *gff = (CResGFF *)gff3Struct;
        unsigned int *h = (unsigned int *)resGff;
        int iVar6 = gff->ReadFieldINT(h, "AreaEffectId", &local_74, 0);
        this->areaEffectId = iVar6;
        this->SetAreaEffectId(iVar6);
        local_6d = true;
        local_75 = gff->ReadFieldBYTE(h, "Shape", &local_74, 0);
        iVar6 = gff->ReadFieldINT(h, "SpellLeve", &local_74, 0);
        this->spellLevel = iVar6;
        if (local_75 == 'S')
        {
            local_68 = gff->ReadFieldFLOAT(h, "Radius", &local_74, 0.0f);
            this->SetShape('S', local_68, 0.0f);
        }
        else if (local_75 == 'R')
        {
            local_68 = gff->ReadFieldFLOAT(h, "Length", &local_74, 0.0f);
            local_6c = gff->ReadFieldFLOAT(h, "Width", &local_74, 0.0f);
            this->SetShape('R', local_6c, local_68);
        }
        this->attachedToId = gff->ReadFieldDWORD(resGff, "LinkedToObject", &local_74, 0);
        this->creatorId = gff->ReadFieldDWORD(resGff, "CreatorId", &local_74, 0);
        this->lastEntered = gff->ReadFieldDWORD(resGff, "LastEntered", &local_74, 0);
        this->lastLeft = gff->ReadFieldDWORD(resGff, "LastLeft", &local_74, 0);
        this->durationMs = gff->ReadFieldDWORD(resGff, "Duration", &local_74, 0);
        this->durationType = gff->ReadFieldBYTE(h, "DurationType", &local_74, 0);
    }
    Gff4::BlockRef *g4 = static_cast<Gff4::BlockRef *>(gff4Struct);
    if (g4->block != 0)
    {
        local_74 = CCObject::LoadFromStruct(gff4Struct);
        this->areaEffectId = g4->GetRawDword(0x40db, (unsigned int *)&this->areaEffectId);
        local_75 = this->shape;
        this->shape = g4->GetUInt8(0x40dc, &local_75);
        this->radius = g4->GetFloat(0x40dd, this->radius);
        this->width = g4->GetFloat(0x40de, this->width);
        this->length = g4->GetFloat(0x40df, this->length);
        *(unsigned int *)&local_6c = this->creatorId;
        this->creatorId = g4->GetRawDword(0x40e0, (unsigned int *)&local_6c);
        *(unsigned int *)&local_6c = this->durationMs;
        this->durationMs = g4->GetRawDword(0x40e1, (unsigned int *)&local_6c);
        this->durationType = g4->GetUInt8(0x40e2, &this->durationType);
        local_75 = (unsigned char)this->placeAtOwnerPending;
        this->placeAtOwnerPending = g4->GetUInt8(0x40e3, &local_75);
        this->abilityId = g4->GetRawDword(0x416e, (unsigned int *)&this->abilityId);
        // Exe quirk: default value pointer for flags (0x416f) is &this->abilityId (+0x4d4, lea ebx,[esi+0x4d4] at
        // 0x007E5364).
        this->flags = g4->GetRawDword(0x416f, (unsigned int *)&this->abilityId);
        if (g4->HasField(0x4170))
        {
            local_75 = (unsigned char)this->stationary;
            this->stationary = g4->GetUInt8(0x4170, &local_75);
        }
        switch ((char)this->shape)
        {
        case 'R':
            this->SetShape('R', this->width, this->length);
            break;
        case 'S':
            this->SetShape('S', this->radius, 0.0f);
            break;
        }
        this->heartbeatPending = false;
    }
    C2DASource *table = g_rules->gdaStore->FindTable(0x60);
    if (!local_6d && table != 0)
    {
        this->vf68();
        ECBase::ECString a;
        table->GetStringByRowId(this->areaEffectId, 0xb49ca166, &a);
        SetAreaEffectTag(*this, a.ToIdentifier());
        SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> *attr = &this->CGameObject_data;
        int v = attr->Get();
        ECBase::ECString *tag = &this->tagText;
        g_clientExoApp->GetModule()->SetNamedSlot(tag, v);
        ECBase::ECString s;
        const wchar_t *p = tag->c_str();
        ECBase::ECString::Format(&s, L"(%u)%ls", attr->Get(), p);
        const wchar_t *q = s.c_str();
        this->vf70(q);
        this->vf64();
    }
    return local_74;
}

// FUNCTION: 0x007E5560
void CCAreaOfEffectObject::ExitListedCreatures(int unused)
{
    ECBase::ECDynArray<unsigned int> &list = GetArea()->creatures;
    for (unsigned int i = 0; i < list.size(); ++i)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(list[i]);
        if (creature != 0 && ContainsPoint(&creature->position.x) != 0)
        {
            if (creature->triggerSet.VectorContains(CGameObject_data.Get()))
            {
                unsigned int key = CGameObject_data.Get();
                creature->triggerSet.RemoveValue(key);
                CCObject::RaiseEnterOrExitEvent(0, creatorId, creature->CGameObject_data.Get(), AsAbilityArg(abilityId),
                                                1);
            }
        }
    }
}

// From src/Game/0x007E5670_CCAreaOfEffectObject_RemoveFromArea.cpp
// The count as an int phi (sar/je in both tests); the key in its own block shares the
// count temporary's slot; the barriers keep the three exits' epilogues separate.
static __forceinline int StampedCellsNonEmpty(ECBase::ECDynArray<unsigned int> *cells)
{
    if (cells->RawFirst() == 0)
        return 0;
    return cells->RawLast() - cells->RawFirst();
}

// FUNCTION: 0x007E5670
void CCAreaOfEffectObject::RemoveFromArea()
{
    CCArea *area = this->Area();
    if (area != 0)
    {
        this->ExitListedCreatures(1);
        area->RemoveObject(this->CGameObject_data.Get());
        {
            unsigned int key = this->CGameObject_data.Get();
            area->triggerAndAreaOfEffectIds.RemoveValue(key);
        }
        Pathfinding::World *w = g_clientExoApp->pathfindingWorld;
        if (w != 0)
        {
            Pathfinding::AreaGridMap *grids = w->areaGrids;
            if (grids != 0)
            {
                void **slot = (void **)grids->Find((int)area->CGameObject_data.Get());
                Pathfinding::Grid *grid = slot != 0 ? (Pathfinding::Grid *)*slot : 0;
                if (grid != 0)
                {
                    ECBase::ECDynArray<unsigned int> *cells = &this->stampedGridCells;
                    for (;;)
                    {
                        if (!StampedCellsNonEmpty(cells))
                            break;
                        unsigned int v = cells->Back();
                        if (StampedCellsNonEmpty(cells))
                        {
                            cells->RawLastRef() = cells->RawLast() - 1;
                        }
                        grid->RemovePlaceableCounter((int)v >> 16, v & 0xffff);
                    }
                    _ReadWriteBarrier();
                    this->areaId = (unsigned int)-1;
                    return;
                }
            }
        }
        _ReadWriteBarrier();
        this->areaId = (unsigned int)-1;
        return;
    }
    this->areaId = (unsigned int)-1;
}

// From src/Game/0x007E5770_CCAreaOfEffectObject_CCAreaOfEffectObject.cpp
// FUNCTION: 0x007E5770
CCAreaOfEffectObject::~CCAreaOfEffectObject()
{
    CGameObject *obj;
    this->FreeStateBuffers();
    if (this->attachedToId != DAT_00B5940C)
    {
        CGameObjectArray *objects = g_clientExoApp->objectArray;
        if (objects->GetGameObject(this->attachedToId, AsObjectOut(obj)) == DAT_00B59409)
        {
            CCCreature *p = obj->GetCreature();
            if (p != 0)
            {
                {
                    unsigned int item = CGameObject_data.Get();
                    p->ownedAreasOfEffect.RemoveValue(item);
                }
                {
                    unsigned int item = CGameObject_data.Get();
                    if (p->attachedIds.InlineSize() != 0) // size() is out of line in this unit
                        p->attachedIds.RemoveValue(item);
                }
            }
        }
    }
    this->RemoveFromArea();
    if (this->corners != 0)
    {
        ::operator delete(this->corners);
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        module->RemoveNamedSlot(&tagText, CGameObject_data.Get());
    }
}

// From src/Game/0x007E5950_CCAreaOfEffectObject_ScanCreatures.cpp
// FUNCTION: 0x007E5950
void CCAreaOfEffectObject::ScanCreatures(const Math::Vector4f *from, const Math::Vector4f *to)
{
    struct
    {
        union {
            unsigned int present;
            float minX;
        };
        CGameObject *object;
        unsigned int effectId;
    } scan;

    if (!GetArea())
        return;

    Math::Vector4f destination;
    Math::Vector4f fromOffset;
    Math::Vector4f sum;
    Math::Vector4f currentOffset;
    Math::Vector4f saved;
    Math::Vector4f stationaryOffset;
    Math::Vector4f segmentOffset;
    Math::Vector4f nearestStorage;

    if (to)
        destination.v = to->v;
    else
        destination.v = position.v;

    ECBase::ECDynArray<unsigned int> *list = &GetArea()->objectIds;
    scan.minX = destination.x;
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    unsigned int start = 0;
    float maxX = scan.minX;
    if (from)
    {
        scan.minX = from->x > destination.x ? destination.x : from->x;
        maxX = from->x < destination.x ? destination.x : from->x;
    }
    GetArea()->FindObjectIndexByX(&start, (float)(scan.minX - radius - 0.5));

    // size() is out of line in this unit (GetCreaturesInside 0x007E5E60); here the exe has VC8's inline
    // vector::size, which another element type's vector still gives
    for (unsigned int i = start; i < reinterpret_cast<const std::vector<int> *>(list)->size(); ++i)
    {
        if (objects->GetGameObject((*list)[i], AsObjectOut(scan.object)) == DAT_00B59409 && scan.object->AsObject() &&
            (unsigned char)scan.object->AsObject()->IsActive() && !scan.object->AsObject()->ForScript_IsDead())
        {
            if (scan.object->typeId == 6)
            {
                CCCreature *creature = scan.object->GetCreature();
                scan.present = CGameObject_data.Get();
                scan.present = creature->triggerSet.VectorContains(scan.present);

                int inside;
                if (shape == 'S')
                {
                    if (from)
                    {
                        sum.v = _mm_add_ps(creature->position.v, destination.v);
                        const Math::Vector4f *nearest =
                            Geometry::NearestPointOnSegment(&nearestStorage, &destination, from, &sum);
                        saved.v = creature->position.v;
                        __m128 point = nearest->v;
                        segmentOffset.v = _mm_sub_ps(saved.v, point);

                        if (Vector3::Magnitude(AsVector3(segmentOffset)) <= radius)
                        {
                            fromOffset.v = _mm_sub_ps(saved.v, from->v);
                            if (Vector3::Magnitude(AsVector3(fromOffset)) > radius && !scan.present)
                            {
                                scan.present = 1;
                                scan.effectId = CGameObject_data.Get();
                                creature->triggerSet.FindOrAppend(scan.effectId);
                                CCObject::RaiseEnterOrExitEvent(1, creatorId, creature->CGameObject_data.Get(),
                                                                AsAbilityArg(abilityId), 0);
                            }
                        }
                        __m128 previous = from->v;
                        _ReadWriteBarrier();
                        currentOffset.v = _mm_sub_ps(creature->position.v, previous);
                        inside = Vector3::Magnitude(AsVector3(currentOffset)) <= radius;
                    }
                    else
                    {
                        stationaryOffset.v = _mm_sub_ps(creature->position.v, destination.v);
                        inside = Vector3::Magnitude(AsVector3(stationaryOffset)) <= radius;
                        if (inside)
                            _ReadWriteBarrier();
                    }
                }
                else
                {
                    inside = ContainsPoint(&creature->position.x);
                    if (inside == 1)
                        _ReadWriteBarrier();
                }

                if (inside == 1)
                {
                    if (!scan.present)
                    {
                        scan.effectId = CGameObject_data.Get();
                        creature->triggerSet.FindOrAppend(scan.effectId);
                        if (!creature->IsInConversation())
                            CCObject::RaiseEnterOrExitEvent(1, creatorId, creature->CGameObject_data.Get(),
                                                            AsAbilityArg(abilityId), 0);
                    }
                    continue;
                }
                else if (scan.present)
                {
                    scan.effectId = CGameObject_data.Get();
                    creature->triggerSet.RemoveValue(scan.effectId);
                    CCObject::RaiseEnterOrExitEvent(0, creatorId, creature->CGameObject_data.Get(),
                                                    AsAbilityArg(abilityId), 0);
                }
            }
            if (scan.object->AsObject()->position.x - maxX > radius)
                return;
        }
    }
}

// FUNCTION: 0x007E5D80
void CCAreaOfEffectObject::ReattachToOwner(CCArea *area, const Math::Vector4f *position)
{
    CClientExoApp *app = g_clientExoApp;
    unsigned int ownerId = attachedToId;
    CCCreature *owner = app->GetCreatureById(ownerId);
    if (!owner || GetArea() != area)
        return;

    if (owner->triggerSet.VectorContains(CGameObject_data.Get()) || !(unsigned char)owner->IsActive() ||
        owner->IsDead())
    {
        owner->triggerSet.RemoveValue(CGameObject_data.Get());
    }

    ExitListedCreatures(0);
    SetPosition(position, false);
    owner->triggerSet.FindOrAppend(CGameObject_data.Get());
    ScanCreatures(0, 0);
}

// FUNCTION: 0x007E5E60
void CCAreaOfEffectObject::GetCreaturesInside(void *outIds)
{
    CCArea *area = this->GetArea();
    if (area != 0)
    {
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> &ids = area->creatures;
        unsigned int count = ids.size();
        if (count > 0)
        {
            do
            {
                CCCreature *c = g_clientExoApp->GetCreatureById(ids[i]);
                if (c != 0)
                {
                    const unsigned int trigger = CGameObject_data.Get();
                    const bool inside = c->IsInsideTriggerOrAOE(trigger);
                    if (inside)
                    {
                        void *value = reinterpret_cast<void *>(c->CGameObject_data.Get());
                        std::vector<void *> *out =
                            static_cast<std::vector<void *> *>(*static_cast<void *volatile *>(&outIds));
                        out->push_back(value);
                    }
                }
                i = i + 1;
                count = ids.size();
            } while (i < count);
        }
    }
}

// FUNCTION: 0x007E5F10
CCAreaOfEffectObject::CCAreaOfEffectObject(unsigned int id)
    : CCObject(0xc, id), stationary(0), heartbeatPending(true), stampedGridCells(0)
{
    int day;
    g_clientExoApp->worldTimer->WorldTime(&day, &id);
    radius = 0.0f;
    shape = 0;
    width = 0.0f;
    length = 0.0f;
    {
        unsigned char *pb = unk480;
        int *pd = unk44C;
        int n = 3;
        do
        {
            *pb = 0;
            pd[3] = 0;
            *pd = 0;
            pd = pd + 1;
            pb = pb + 1;
            n = n - 1;
        } while (n != 0);
    }
    stateBuffer0 = 0;
    unk474 = 0;
    unk478 = 0;
    stateCount = 0;
    unk47C = 0;
    stateBuffer2 = 0;
    scene = 0;
    stateFlags = 0;
    stateAnimIds = 0;
    stateBuffer1 = 0;
    stateAnimator = 0;
    stateAnimatorReady = 0;
    unk498 = 0;
    unk4A8 = -1;
    lastEntered = DAT_00B5940C;
    lastLeft = DAT_00B5940C;
    creatorId = DAT_00B5940C;
    corners = 0;
    durationMs = 0;
    durationType = 3;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
    CCObject::SetVisible(true);
    spellLevel = 0;
    placeAtOwnerPending = 0;
    abilityId = 0;
    effectId = -1;
    this->flags = 0;
}

// FUNCTION: 0x007E60D0
void CCAreaOfEffectObject::SetLocation(CCArea *area, void *rawPosition, int flag)
{
    if (!area)
        return;
    {
        unsigned int id = CGameObject_data.Get();
        if (area->objectIds.VectorContains(id))
            return;
    }
    CCObject::SetLocation(area, rawPosition, flag);
    scene = area->scene;
    Math::Vector4f *newPosition = static_cast<Math::Vector4f *>(rawPosition);
    if (shape == 'R' && corners)
    {
        Quaternion rotation = Quaternion::FromTo(Vector3::UnitY(), reinterpret_cast<const Vector3 *>(&orientation));
        CornerFromLocal(&newPosition->v, &rotation, length * 0.5, width * 0.5, &corners[0].v);
        CornerFromLocal(&newPosition->v, &rotation, length * 0.5, -width * 0.5, &corners[1].v);
        CornerFromLocal(&newPosition->v, &rotation, -length * 0.5, -width * 0.5, &corners[2].v);
        CornerFromLocal(&newPosition->v, &rotation, -length * 0.5, width * 0.5, &corners[3].v);
    }

    if (stationary)
    {
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        Pathfinding::AreaGridMap *grids;
        if (world && (grids = world->areaGrids))
        {
            Pathfinding::Grid **slot =
                reinterpret_cast<Pathfinding::Grid **>(grids->Find(area->CGameObject_data.Get()));
            if (slot && *slot)
            {
                Pathfinding::Grid *grid = *slot;
                int column = grid->ColumnOfPoint(&newPosition->x);
                int row = grid->RowOfPoint(&newPosition->x);
                int range = static_cast<int>(radius + 1.0) + 1;
                for (int c = column - range; c <= column + range; ++c)
                {
                    for (int r = row - range; r <= row + range; ++r)
                    {
                        Math::Vector4f point;
                        if (ContainsPoint(grid->CellPosition(&point.x, r, c, false, 0)))
                        {
                            grid->AddPlaceableCounter(r, c);
                            stampedGridCells.push_back((static_cast<unsigned int>(r) << 16) | c);
                        }
                    }
                }
            }
        }
    }
    if (!area->triggerAndAreaOfEffectIds.VectorContains(CGameObject_data.Get()))
        AppendAreaEffectId(area->triggerAndAreaOfEffectIds, CGameObject_data.Get());
    ScanCreatures(0, 0);
}

// FUNCTION: 0x007E6410
void CCAreaOfEffectObject::RestoreState()
{
    unsigned int key;
    if (this->attachedToId != 0xffffffff)
    {
        CCCreature *obj = g_clientExoApp->GetCreatureById(this->attachedToId);
        if (obj != 0)
        {
            key = CGameObject_data.Get();
            int idx = obj->ownedAreasOfEffect.IndexOf(key);
            if (idx == -1)
            {
                AppendAreaEffectId(obj->ownedAreasOfEffect, key);
            }
            obj->AddAttachedObject(CGameObject_data.Get());
            key = CGameObject_data.Get();
            obj->triggerSet.FindOrAppend(key);
            this->placeAtOwnerPending = 1;
        }
    }
}

// FUNCTION: 0x007E64A0
void CCAreaOfEffectObject::OnPositionChanged(void *pos, int arg)
{
    CCObject::OnPositionChanged(pos, arg);
    if (areaId != -1)
    {
        ScanCreatures(&position, static_cast<const Math::Vector4f *>(pos));
    }
}

// FUNCTION: 0x007E64D0
void CCAreaOfEffectObject::AttachToObject(unsigned int ownerId)
{
    struct
    {
        CGameObject *raw;
        unsigned int key;
    } locals;

    if (attachedToId != DAT_00B5940C)
    {
        CCCreature *oldOwner = LookupCreature(g_clientExoApp->objectArray, attachedToId, locals.raw);
        if (oldOwner)
        {
            locals.key = CGameObject_data.Get();
            oldOwner->ownedAreasOfEffect.RemoveValue(locals.key);
            oldOwner->RemoveAttachedObject(CGameObject_data.Get());
        }
    }

    CCCreature *owner = LookupCreature(g_clientExoApp->objectArray, ownerId, locals.raw);
    if (owner)
    {
        locals.key = CGameObject_data.Get();
        if (owner->ownedAreasOfEffect.IndexOf(locals.key) == -1)
            AppendAreaEffectId(owner->ownedAreasOfEffect, locals.key);
        owner->AddAttachedObject(CGameObject_data.Get());
        if (g_clientExoApp->GetGameMode() == 9)
        {
            locals.key = CGameObject_data.Get();
            owner->triggerSet.FindOrAppend(locals.key);
        }
    }
    attachedToId = ownerId;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
CCAreaOfEffectObject *CCAreaOfEffectObject::AsAreaOfEffectObject()
{
    return this;
}
