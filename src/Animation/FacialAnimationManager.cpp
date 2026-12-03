#include "MapWithDescriptor.h"
#include "LocString.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "ECBase/ECStringHashParams.h"
#include <intrin.h>
#include <vector>
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"      // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "Resources.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"

extern const unsigned int DAT_00AF046C;

namespace OC3Ent
{
namespace Face
{
void FxSDKStartup(const FxMemoryAllocationPolicy *policy);
void FxSDKShutdown();
unsigned char __cdecl FxLoadFromMemory(FxObject *object, void *data, int size, void (*callback)(float), float interval);
} // namespace Face
} // namespace OC3Ent

namespace FacialAnimation
{
OC3Ent::Face::FxAnimSet *__cdecl CreateFxAnimSet();
}

typedef StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString> FacialAnimSetMap;
typedef StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString> FacialBlueprintMap;
template <> unsigned int FacialAnimSetMap::Map::_Mybase::erase(const ECBase::ECString &);
template __declspec(noinline) __declspec(noinline) void std::vector<
    FacialAnimation::FacialAnimationPlayer *>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<FacialAnimation::FacialAnimationPlayer *>::~ECDynArray()
{
}

template <class T, class K>
static __forceinline void BeginIter(StringMap<T, K> &map, typename StringMap<T, K>::Iterator &out)
{
    if (!map.map.empty())
    {
        out.it = map.map.begin();
        out.valid = true;
    }
    else
    {
        out.valid = false;
    }
}

unsigned int FacialAnimation::FacialAnimationManager::s_allocatedBytes;

typedef StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString>::Map FacialAnimationBlueprintMap;
typedef StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString>::Map FacialAnimationAnimSetMap;
template <>
FacialAnimationAnimSetMap::iterator FacialAnimationAnimSetMap::_Mybase::lower_bound(const ECBase::ECString &);
template <>
FacialAnimationBlueprintMap::iterator FacialAnimationBlueprintMap::_Mybase::lower_bound(const ECBase::ECString &);
template __declspec(noinline) void std::list<FacialAnimationBlueprintMap::value_type>::clear();
template __declspec(noinline) void std::vector<FacialAnimationBlueprintMap::_Myvec_value_type>::_Assign_n(
    size_type, const FacialAnimationBlueprintMap::_Myvec_value_type &);

template <class T, class K>
static __forceinline const K &MapKey(StringMap<T, K> &m, typename StringMap<T, K>::Cursor &c)
{
    return c.second ? c.first->first : m.name;
}

template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}

template <> inline __declspec(noinline) void std::vector<void *>::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

// From
// src/Animation/0x0084C600_FacialAnimation_FacialAnimationManager_Allocate.cpp
// FUNCTION: 0x0084C600
void *__cdecl FacialAnimation::FacialAnimationManager::Allocate(unsigned int size)
{
    void *p = ::operator new(size);
    if (p != 0)
    {
        s_allocatedBytes = s_allocatedBytes + size;
    }
    return p;
}

// From
// src/Animation/0x0084C620_FacialAnimation_FacialAnimationManager_AllocateDebug.cpp
// FUNCTION: 0x0084C620
void *__cdecl FacialAnimation::FacialAnimationManager::AllocateDebug(unsigned int size)
{
    void *p = Allocate(size);
    _ReadWriteBarrier();
    return p;
}

// From src/Animation/0x0084C630_FacialAnimation_FacialAnimationManager_Free.cpp
// FUNCTION: 0x0084C630
void __cdecl FacialAnimation::FacialAnimationManager::Free(void *p, unsigned int size)
{
    ::operator delete(p);
    s_allocatedBytes = s_allocatedBytes - size;
}

// From
// src/Animation/0x0084C720_FacialAnimation_FacialAnimationManager_Initialize.cpp
// FUNCTION: 0x0084C720
bool FacialAnimation::FacialAnimationManager::Initialize()
{
    if (sdkInitialized != 1)
    {
        Multithreading::ScopedLock lock(&mutexA8, false);
        lock.Lock(-1);
        s_allocatedBytes = 0;
        OC3Ent::Face::FxMemoryAllocationPolicy policy(2, 1, Allocate, AllocateDebug, Free);
        OC3Ent::Face::FxSDKStartup(&policy);
        sdkInitialized = 1;
    }
    return true;
}

// FUNCTION: 0x0084CAF0
bool FacialAnimation::FacialAnimationManager::UpdatePlayers(double dt)
{
    bool result = true;
    for (unsigned int i = 0; i < players.InlineSize(); ++i)
    {
        FacialAnimationPlayer **player = (i < players.InlineSize())
                                             ? &players.RawFirst()[i]
                                             : &ECBase::ECDynArray<FacialAnimationPlayer *>::s_default;
        bool updated = (*player)->Update(dt, ignoreVoicePosition);
        result = result & updated;
    }
    return result;
}

// From
// src/Animation/0x0084CB60_FacialAnimation_FacialAnimationManager_Update.cpp
// FUNCTION: 0x0084CB60
bool FacialAnimation::FacialAnimationManager::Update(double dt)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return UpdatePlayers(dt);
}

// FUNCTION: 0x0084CBF0
template <class T, class K> __declspec(noalias) void StringMap<T, K>::Advance(Cursor *cursor)
{
    Next(*cursor);
}
template void StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString>::Advance(Cursor *);

// FUNCTION: 0x0084CD70
void FacialAnimation::FacialAnimationManager::GetMemoryFootprint(int *bytes, int *other)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    *bytes += sizeof(*this);
    unsigned int allocated = s_allocatedBytes;
    if (static_cast<int>(allocated) > 0)
    {
        *bytes = allocated + *bytes;
    }

    {
        FacialBlueprintMap::Cursor it = blueprints.First();
        while (it.second)
        {
            *bytes += MapKey(blueprints, it).size() * sizeof(wchar_t);
            blueprints.GetValue(it)->GetMemoryFootprint(bytes, other);
            blueprints.Next(it);
        }
    }

    *bytes += players.size() * sizeof(FacialAnimationPlayer *);
    for (unsigned int i = 0; i < players.size(); ++i)
    {
        players[i]->GetMemoryFootprint(bytes, other);
    }

    {
        StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString>::Cursor it = animSets.First();
        while (it.second)
        {
            *bytes += MapKey(animSets, it).size() * sizeof(wchar_t) + sizeof(OC3Ent::Face::FxAnimSet *);
            animSets.Next(it);
        }
    }
}

// FUNCTION: 0x0084D060
bool FacialAnimation::FacialAnimationManager::DestroyPlayer(void *player)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    FacialAnimationPlayer *p = static_cast<FacialAnimationPlayer *>(player);
    *static_cast<void *volatile *>(&player) = p;
    if (!p)
        return false;
    players.RemoveValue(reinterpret_cast<FacialAnimationPlayer *&>(player));
    delete p;
    return true;
}

// From
// src/Animation/0x0084D120_FacialAnimation_FacialAnimationManager_EraseBlueprint.cpp
// FUNCTION: 0x0084CF30 stdext::_Hash<FacialAnimation::FacialAnimationBlueprint>::erase
// FUNCTION: 0x0084D120
// The exe calls this with the blueprint map (+0x60) in ecx (UnloadBlueprint
// 0x0084D1A0), so the body works on the map.
void FacialAnimation::FacialAnimationManager::EraseBlueprint(const ECBase::ECString &name)
{
    FacialAnimationBlueprintMap &blueprints = *reinterpret_cast<FacialAnimationBlueprintMap *>(this);
    if (!blueprints.empty())
    {
        FacialAnimationBlueprintMap::iterator it;
        it = blueprints.find(name);
        if (it != blueprints.end())
        {
            FacialAnimationBlueprint *bp = it->second;
            blueprints.erase(it);
            delete bp;
        }
    }
}

// FUNCTION: 0x0084D1A0
bool FacialAnimation::FacialAnimationManager::UnloadBlueprint(ECBase::ECString *name)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    ECBase::ECString key;
    if (name->EndsWithNoCase(s_fxaExtension, s_fxaExtension.size()))
    {
        unsigned length = name->size() - s_fxaExtension.size();
        name->Left(length).ToLowerAscii(key);
    }
    else
    {
        name->ToLowerAscii(key);
    }
    FacialAnimationBlueprint *blueprint = *blueprints.FindOrDefault(key);
    if (!blueprint)
        return false;
    OC3Ent::Face::FxActor *actor = blueprint->actor;
    reinterpret_cast<FacialAnimationManager *>(&blueprints)->EraseBlueprint(key);
    bool removed = OC3Ent::Face::FxActor::RemoveActor(actor);
    if (removed == false)
        return false;
    return true;
}

// FUNCTION: 0x0084D2F0
FacialAnimation::FacialAnimationManager::~FacialAnimationManager()
{
}

// From
// src/Animation/0x0084D370_FacialAnimation_FacialAnimationManager_SetIgnoreVoicePosition.cpp
// FUNCTION: 0x0084D370
void FacialAnimation::FacialAnimationManager::SetIgnoreVoicePosition(unsigned char flag)
{
    ignoreVoicePosition = flag;
}

// From
// src/Animation/0x0084D3A0_FacialAnimation_FacialAnimationManager_CreatePlayer.cpp
// FUNCTION: 0x0084D3A0
void *FacialAnimation::FacialAnimationManager::CreatePlayer(void *blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    blueprint = FacialAnimationPlayer::Create((FacialAnimationBlueprint *)blueprint);
    if (!blueprint)
    {
        return 0;
    }
    reinterpret_cast<std::vector<unsigned int> *>(&players)->push_back(*reinterpret_cast<unsigned int *>(&blueprint));
    return blueprint;
}

// From
// src/Animation/0x0084D7E0_FacialAnimation_FacialAnimationManager_FacialAnimationManager.cpp
// FUNCTION: 0x0084D7E0
FacialAnimation::FacialAnimationManager::FacialAnimationManager()
    : hasShutDown(0), sdkInitialized(0), animSets(0), players(0), blueprints(0), mutexA8(true, 0),
      ignoreVoicePosition(0)
{
}

// Loads an animation set from a resource's bytes, files it under the name and
// mounts it on every blueprint's actor.
// FUNCTION: 0x0084DBA0
bool FacialAnimation::FacialAnimationManager::LoadAnimSetFromResource(void *name, Resources *res)
{
    if (!res->resource)
        return false;
    OC3Ent::Face::FxAnimSet *set = CreateFxAnimSet();
    OC3Ent::Face::FxAnimSet *entry = set;
    if (!set)
        return false;
    if (OC3Ent::Face::FxLoadFromMemory(set, res->Data(), res->Size(), 0, 0.01f) != 1)
    {
        delete set;
        return false;
    }
    if (!animSets.Insert(*static_cast<ECBase::ECString *>(name), entry))
    {
        delete set;
        return false;
    }
    FacialBlueprintMap::Cursor it;
    blueprints.GetFirst(&it);
    while (it.second)
    {
        blueprints.GetValue(it)->actor->MountAnimSet(*set, 0);
        blueprints.Advance(&it);
    }
    return true;
}

// From src/Animation/0x0084DCB0_FacialAnimation_FacialAnimationManager_Get.cpp
// FUNCTION: 0x0084DCB0
FacialAnimation::FacialAnimationManager *FacialAnimation::FacialAnimationManager::Get()
{
    static FacialAnimationManager s_instance;
    return &s_instance;
}

// FUNCTION: 0x0084DD20
void __fastcall FacialAnimation::FacialAnimationManager::DeleteAllBlueprints(
    StringMap<FacialAnimationBlueprint *, ECBase::ECString>::Map &blueprints)
{
    StringMap<FacialAnimationBlueprint *, ECBase::ECString>::Map::iterator it;
    for (it = blueprints.begin(); it != blueprints.end(); ++it)
    {
        delete (*it).second;
    }
    blueprints.clear();
}

// FUNCTION: 0x0084DDB0
bool FacialAnimation::FacialAnimationManager::Shutdown()
{
    if (sdkInitialized != 0)
    {
        Multithreading::ScopedLock lock(&mutexA8, false);
        lock.Lock(-1);
        sdkInitialized = 0;
        FacialAnimSetMap::Iterator it((FacialAnimSetMap::Iterator::UninitTag()));
        BeginIter(animSets, it);
        while (it.valid)
        {
            const ECBase::ECString &key = it.it->first;
            UnloadAnimSet(const_cast<ECBase::ECString *>(&key));
            BeginIter(animSets, it);
        }
        DeleteAllBlueprints(blueprints.map);
        players.DeleteAll(false);
        OC3Ent::Face::FxSDKShutdown();
        hasShutDown = 1;
    }
    return true;
}

// FUNCTION: 0x0084DEA0
bool FacialAnimation::FacialAnimationManager::LoadAnimSetInternal(ECBase::ECString *name)
{
    ECBase::ECString lower;
    if (name->EndsWithNoCase(s_fxeExtension, s_fxeExtension.size()))
    {
        unsigned length = name->size() - s_fxeExtension.size();
        name->Left(length).ToLowerAscii(lower);
    }
    else
    {
        name->ToLowerAscii(lower);
    }
    if (animSets.HasKey(lower))
    {
        return true;
    }
    ECBase::ECString full = lower + s_fxeExtension;
    Resources res = Resources::Find(&full, DAT_00AF046C);
    if (!res.resource)
    {
        return false;
    }
    return LoadAnimSetFromResource(&lower, &res);
}

// FUNCTION: 0x0084E070
bool FacialAnimation::FacialAnimationManager::LoadAnimSetFromHandle(ECBase::ECString *name, Resources *resource)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    ECBase::ECString lower;
    if (name->EndsWithNoCase(s_fxeExtension, s_fxeExtension.size()))
    {
        unsigned length = name->size() - s_fxeExtension.size();
        name->Left(length).ToLowerAscii(lower);
    }
    else
    {
        name->ToLowerAscii(lower);
    }
    if (animSets.HasKey(lower))
    {
        return true;
    }
    return LoadAnimSetFromResource(&lower, resource);
}

// FUNCTION: 0x0084E1E0
bool FacialAnimation::FacialAnimationManager::LoadAnimSet(ECBase::ECString *name)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return LoadAnimSetInternal(name);
}

// FUNCTION: 0x0084E270
bool FacialAnimation::FacialAnimationManager::UnloadAnimSetInternal(ECBase::ECString *name)
{
    ECBase::ECString lower;
    if (name->EndsWithNoCase(s_fxeExtension, s_fxeExtension.length()))
    {
        int length = name->length() - s_fxeExtension.length();
        name->Left(length).ToLowerAscii(lower);
    }
    else
    {
        name->ToLowerAscii(lower);
    }

    OC3Ent::Face::FxAnimSet *found = *animSets.FindOrDefault(lower);
    if (!found)
        return false;
    animSets.map.erase(lower);

    FacialBlueprintMap::Cursor it = blueprints.First();
    while (it.second)
    {
        OC3Ent::Face::FxActor *actor = blueprints.GetValue(it)->actor;
        actor->UnmountAnimSet(found->name, true, 0);
        blueprints.Next(it);
    }
    delete found;
    return true;
}

// FUNCTION: 0x0084E3F0
float FacialAnimation::FacialAnimationManager::GetAnimDuration(ECBase::ECString *name)
{
    FacialAnimationManager *self = this;
    float result = -1.0f;
    ECBase::ECString *nm = name;
    Multithreading::ScopedLock lock(&self->mutexA8, false);
    lock.Lock(-1);
    ECBase::ECString key;
    if (name->EndsWithNoCase(s_fxeExtension, s_fxeExtension.length()))
    {
        unsigned length = name->length() - s_fxeExtension.length();
        name->Left(length).ToLowerAscii(key);
    }
    else
    {
        name->ToLowerAscii(key);
    }
    OC3Ent::Face::FxAnimSet **slot = animSets.FindOrDefault(key);
    OC3Ent::Face::FxAnimSet *set = *slot;
    bool loaded = false;
    if (set == 0)
    {
        loaded = true;
        LoadAnimSetInternal(name);
        slot = animSets.FindOrDefault(key);
        set = *slot;
        if (set == 0)
        {
            return -1.0f;
        }
    }
    OC3Ent::Face::FxName fx(key.ToNarrow().c_str());
    const OC3Ent::Face::FxAnimGroup &a = set->GetAnimGroup();
    unsigned found = (unsigned)-1;
    unsigned num = a.anims.count;
    for (unsigned i = 0; i < num; ++i)
    {
        const OC3Ent::Face::FxAnim *e = &a.anims.data[i];
        bool match;
        if (e->name.entry != 0)
        {
            match = *e->name.entry == *fx.entry;
        }
        else
        {
            OC3Ent::Face::FxRefString **n = OC3Ent::Face::FxName::NullName.entry;
            e->name.entry = n;
            match = *e->name.entry == *fx.entry;
        }
        if (match)
        {
            found = i;
            break;
        }
    }
    if (found != -1)
    {
        const OC3Ent::Face::FxAnimGroup *b = &set->GetAnimGroup();
        const OC3Ent::Face::FxAnim &e = b->anims.data[found];
        result = e.unk1C - e.unk18;
        float temp = set->GetAnimGroup().anims.data[found].unk1C;
        if (result > temp)
        {
            const OC3Ent::Face::FxAnim &c = set->GetAnimGroup().anims.data[found];
            float duration = c.unk1C - c.unk18;
            _ReadWriteBarrier();
            result = duration;
        }
        else
        {
            result = set->GetAnimGroup().anims.data[found].unk1C;
        }
    }
    if (loaded)
    {
        UnloadAnimSetInternal(name);
    }
    return result;
}

// FUNCTION: 0x0084E6C0
bool FacialAnimation::FacialAnimationManager::UnloadAnimSet(void *name)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return UnloadAnimSetInternal(static_cast<ECBase::ECString *>(name));
}

// FUNCTION: 0x00AD8BE0 `FacialAnimation::FacialAnimationManager::Get'::`2'::`dynamic atexit destructor for 's_instance''

ECBase::ECString FacialAnimation::FacialAnimationManager::s_fxaExtension(L".fxa");
ECBase::ECString FacialAnimation::FacialAnimationManager::s_fxeExtension(L".fxe");

// Globals the exe builds at start-up: named by address, no code of ours reads them yet. Where a line says so, the unit
// is not proven. reads them yet.
MapWithDescriptor DAT_00c3b218((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b250((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b288((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b2c0((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b350((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b3c0((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b3f8((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b388((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b434((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b46c((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b4a4((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b514((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b54c((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b584((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b5bc((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b804((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b83c((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b874((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b8ac((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b8e8((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b920((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b958((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b990((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3b9dc((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3ba14((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3ba4c((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3ba84((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3baec((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3bb24((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3bb5c((LocString())); // unit not proven: placed by tu_map object range
MapWithDescriptor DAT_00c3bb94((LocString())); // unit not proven: placed by tu_map object range

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
