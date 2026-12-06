// The original translation unit of the object 0x005CA610..0x005CB850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include <limits>
#include "CRules.h"
#include "GdaTables.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "C2DASource.h"
#include "ECBase/ECString.h"
#include "IdMap.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECDynArray.h"
#include "StringMap.h"
#include "Gff4/FlatFile.h"

typedef ECBase::ECDynArray<unsigned int> AreaIdList;
typedef StringMap<AreaIdList *, ECBase::ECString> PoolStringMap;
typedef PoolStringMap::Map::_Mybase PoolHash;
typedef PoolHash::_Myvec PoolHashBuckets;
template __declspec(noinline) void PoolHashBuckets::_Construct_n(size_type, const value_type &);
typedef stdext::_Hmap_traits<ECBase::ECString, AreaIdList *, PoolHash::key_compare, PoolHash::allocator_type, false>
    PoolHashTraits;
template <> __forceinline PoolHashTraits::_Hmap_traits(const key_compare &)
{
}
typedef StringMap<int, ECBase::ECString>::Map::_Mybase AnimIdHash;
typedef stdext::_Hmap_traits<ECBase::ECString, int, AnimIdHash::key_compare, AnimIdHash::allocator_type, false>
    AnimIdHashTraits;
template <> __forceinline AnimIdHashTraits::_Hmap_traits(const key_compare &) : comp()
{
}

extern CRules *g_rules;

unsigned char g_animNamesLoaded;

extern const float DAT_00c32758 = std::numeric_limits<float>::infinity();
extern const double DAT_00c32708 = std::numeric_limits<double>::infinity();

extern ECBase::ECString g_emptyString;

typedef IdMap<ECBase::ECString>::Map AnimNameMap;

namespace GdaTables
{
// FUNCTION: 0x00AD0120 GdaTables::`dynamic initializer for 's_animNameById''
// FUNCTION: 0x00AD6320 GdaTables::`dynamic atexit destructor for 's_animNameById''
IdMap<ECBase::ECString> s_animNameById;

// FUNCTION: 0x00AD0150 GdaTables::`dynamic initializer for 's_animIdByName''
StringMap<int, ECBase::ECString> s_animIdByName;

} // namespace GdaTables

// From src/Resources/0x005CA610_GdaTables_AnimTypeHasFlag.cpp
// FUNCTION: 0x005CA610
bool GdaTables::AnimTypeHasFlag(unsigned int animId, unsigned int mask)
{
    unsigned int row = animId;
    if (animId > 0 && g_rules != 0)
    {
        animId = 0;
        bool ok = g_rules->GetInt(0, row, 0x12a02374, (int *)&animId);
        if (ok == 1)
        {
            return (animId & mask) != 0;
        }
    }
    return false;
}

// From src/Resources/0x005CA660_GdaTables_GetAnimDisableLookAt.cpp
// FUNCTION: 0x005CA660
unsigned char GdaTables::GetAnimDisableLookAt(unsigned int animId)
{
    unsigned char flag = 0;
    if (animId > 0 && g_rules != 0)
    {
        C2DASource *t = g_rules->gdaStore->FindTable(0);
        if (t != 0)
        {
            t->GetBoolByRowId(animId, 0x7ef3cc0, &flag);
        }
    }
    return flag;
}

// From src/Resources/0x005CA6B0_GdaTables_GetAnimTransitionTo.cpp
// FUNCTION: 0x005CA6B0
int GdaTables::GetAnimTransitionTo(unsigned int animId)
{
    int local;
    if (g_rules != 0)
    {
        bool ok = g_rules->GetInt(0, animId, 0xffc372e7, &local);
        if (ok == 1)
        {
            return local;
        }
    }
    return 0;
}

// From src/Resources/0x005CA6E0_GdaTables_GetAnimReplacement.cpp
// FUNCTION: 0x005CA6E0
int GdaTables::GetAnimReplacement(int animId)
{
    int local;
    bool ok = g_rules->GetInt(0, animId, 0xc47761f2, &local);
    unsigned char b = (unsigned char)ok;
    return (b == 1 ? local : 0);
}

// From src/Resources/0x005CA710_GdaTables_GetAnimState.cpp
// FUNCTION: 0x005CA710
int GdaTables::GetAnimState(int animId)
{
    int local;
    bool ok = g_rules->GetInt(0, animId, 0xe991bd51, &local);
    unsigned char b = (unsigned char)ok;
    if (b == 1)
    {
        return local;
    }
    return -1;
}

// From src/Resources/0x005CA740_GdaTables_GetDeathAnimation.cpp
// FUNCTION: 0x005CA740
int __cdecl GdaTables::GetDeathAnimation(unsigned int row, int unsync, int castColumn)
{
    int result = 0;
    if (g_rules == 0)
    {
        return 0;
    }
    GdaStore *store = g_rules->gdaStore;
    C2DASource *t = store->FindTable(((char)unsync != 0) + 0x66);
    if (t != 0)
    {
        unsigned int mask = ((unsigned char)castColumn != 0) ? 0xffffffffu : 0u;
        t->GetIntByRowId(row, (mask & 0xd0fe5e09) + 0x2855abec, &result);
    }
    if (result == 0)
    {
        result = 0xfa;
    }
    return result;
}

// From src/Resources/0x005CA7B0_GdaTables_GetSyncPlacement.cpp
// FUNCTION: 0x005CA7B0
bool __cdecl GdaTables::GetSyncPlacement(int table, int row, float *percentage, float *angleAttack, float *angleTarget,
                                         float *distance)
{
    bool ok = false;
    float v;
    CRules *rules = g_rules;
    GdaStore *store = rules->gdaStore;
    C2DASource *t = store->FindTable(table);
    if (t != 0)
    {
        ok = t->GetFloatByRowId(row, 0x414a699c, &v);
        if (ok)
        {
            if (v > 0.0f)
            {
                *percentage = v;
                t->GetFloatByRowId(row, 0x92321b14, angleAttack);
                t->GetFloatByRowId(row, 0x85ffd766, angleTarget);
                t->GetFloatByRowId(row, 0x909085da, distance);
            }
            else
            {
                ok = false;
            }
        }
        else
        {
            ok = false;
        }
    }
    return ok;
}

// From src/Resources/0x005CA860_GdaTables_ComputeSyncPlacement.cpp
// FUNCTION: 0x005CA860
bool __cdecl GdaTables::ComputeSyncPlacement(int table, int row, float *partnerPos, float *partnerOrient, float *outPos,
                                             float *outFacing)
{
    float *facing = outFacing;
    struct
    {
        float distance, angleTarget, angleAttack;
    } values;

    bool ok;
    {
        float percentage;
        ok = GdaTables::GetSyncPlacement(table, row, &percentage, &values.angleAttack, &values.angleTarget,
                                         &values.distance);
    }
    if (ok)
    {
        __declspec(align(16)) float off[4];
        __declspec(align(16)) float rv[4];

        __declspec(align(16)) Quaternion q = Quaternion::FromYawPitchRoll(-values.angleTarget, 0.0f, 0.0f);
        Quaternion::RotateVector((Vector3 *)rv, &q, (Vector3 *)partnerOrient);
        off[0] = values.distance * rv[0];
        off[1] = rv[1] * values.distance;
        off[2] = rv[2] * values.distance;
        *(__m128 *)outPos = _mm_add_ps(*(__m128 *)partnerPos, *(__m128 *)off);
        __declspec(align(16)) float res[4];
        *(__m128 *)facing = *(__m128 *)Quaternion::RotateVector(
            (Vector3 *)res, &(Quaternion::FromYawPitchRoll((float)(180.0 - values.angleAttack), 0.0f, 0.0f)),
            (Vector3 *)partnerOrient);
    }
    return ok;
}

// FUNCTION: 0x005CAA60
template <> bool IdMap<ECBase::ECString, int>::Contains(const int &id)
{
    return !map.empty() && map.find(id) != map.end();
}

static __forceinline int HasAnimNameKey(int key)
{
    AnimNameMap &names = GdaTables::s_animNameById.map;
    if (!names.empty())
    {
        AnimNameMap::iterator end = names.end();
        AnimNameMap::iterator found = names.find(key);
        if (found != end)
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x005CAAF0
unsigned char GdaTables::HasAnimName(int animId)
{
    return static_cast<unsigned char>(HasAnimNameKey(animId));
}

// FUNCTION: 0x005CADD0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString, ECBase::ECDynArray<unsigned int> *> >::_Hash
template __declspec(noinline) PoolHash::_Hash(const key_compare &, const allocator_type &);

// FUNCTION: 0x005CB3F0 StringMap<int,ECBase::ECString>::StringMap<int,ECBase::ECString>
// FUNCTION: 0x005CB460 StringMap<int,ECBase::ECString>::Insert

// FUNCTION: 0x005CB4F0
unsigned char GdaTables::LoadAnimNames()
{
    if (g_animNamesLoaded == 0)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0);
        if (table != 0)
        {
            int count = table->vf14();
            int id;
            int column = table->FindColumn(0x7a398af9);
            ECBase::ECString name;
            for (int row = 0; row < count; ++row)
            {
                if (table->GetIntByIndices(row, 0, &id))
                {
                    if (table->GetStringByIndices(row, column, &name))
                    {
                        s_animNameById.Insert(&id, name.Trim(L" \t"));
                        s_animIdByName.Insert(name.Trim(L" \t").ToLowerAscii(), id);
                    }
                }
            }
            g_animNamesLoaded = 1;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x005CB690
void GdaTables::ClearAnimNames()
{
    if (g_animNamesLoaded == 1)
    {
        s_animNameById.map.clear();
        s_animIdByName.map.clear();
        g_animNamesLoaded = 0;
    }
}

static __forceinline bool ContainsAnimationName(const int &key)
{
    return g_rules != 0 && GdaTables::s_animNameById.Contains(key);
}

// FUNCTION: 0x005CB720
ECBase::ECString *GdaTables::GetAnimName(int animId, bool *outFound)
{
    *outFound = false;
    if (g_animNamesLoaded == 0 && !LoadAnimNames())
    {
        return &g_emptyString;
    }
    if (!ContainsAnimationName(animId))
    {
        return &g_emptyString;
    }
    *outFound = true;
    // The executable uses the shared ECHashMap lookup on IdMap's table and
    // fallback.
    return reinterpret_cast<ECBase::ECHashMap<int, ECBase::ECString> &>(s_animNameById).Find(animId);
}

// FUNCTION: 0x005CB780
int __cdecl GdaTables::GetAnimId(const ECBase::ECString &name)
{
    if (g_animNamesLoaded == 0)
    {
        if (LoadAnimNames() == 0)
        {
            return 0;
        }
    }
    int id = *s_animIdByName.FindOrDefault(name.ToLowerAscii());
    return id;
}

// From src/Resources/0x005CB810_GdaTables_GetAnimNameOrEmpty.cpp
// FUNCTION: 0x005CB810
ECBase::ECString *GdaTables::GetAnimNameOrEmpty(unsigned int animId)
{
    bool local;
    return GetAnimName(animId, &local);
}

// The ECString instance of the constructor (src/Core/IdMap.cpp defines the PoolString one, 0x005CB2D0).
template <class T, class K> IdMap<T, K>::IdMap(T value) : unk28(0), defaultValue(value)
{
}

template IdMap<ECBase::ECString, int>::IdMap(ECBase::ECString);

// The ECString instance of Insert (src/Core/IdMap.cpp defines the PoolString one, 0x005CB360).
template <class T, class K> unsigned char IdMap<T, K>::Insert(K *key, const T &name)
{
    return map.insert(std::pair<const K, T>(*key, name)).second;
}

template unsigned char IdMap<ECBase::ECString, int>::Insert(int *, const ECBase::ECString &);

// FUNCTION: 0x00AD0100 `dynamic initializer for 'DAT_00c32758''
// FUNCTION: 0x00AD0110 `dynamic initializer for 'DAT_00c32708''
