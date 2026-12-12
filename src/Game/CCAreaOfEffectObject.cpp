// The original translation unit of the object 0x007E45E0..0x007E6630 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CRules.h"
#include "CCParty.h"
#include "CCAreaOfEffectObject.h"
#include "StateAnimator.h"
#include "AIMaster.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CScriptEvent.h"
#include "CResGFF.h"
#include "Clock.h"
#include "EC/WorldTimer.h"
#include "ECMemory/ECMemory.h"
#include "Pathfinding/World.h"
#include "ObjectTimer.h"
#include "Geometry.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "SaveSchema.h"

extern const int DAT_00B5940C;
extern const bool DAT_00B59409;
extern CRules *g_rules;

// Object-ID lists use the pointer-element push_back (0x006F1340), also seen in
// CCTrigger::SetLocation. Packed grid cells use the unsigned overload (0x0049D170).
static inline void AppendAreaEffectId(ECBase::ECDynArray<unsigned int> &ids, const unsigned int &id)
{
    reinterpret_cast<std::vector<void *> *>(&ids)->push_back(reinterpret_cast<void *const &>(id));
}

static inline void SetAreaEffectTag(CCAreaOfEffectObject &object, const ECBase::ECString &tag)
{
    object.SetTag(const_cast<ECBase::ECString *>(&tag));
}

static inline CCCreature *LookupCreature(CGameObjectArray *objects, unsigned int id, CGameObject *&raw)
{
    if (objects->GetGameObject(id, &raw) == DAT_00B59409 && raw)
        return raw->GetCreature();
    return 0;
}

static inline const Vector3 &AsVector3(const Math::Vector4f &v)
{
    return *reinterpret_cast<const Vector3 *>(&v);
}

static inline void *AsAbilityArg(int abilityId)
{
    return reinterpret_cast<void *>(abilityId);
}

static inline Math::Vector4f Difference(const __m128 &a, const __m128 &b)
{
    Math::Vector4f result;
    result.v = _mm_sub_ps(a, b);
    return result;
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
        delete stateAnimator;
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
void CCAreaOfEffectObject::CornerFromLocal(const __m128 *base, const Quaternion *q, float x, float y, __m128 *out)
{
    __declspec(align(16)) Vector3 v(x, y, 0.0f);
    Math::Vector4f r;
    *out = _mm_add_ps(*base, Quaternion::RotateVector(&r, q, &v)->v);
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
    const __m128 pt = _mm_load_ps(point);
    Math::Vector4f d = Difference(pt, this->position.v);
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
            Vector3f *c = this->corners;
            if (c != 0)
            {
                float zero = 0.0f;
                for (int i = 0; i < 4; ++i)
                {
                    int j = (i == 3) ? 0 : i + 1;
                    Math::Vector4f p = Difference(pt, c[i].simd);
                    Math::Vector4f edge = Difference(this->corners[j].simd, this->corners[i].simd);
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
    this->shape = shape;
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
        this->corners = new Vector3f[4];
        break;
    case 'S':
        this->radius = a;
        return;
    }
}

// FUNCTION: 0x007E4A30
void CCAreaOfEffectObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void *otherObject,
                                                 unsigned char runNow)
{
    a = this->creatorId;
    otherObject = AsAbilityArg(abilityId);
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
        unsigned int creator = (creatorId);
        ev->creator = creator;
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

// FUNCTION: 0x007E4C70
void CCAreaOfEffectObject::SaveToStruct(Gff4::BlockRef *saveStruct)
{
    CCObject::SaveToStruct(saveStruct);
    saveStruct->SetInt32(Gff4::FieldId::SavegameAOEID, areaEffectId);
    saveStruct->SetUInt8(Gff4::FieldId::SavegameAOEShape, shape);
    saveStruct->SetFloat(Gff4::FieldId::SavegameAOERadius, radius);
    saveStruct->SetFloat(Gff4::FieldId::SavegameAOEWidth, width);
    saveStruct->SetFloat(Gff4::FieldId::SavegameAOELength, length);
    saveStruct->SetInt32(Gff4::FieldId::SavegameAOECreator, creatorId);
    saveStruct->SetUInt32(Gff4::FieldId::SavegameAOEDuration, durationMs);
    saveStruct->SetUInt8(Gff4::FieldId::SavegameAOEDurationType, durationType);
    saveStruct->SetUInt8(Gff4::FieldId::SavegameAOELinked, placeAtOwnerPending);
    saveStruct->SetInt32(Gff4::FieldId::SavegameAOEAbilityID, abilityId);
    saveStruct->SetInt32(Gff4::FieldId::SavegameAOEFlags, flags);
    if (saveStruct->HasField(Gff4::FieldId::SavegameAOEStationary))
    {
        saveStruct->SetUInt8(Gff4::FieldId::SavegameAOEStationary, stationary);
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
int CCAreaOfEffectObject::ReadFields(CResGFF *gff3Struct, unsigned int *resGff, Gff4::BlockRef *gff4Struct)
{
    int result = 0;
    unsigned char byteValue;
    bool loadedLegacyFields = false;

    if (gff3Struct != 0)
    {
        CCObject::ReadFields(gff3Struct, resGff, 2);
        int loadedId = gff3Struct->ReadFieldINT(resGff, "AreaEffectId", &result, 0);
        this->areaEffectId = loadedId;
        this->SetAreaEffectId(loadedId);
        loadedLegacyFields = true;
        byteValue = gff3Struct->ReadFieldBYTE(resGff, "Shape", &result, 0);
        this->spellLevel = gff3Struct->ReadFieldINT(resGff, "SpellLeve", &result, 0);
        if (byteValue == 'S')
        {
            float shapeRadius = gff3Struct->ReadFieldFLOAT(resGff, "Radius", &result, 0.0f);
            this->SetShape('S', shapeRadius, 0.0f);
        }
        else if (byteValue == 'R')
        {
            float shapeLength = gff3Struct->ReadFieldFLOAT(resGff, "Length", &result, 0.0f);
            float shapeWidth = gff3Struct->ReadFieldFLOAT(resGff, "Width", &result, 0.0f);
            this->SetShape('R', shapeWidth, shapeLength);
        }
        this->attachedToId = gff3Struct->ReadFieldDWORD(resGff, "LinkedToObject", &result, 0);
        this->creatorId = gff3Struct->ReadFieldDWORD(resGff, "CreatorId", &result, 0);
        this->lastEntered = gff3Struct->ReadFieldDWORD(resGff, "LastEntered", &result, 0);
        this->lastLeft = gff3Struct->ReadFieldDWORD(resGff, "LastLeft", &result, 0);
        this->durationMs = gff3Struct->ReadFieldDWORD(resGff, "Duration", &result, 0);
        this->durationType = gff3Struct->ReadFieldBYTE(resGff, "DurationType", &result, 0);
    }
    if (gff4Struct->block != 0)
    {
        result = CCObject::LoadFromStruct(gff4Struct);
        this->areaEffectId = gff4Struct->GetRawDword(Gff4::FieldId::SavegameAOEID,
                                                     reinterpret_cast<const unsigned int &>(this->areaEffectId));
        byteValue = this->shape;
        this->shape = gff4Struct->GetUInt8(Gff4::FieldId::SavegameAOEShape, byteValue);
        this->radius = gff4Struct->GetFloat(Gff4::FieldId::SavegameAOERadius, this->radius);
        this->width = gff4Struct->GetFloat(Gff4::FieldId::SavegameAOEWidth, this->width);
        this->length = gff4Struct->GetFloat(Gff4::FieldId::SavegameAOELength, this->length);
        unsigned int defaultCreator = this->creatorId;
        this->creatorId = gff4Struct->GetRawDword(Gff4::FieldId::SavegameAOECreator, defaultCreator);
        unsigned int duration = this->durationMs;
        this->durationMs = gff4Struct->GetRawDword(Gff4::FieldId::SavegameAOEDuration, duration);
        this->durationType = gff4Struct->GetUInt8(Gff4::FieldId::SavegameAOEDurationType, this->durationType);
        byteValue = (unsigned char)this->placeAtOwnerPending;
        this->placeAtOwnerPending = gff4Struct->GetUInt8(Gff4::FieldId::SavegameAOELinked, byteValue);
        const unsigned int &ability = reinterpret_cast<const unsigned int &>(abilityId);
        abilityId = gff4Struct->GetRawDword(Gff4::FieldId::SavegameAOEAbilityID, ability);
        // GOG passes the ability ID as the default for flags (lea ebx, [esi+0x4d4] at 0x007E5364).
        this->flags = gff4Struct->GetRawDword(Gff4::FieldId::SavegameAOEFlags, ability);
        if (gff4Struct->HasField(Gff4::FieldId::SavegameAOEStationary))
        {
            byteValue = (unsigned char)this->stationary;
            this->stationary = gff4Struct->GetUInt8(Gff4::FieldId::SavegameAOEStationary, byteValue);
        }
        switch (this->shape)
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
    if (!loadedLegacyFields && table != 0)
    {
        this->vf68();
        ECBase::ECString tagName;
        table->GetStringByRowId(this->areaEffectId, 0xb49ca166, &tagName);
        SetAreaEffectTag(*this, tagName.ToIdentifier());
        int objectId = CGameObject_data.Get();
        g_clientExoApp->GetModule()->SetNamedSlot(&tagText, objectId);
        ECBase::ECString text;
        ECBase::ECString::Format(&text, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
        this->vf70(text.c_str());
        this->vf64();
    }
    return result;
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
                Pathfinding::AreaGridEntry *entry = grids->Find(area->CGameObject_data.Get());
                Pathfinding::Grid *grid = entry != 0 ? entry->grid : 0;
                if (grid != 0)
                {
                    ECBase::ECDynArray<unsigned int> *cells = &this->stampedGridCells;
                    for (;;)
                    {
                        if (!cells->InlineSize())
                            break;
                        unsigned int v = cells->Back();
                        if (cells->InlineSize())
                        {
                            cells->RawLastRef() = cells->RawLast() - 1;
                        }
                        grid->RemovePlaceableCounter((int)v >> 16, v & 0xffff);
                    }
                    this->areaId = (unsigned int)-1;
                    return;
                }
            }
        }
        this->areaId = (unsigned int)-1;
        return;
    }
    this->areaId = (unsigned int)-1;
}

// FUNCTION: 0x007E5770
CCAreaOfEffectObject::~CCAreaOfEffectObject()
{
    CGameObject *obj;
    this->FreeStateBuffers();
    if (this->attachedToId != DAT_00B5940C)
    {
        CGameObjectArray *objects = g_clientExoApp->objectArray;
        if (objects->GetGameObject(this->attachedToId, &obj) == DAT_00B59409)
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

    for (unsigned int i = start; i < list->size(); ++i)
    {
        if (objects->GetGameObject((*list)[i], &scan.object) == DAT_00B59409 && scan.object->AsObject() &&
            (unsigned char)scan.object->AsObject()->IsActive() && !scan.object->AsObject()->ForScript_IsDead())
        {
            if (scan.object->typeId == 6)
            {
                CCCreature *creature = scan.object->GetCreature();
                scan.present = CGameObject_data.Get();
                scan.present = creature->triggerSet.VectorContains(scan.present);

                bool inside = false;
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
                        currentOffset.v = _mm_sub_ps(creature->position.v, from->v);
                        inside = Vector3::Magnitude(AsVector3(currentOffset)) <= radius;
                    }
                    else
                    {
                        stationaryOffset.v = _mm_sub_ps(creature->position.v, destination.v);
                        if (Vector3::Magnitude(AsVector3(stationaryOffset)) <= radius)
                            inside = true;
                    }
                }
                else if (ContainsPoint(&creature->position.x) == 1)
                {
                    inside = true;
                }

                if (inside)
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
void CCAreaOfEffectObject::GetCreaturesInside(ECBase::ECDynArray<unsigned int> *outIds)
{
    CCArea *area = this->GetArea();
    if (area != 0)
    {
        ECBase::ECDynArray<unsigned int> &ids = area->creatures;
        for (unsigned int i = 0; i < ids.size(); ++i)
        {
            CCCreature *c = g_clientExoApp->GetCreatureById(ids[i]);
            if (c != 0)
            {
                const unsigned int trigger = CGameObject_data.Get();
                const bool inside = c->IsInsideTriggerOrAOE(trigger);
                if (inside)
                {
                    AppendAreaEffectId(*outIds, c->CGameObject_data.Get());
                }
            }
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
void CCAreaOfEffectObject::SetLocation(CCArea *area, const Math::Vector4f *rawPosition, int flag)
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
    const Math::Vector4f *newPosition = rawPosition;
    if (shape == 'R' && corners)
    {
        Quaternion rotation = Quaternion::FromTo(Vector3::UnitY(), &AsVector3(orientation));
        CornerFromLocal(&newPosition->v, &rotation, length * 0.5, width * 0.5, &corners[0].simd);
        CornerFromLocal(&newPosition->v, &rotation, length * 0.5, -width * 0.5, &corners[1].simd);
        CornerFromLocal(&newPosition->v, &rotation, -length * 0.5, -width * 0.5, &corners[2].simd);
        CornerFromLocal(&newPosition->v, &rotation, -length * 0.5, width * 0.5, &corners[3].simd);
    }

    if (stationary)
    {
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        Pathfinding::AreaGridMap *grids;
        if (world && (grids = world->areaGrids))
        {
            Pathfinding::AreaGridEntry *entry = grids->Find(area->CGameObject_data.Get());
            if (entry && entry->grid)
            {
                Pathfinding::Grid *grid = entry->grid;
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
void CCAreaOfEffectObject::OnPositionChanged(const Math::Vector4f *pos, int arg)
{
    CCObject::OnPositionChanged(pos, arg);
    if (areaId != -1)
    {
        ScanCreatures(&position, pos);
    }
}

// FUNCTION: 0x007E64D0
void CCAreaOfEffectObject::AttachToObject(unsigned int ownerId)
{
    CGameObject *raw;

    if (attachedToId != DAT_00B5940C)
    {
        CCCreature *oldOwner = LookupCreature(g_clientExoApp->objectArray, attachedToId, raw);
        if (oldOwner)
        {
            oldOwner->ownedAreasOfEffect.RemoveValue(CGameObject_data.Get());
            oldOwner->RemoveAttachedObject(CGameObject_data.Get());
        }
    }

    CCCreature *owner = LookupCreature(g_clientExoApp->objectArray, ownerId, raw);
    if (owner)
    {
        unsigned int key = CGameObject_data.Get();
        if (owner->ownedAreasOfEffect.IndexOf(key) == -1)
            AppendAreaEffectId(owner->ownedAreasOfEffect, key);
        owner->AddAttachedObject(CGameObject_data.Get());
        if (g_clientExoApp->GetGameMode() == 9)
        {
            owner->triggerSet.FindOrAppend(CGameObject_data.Get());
        }
    }
    attachedToId = ownerId;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
CCAreaOfEffectObject *CCAreaOfEffectObject::AsAreaOfEffectObject()
{
    return this;
}

// FUNCTION: 0x007E6630
unsigned int __cdecl SaveSchema::MakeAOE1Template(Gff4::RootedFile *schema)
{
    Gff4::Template tmpl(0x31454f41);
    CCObject::SaveSchema_IdTagPosition(&tmpl, schema);
    CCObject::SaveSchema_Orientation(&tmpl, schema);
    AddObjectEventScriptField(&tmpl, schema);
    AddField(tmpl, Gff4::FieldId::SavegameAOEID, 5);
    AddField(tmpl, Gff4::FieldId::SavegameAOEShape, 0);
    AddField(tmpl, Gff4::FieldId::SavegameAOERadius, 8);
    AddField(tmpl, Gff4::FieldId::SavegameAOEWidth, 8);
    AddField(tmpl, Gff4::FieldId::SavegameAOELength, 8);
    AddField(tmpl, Gff4::FieldId::SavegameAOECreator, 5);
    AddField(tmpl, Gff4::FieldId::SavegameAOEDuration, 4);
    AddField(tmpl, Gff4::FieldId::SavegameAOEDurationType, 0);
    AddField(tmpl, Gff4::FieldId::SavegameAOELinked, 0);
    AddField(tmpl, Gff4::FieldId::SavegameAOEAbilityID, 5);
    AddField(tmpl, Gff4::FieldId::SavegameAOEFlags, 5);
    AddField(tmpl, Gff4::FieldId::SavegameAOEStationary, 0);
    return schema->AddTemplate(&tmpl);
}
