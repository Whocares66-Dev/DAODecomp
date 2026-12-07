// The original translation unit of the object 0x00616F50..0x006191A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Math/MathEpsilon.h"
#include "CCCombatData.h"
#include "CCParty.h"
#include "CClientOptions.h"
#include "CreatureAbilities.h"
#include "Gff4/FlatFile.h"
#include "LodManager.h"
#include <algorithm>
#include "AnimBase.h"
#include "CAppearance.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCObject.h"
#include "CCPlaceable.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "Clock.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "GameModeController.h"
#include <math.h>
#pragma intrinsic(sqrt)

static __forceinline float StoreCost(volatile float *out, float value)
{
    *out = value;
    return value;
}

static const float s_updateRate = 3.0f;
static const float s_bandHysteresis = 0.5f;
static const float s_humanRadius = 0.7f;
static const float s_humanHeight = 1.75f;
static const float s_defaultShowDistance = 60.0f;

#include "Math/Vector3f.h"

const int g_modelLodOrder[4][4] = {
    {0, 1, 2, 3},
    {1, 0, 2, 3},
    {2, 1, 0, 3},
    {3, 2, 1, 0},
};

float g_objectShowDistance = s_defaultShowDistance;

extern float g_creatureShowDistance;

// FUNCTION: 0x00AD06E0 `dynamic initializer for 's_sizeDivisor''
static float s_sizeDivisor = sqrtf(s_humanRadius * s_humanRadius + s_humanHeight * s_humanHeight);

// FUNCTION: 0x00AD0700 `dynamic initializer for 'g_lodManager''
// FUNCTION: 0x00AD68A0 `dynamic atexit destructor for 'g_lodManager''
LodManager g_lodManager;

extern "C" unsigned long __stdcall GetTickCount();

// FUNCTION: 0x00616F50
inline ILodRecycler::~ILodRecycler()
{
}

// FUNCTION: 0x00616F80
void LodBand::Reset()
{
    fC = 0.0f;
    objectCount = 0;
}

// FUNCTION: 0x00616F90
LodManager::DistanceEntry::DistanceEntry() : first(~0u), second(0.0f)
{
}

// FUNCTION: 0x00616FA0
LodManager::DistanceEntry::DistanceEntry(unsigned int id, float distance) : first(id), second(distance)
{
}

LodEntry::LodEntry() : id(~0u), count(0), weight(0.0f), cost(0.0f)
{
}

// FUNCTION: 0x00616FE0
bool LodEntry::IsIdSet() const
{
    return id != ~0u;
}

// FUNCTION: 0x00616FF0
void LodManager::SetBandEdge(unsigned int band, float edge, float farEdge)
{
    if (band <= 2)
    {
        bands[band].f0 = edge;
        bands[band].f4 = edge + (double)s_bandHysteresis;
        bands[band].f8 = farEdge;
    }
}

// FUNCTION: 0x00617020
char *LodManager::LevelOrderRow(int row)
{
    if (row == -1)
    {
        row = 0;
    }
    return const_cast<char *>(reinterpret_cast<const char *>(g_modelLodOrder)) + row * 0x10;
}

// FUNCTION: 0x006170B0
bool LodManager::UpdateOrigin()
{
    bool result = false;
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0)
    {
        EC::ChunkManager *chunks = area->chunkManager_658;
        if (chunks != 0)
        {
            origin.v = chunks->streamPoint.v;
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x006170F0
float LodManager::BandDistance(CCObject *obj, bool flag)
{
    float result = 1000.0f;
    unsigned int areaId = obj->areaId;
    CCPlayer *player;
    if (flag ||
        (areaId != ~0u && (player = g_clientExoApp->player) != 0 && player->GetControlledCreatureAreaId() == areaId))
    {
        AnimBase *anim = static_cast<SEffectsHolder *>(obj)->GetAnimation();
        if (anim != 0)
        {
            Math::Vector4f position;
            const Math::Vector4f *actualPosition = static_cast<const Math::Vector4f *>(anim->GetPosition(&position));
            result = Math::Vector4f::Distance(origin, *actualPosition);
            if (!skipDistanceScale)
            {
                result = distanceScale * result;
            }
            CCCreature *creature = obj->GetCreature();
            if (creature != 0)
            {
                CAppearance *appearance = creature->appearance;
                float size = 0.0f;
                if (appearance != 0)
                {
                    size = appearance->sizeExtent;
                }
                if (appearance != 0 && size > Math::EPSILON)
                {
                    size = size / s_sizeDivisor;
                    if (size < 0.7f)
                    {
                        result = result * 1.5;
                    }
                    else if (size > 2.0f)
                    {
                        result = result * 0.5;
                    }
                }
                int dead = creature->IsDead();
                if (dead && !creature->IsActivePartyMember())
                {
                    result = result * 1.2000000476837158;
                }
            }
            CCPlaceable *placeable = obj->AsPlaceable();
            if (placeable != 0 && placeable->baseType == 1)
            {
                result = result * 0.5;
            }
        }
    }
    return result;
}

// FUNCTION: 0x006173C0
int LodManager::BandOfObject(CCObject *obj, bool flag)
{
    int band = 3;
    if (enabled)
    {
        UpdateOrigin();
        float distance = BandDistance(obj, flag);
        for (int i = 0; i < 3; ++i)
        {
            if (distance < bands[i].f0)
            {
                band = i;
                break;
            }
        }
    }
    else
    {
        band = 0;
    }
    return band;
}

// FUNCTION: 0x00617B30 ECBase::ECDynArray<LodManager::DistanceEntry>::RemoveRange

// FUNCTION: 0x006182F0
void LodBand::RemoveObject(unsigned int id, unsigned char notify)
{
    double t = f10;
    f10 = (float)(t - (double)entries.FindValue(id).cost);
    entries.entries.erase(id);
    if (notify != 0)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(id);
        if (obj != 0)
        {
            AnimBase *t2 = static_cast<SEffectsHolder *>(obj)->GetAnimation();
            if (t2 != 0)
            {
                t2->ReleaseModelLod(lodLevel);
            }
        }
    }
}

// FUNCTION: 0x00618370
void LodBand::EvictOverBudget()
{
    LodBand *self = this;
    float diff = self->f8 - self->fC;
    double d = diff;
    while (self->f10 > d)
    {
        if (!(self->f10 > 0.0f))
            return;
        LodEntry best;
        best.weight = -1.0f;
        struct
        {
            LodMap::const_iterator it;
            bool valid;
        } it;
        const LodMap *map = &self->entries.entries;
        if (map->size() != 0)
        {
            bool valid = true;
            it.it = map->begin();
            it.valid = valid;
            do
            {
                bool c = it.valid;
                const LodEntry *entry;
                if (c)
                    entry = &it.it->second;
                else
                    entry = &self->entries.defaultValue;
                LodEntry cur = *entry;
                if (cur.weight > best.weight)
                    best = *entry;
                if (!c)
                    goto done;
                ++it.it;
                if (it.it == map->end())
                    goto exhausted;
            } while (it.valid);
            goto done;
        }
    exhausted:
        it.valid = false;
    done:
        if (best.IsIdSet())
            self->RemoveObject(best.id, 1);
    }
}

// FUNCTION: 0x006184E0
void LodManager::PutInBand(DistanceEntry *entry, int band, CCObject *obj)
{
    int entryId = entry->first;
    if (entryId == -1)
    {
        return;
    }
    float *totalCost = &bands[band].fC;
    do
    {
        if (obj == 0)
        {
            return;
        }
        if (obj->CGameObject_data.Get() != entryId)
        {
            return;
        }
        float previousCost = *totalCost;
        float sum;
        *totalCost = StoreCost(&sum, obj->lodCost + *totalCost);
        if (band == 3)
        {
            goto placed;
        }
        if (totalCost[1] + (volatile float &)sum > totalCost[-1])
        {
            reinterpret_cast<LodBand *>(reinterpret_cast<char *>(totalCost) - offsetof(LodBand, fC))->EvictOverBudget();
        }
        if (*totalCost <= totalCost[-1])
        {
            goto placed;
        }
        *totalCost = previousCost;
        band++;
        totalCost += sizeof(LodBand) / sizeof(float);
        entryId = entry->first;
    } while (entryId != -1);
    return;
placed:
    obj->SetModelLodLevel(band);
    obj->UpdateModelLoads();
    if (!updatePending)
    {
        AnimBase *a = static_cast<SEffectsHolder *>(obj)->GetAnimation();
        if (a != 0 && a->HasAnyLodSlot())
        {
            updatePending = true;
        }
    }
    unsigned int objectId = obj->CGameObject_data.Get();
    if (!g_clientExoApp->IsObjectInDialogOrCutscene(objectId))
    {
        bool visible;
        CCCreature *creature = obj->GetCreature();
        if (creature != 0)
        {
            if (entry->second < g_creatureShowDistance)
            {
                visible = true;
            }
            else
            {
                visible = false;
                if (entry->second < (double)s_defaultShowDistance &&
                    (creature = obj->GetCreature(), creature->combatData != 0) && g_clientExoApp->GetParty() != 0)
                {
                    creature = obj->GetCreature();
                    objectId = creature->combatData->attackTargetId;
                    visible = g_clientExoApp->GetParty()->IsInParty(objectId) != 0;
                }
            }
        }
        else
        {
            visible = entry->second < g_objectShowDistance;
        }
        obj->SetVisible(visible);
    }
    ++bands[band].objectCount;
}

// FUNCTION: 0x006186E0
void LodManager::ReleaseObject(unsigned int level, unsigned int id)
{
    LodEntry &e = bands[level].entries.FindValue(id);
    if (e.IsIdSet() && (int)--e.count <= 0)
    {
        bands[level].RemoveObject(id, 0);
    }
}

// Defined after its caller above: the caller sees only the declaration, as the exe's did.
// FUNCTION: 0x00618740
template <> __declspec(noinline) Map<unsigned int, LodEntry>::Map(LodEntry value)
{
    defaultValue = value;
}

// FUNCTION: 0x00618790 ECBase::ECDynArray<LodManager::DistanceEntry>::ECDynArray
template ECBase::ECDynArray<LodManager::DistanceEntry>::ECDynArray(unsigned int);

// FUNCTION: 0x00618800 ECBase::ECDynArray<LodManager::DistanceEntry>::Clear

// FUNCTION: 0x006188F0
LodBand::LodBand() : f0(0.0f), f4(0.0f), f8(0.0f), fC(0.0f), objectCount(0), lodLevel(-1), entries(LodEntry())
{
}

// FUNCTION: 0x00618950
void LodBand::Add(const void *entry)
{
    const LodEntry *e = (const LodEntry *)entry;
    entries.entries.insert(LodMap::value_type(e->id, *e));
    f10 = e->cost + f10;
    EvictOverBudget();
}

// FUNCTION: 0x006189C0
LodBand::~LodBand()
{
}

// FUNCTION: 0x00618A00
LodManager::~LodManager()
{
}

// FUNCTION: 0x00618A90
void LodManager::UpdateObjectBand(unsigned int id)
{
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        float dist = BandDistance(obj, false);
        int band = obj->lodClass;
        DistanceEntry buf(id, dist);
        if (dist > bands[2].f4)
        {
            PutInBand(&buf, 3, obj);
            return;
        }
        if (band == 0)
        {
            if (g_clientExoApp->GetGameModeController()->GetGameMode() == 0)
            {
                PutInBand(&buf, 0, obj);
                return;
            }
        }
        lists[band].push_back(buf);
    }
}

// FUNCTION: 0x00618B60
void LodManager::BandOfDistance(DistanceEntry *entry)
{
    CCObject *obj = g_clientExoApp->GetObjectById(entry->first);
    if (obj != 0)
    {
        int band = 3;
        int i = 0;
        float *upperEdge = &bands[0].f4;
        for (; i < 3; ++i)
        {
            LodBand *currentBand =
                reinterpret_cast<LodBand *>(reinterpret_cast<char *>(upperEdge) - offsetof(LodBand, f4));
            if (!(entry->second < currentBand->f0))
            {
                if (entry->second < *upperEdge)
                {
                    band = static_cast<SEffectsHolder *>(obj)->GetModelLodLevel();
                    if (band != i && band != i + 1)
                    {
                        band = i;
                    }
                    break;
                }
            }
            else
            {
                band = i;
                break;
            }
            upperEdge = &(currentBand + 1)->f4;
        }
        PutInBand(entry, band, obj);
    }
}

// FUNCTION: 0x00618BF0
bool LodManager::AcquireObject(unsigned int level, unsigned int id)
{
    bool result = false;
    unsigned int id_00 = id;
    if (level <= 2 && id_00 != 0xffffffff)
    {
        {
            LodBand *band = (LodBand *)((char *)this + 0x5c + (level * 16 - level) * 4);
            CCObject *obj = g_clientExoApp->GetObjectById(id_00);
            if (obj != 0 && obj->lodClass < 2)
            {
                LodEntry *e = &band->entries.FindValue(id);
                if (!e->IsIdSet())
                {
                    LodEntry buf;
                    buf.cost = obj->lodCost;
                    buf.id = id_00;
                    buf.count = 1;
                    band->Add(&buf);
                    result = true;
                }
                else
                {
                    e->count = e->count + 1;
                    result = true;
                }
            }
            else
            {
                band->RemoveObject(id_00, 1);
            }
        }
    }
    return result;
}

struct LodLess
{
    bool operator()(const LodManager::DistanceEntry &a, const LodManager::DistanceEntry &b) const
    {
        return a.second < b.second;
    }
};

// FUNCTION: 0x00618CC0
LodManager::LodManager()
    : origin(0.0f, 0.0f, 0.0f), distanceScale(1.0f), bandPassTimer(0.0f), enabled(true), skipDistanceScale(false),
      tail(0)
{
    updatePending = false;
    field160 = 0;
    bands[0].lodLevel = 0;
    bands[1].lodLevel = 1;
    bands[2].lodLevel = 2;
    bands[3].lodLevel = 3;
}

// FUNCTION: 0x00618DC0
void LodManager::RebuildBands()
{
    for (int b = 0; b < 4; ++b)
    {
        LodBand &band = bands[b];
        band.Reset();
        Map<unsigned int, LodEntry>::Iterator it;
        if (band.entries.entries.size() == 0)
        {
            it.valid = false;
        }
        else
        {
            it.it = band.entries.entries.begin();
            it.valid = true;
        }
        while (it.valid)
        {
            LodEntry &entry = const_cast<LodEntry &>(band.entries.Value(it));
            band.entries.Next(it);
            CCObject *obj = g_clientExoApp->GetObjectById(entry.id);
            if (obj != 0)
                entry.weight = BandDistance(obj, false);
            else
                band.RemoveObject(entry.id, 0);
        }
    }
    for (int i = 0; i < 3; ++i)
        lists[i].Clear(false);
    unsigned int count = tail.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
        UpdateObjectBand(tail[i]);
    for (int i = 0; i < 3; ++i)
        std::sort(lists[i].begin(), lists[i].end(), LodLess());
}

// FUNCTION: 0x00618F80
void LodManager::ClassifyDistancesTimed()
{
    unsigned long startTick = GetTickCount();
    bool timedOut = false;
    int band = 0;
    do
    {
        if (timedOut)
        {
            return;
        }
        unsigned int count = 0;
        unsigned int listSize = lists[band].Count();
        if (listSize != 0)
        {
            do
            {
                if (timedOut)
                {
                    break;
                }
                ECBase::ECDynArray<DistanceEntry> *list = &lists[band];
                DistanceEntry *entry;
                if (count < list->InlineSize())
                {
                    entry = &list->CheckedAt(count);
                }
                else
                {
                    entry = &ECBase::ECDynArray<DistanceEntry>::s_default;
                }
                BandOfDistance(entry);
                count = count + 1;
                if (field160 != 0)
                {
                    unsigned long now = GetTickCount();
                    timedOut = now - startTick > field160;
                }
            } while (count < listSize);
            if (count > 0)
            {
                lists[band].RemoveRange(0, count);
            }
        }
        band = band + 1;
    } while (band < 3);
}

// FUNCTION: 0x00619060
void LodManager::Update(float deltaTime)
{
    updatePending = 0;
    deltaTime = bandPassTimer - deltaTime;
    bandPassTimer = deltaTime;
    if (deltaTime < 0.0f)
    {
        bandPassTimer = 1.0f / s_updateRate;
        if (enabled && UpdateOrigin())
        {
            RebuildBands();
        }
        ClassifyDistancesTimed();
        return;
    }
    ClassifyDistancesTimed();
    unsigned __int64 start = Clock::Microseconds();
    unsigned int count = tail.InlineSize();
    unsigned int i = 0;
    while (i < count)
    {
        unsigned int *id;
        if (i < tail.InlineSize())
        {
            id = tail.RawFirst() + i;
        }
        else
        {
            id = &ECBase::ECDynArray<unsigned int>::s_default;
        }
        CCObject *obj = g_clientExoApp->GetObjectById(*id);
        if (obj != 0)
        {
            obj->UpdateModelLoads();
            if (!updatePending)
            {
                AnimBase *anim = static_cast<SEffectsHolder *>(obj)->GetAnimation();
                if (anim != 0 && anim->HasAnyLodSlot())
                {
                    updatePending = 1;
                }
            }
        }
        unsigned __int64 now = Clock::Microseconds();
        if (now - start > 10000)
        {
            updatePending = 1;
            return;
        }
        ++i;
    }
}

// FUNCTION: 0x00AD0720 `dynamic initializer for 'ECBase::ECDynArray<LodManager::DistanceEntry>::s_default''
