// The original translation unit of the object 0x0084C600..0x0084E750 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include <limits>
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "ECBase/ECStringHashParams.h"
#include <intrin.h>
#include <vector>
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "Graphics/IMemoryFootprint.h"
#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "Resources.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"
#include "ECBase/ECDynArrayOps.h"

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

} // namespace FacialAnimation
typedef StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString> FacialAnimSetMap;

typedef StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString> FacialBlueprintMap;

template <> unsigned int FacialAnimSetMap::Map::_Mybase::erase(const ECBase::ECString &);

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

typedef stdext::_Hmap_traits<ECBase::ECString, FacialAnimation::FacialAnimationBlueprint *,
                             FacialAnimationBlueprintMap::key_compare, FacialAnimationBlueprintMap::allocator_type,
                             false>
    FacialAnimationBlueprintTraits;

template <> __forceinline FacialAnimationBlueprintTraits::_Hmap_traits(const key_compare &) : comp()
{
}

typedef stdext::_Hmap_traits<ECBase::ECString, OC3Ent::Face::FxAnimSet *, FacialAnimationAnimSetMap::key_compare,
                             FacialAnimationAnimSetMap::allocator_type, false>
    FacialAnimationAnimSetTraits;

template <> __forceinline FacialAnimationAnimSetTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template __declspec(noinline) FacialAnimationAnimSetMap::iterator FacialAnimationAnimSetMap::_Mybase::lower_bound(
    const ECBase::ECString &);

template __declspec(noinline) FacialAnimationBlueprintMap::iterator FacialAnimationBlueprintMap::_Mybase::lower_bound(
    const ECBase::ECString &);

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

#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxWString.h"
#include <string.h>
#include <wchar.h>

typedef StringMap<unsigned int, ECBase::ECString>::Map BoneHashMap;

typedef stdext::_Hmap_traits<ECBase::ECString, unsigned int, BoneHashMap::key_compare, BoneHashMap::allocator_type,
                             false>
    BoneHashTraits;

template <> __forceinline BoneHashTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <> std::pair<BoneHashMap::iterator, bool> BoneHashMap::_Mybase::insert(const BoneHashMap::value_type &);

// Visible COMDAT body: lets VC8 see that result does not escape, keeping its
// container/node in esi/edi across _invalid_parameter_noinfo in GetBoneIndex
// (0x0084D6D0), while matching MaterialParameterNames.cpp's StringMap::Find.
template <>
inline __declspec(noinline) StringMap<unsigned int, ECBase::ECString>::Cursor StringMap<
    unsigned int, ECBase::ECString>::Find(const ECBase::ECString &key)
{
    Cursor result;
    BoneHashMap::iterator entry = map.find(key);
    if (entry != map.end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}

namespace FacialAnimation
{
void *__cdecl CreateFxActor();

} // namespace FacialAnimation
typedef FacialBlueprintMap::Map FacialAnimationBlueprintMap;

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

// FaceFX's string members (header code of the SDK): this object emits them, and FaceFX.lib's objects call this
// object's copies (FxString(const char *, unsigned) from FxSDK, FxRefString, the link functions ...).
// FUNCTION: 0x0084C660
wchar_t *__cdecl OC3Ent::Face::FxWString::WidenChars(wchar_t *dst, const char *src, unsigned int n)
{
    unsigned int i = 0;
    if (n <= 0u)
        goto done;
    do
    {
        dst[i] = (wchar_t)btowc((int)src[i]);
        ++i;
    } while (i < n);
done:
    return dst;
}

// FUNCTION: 0x0084C6A0
OC3Ent::Face::FxWString::FxWString(const char *ansi)
{
    unsigned int n = strlen(ansi);
    unk4 = (n + 1) * 2;
    data = (wchar_t *)FxAlloc(unk4);
    WidenChars(data, ansi, n);
    data[n] = 0;
}

// FUNCTION: 0x0084C6F0
OC3Ent::Face::FxWString::~FxWString()
{
    if (data)
    {
        OC3Ent::Face::FxFree(data, unk4);
        data = 0;
        unk4 = 0;
    }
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

namespace FacialAnimation
{
// FUNCTION: 0x0084C7F0
void *__cdecl CreateFxActor(void)
{
    return new OC3Ent::Face::FxActor();
}

} // namespace FacialAnimation
// From src/Animation/0x0084C860_FacialAnimation_CreateFxAnimSet.cpp
// best attempt, score 4 (0 = match), Claude Haiku 5.5: Function body matches: 0
// bytes differ in 0x0084C860 itself (score 4 only from one reference problem).
// Shape: `return new OC3Ent::Face::FxAnimSet();` where FxAnimSet has an inline
// `static void* operator new(unsigned) { return FxAlloc(0x20); }` (cdecl
// FxAlloc in namespace OC3Ent::Face) and a `static void operator
// delete(void*)`; the new-expression gives the EH frame, the null check and the
// ctor call. Remaining diff: the compiler-generated
// __ehhandler$?CreateFxAnimSet@FacialAnimation@1@SAPAXXZ at 0xAC93D4 differs
// (10 bytes, likely the mov/jmp to ehfuncinfo/__CxxFrameHandler3). Tried global
// class FacialAnimation (mangled
// @FacialAnimation@@SA...) and nested namespace
// FacialAnimation::FacialAnimation (mangled @FacialAnimation@1@SA..., matches
// the original name): both leave the same 10-byte handler diff, so the name is
// not the cause; suspect the handler/funcinfo layout or a second EH-related
// detail. Checks used: 6. Candidate for 0x0084C860
// FacialAnimation::CreateFxAnimSet.

namespace FacialAnimation
{
OC3Ent::Face::FxAnimSet *__cdecl CreateFxAnimSet(void);

} // namespace FacialAnimation
// FUNCTION: 0x0084C860
OC3Ent::Face::FxAnimSet *__cdecl FacialAnimation::CreateFxAnimSet(void)
{
    return new OC3Ent::Face::FxAnimSet();
}

// FUNCTION: 0x0084C8D0
OC3Ent::Face::FxString::FxString(unsigned reserve) : buf(reserve == 0 ? 0 : reserve + 1)
{
}

// FUNCTION: 0x0084C930
OC3Ent::Face::FxString::FxString(const char *__restrict str, unsigned int len)
{
    if (str)
    {
        if (len == 0xFFFFFFFF)
        {
            len = strlen(str);
        }
        if (len)
        {
            FxArrayBase<char> temp(len + 1);
            memcpy(temp.data, str, len);
            temp.length = len;
            buf.Swap(temp);
            buf.data[buf.length] = 0;
        }
    }
}

// FUNCTION: 0x0084CA40
OC3Ent::Face::FxString OC3Ent::Face::FxString::Substring(unsigned int pos, unsigned int count)
{
    if (pos < buf.length)
    {
        if (count == 0xFFFFFFFF)
            count = buf.length - pos;
        return FxString(buf.data + pos, count);
    }
    else
    {
        return FxString(0);
    }
}

// FUNCTION: 0x0084CA90
OC3Ent::Face::FxWString OC3Ent::Face::FxString::ToWide()
{
    if (buf.data == 0)
    {
        void *p = OC3Ent::Face::FxAlloc(0x10);
        void *old = buf.data;
        buf.data = (char *)p;
        unsigned int oldSize = buf.size;
        buf.size = 0x10;
        *(volatile int *)&buf.length = 0;
        OC3Ent::Face::FxFree(old, oldSize);
    }
    ((char *)buf.data)[buf.length] = 0;
    return FxWString((const char *)buf.data);
}

namespace FacialAnimation
{
OC3Ent::Face::FxActorInstance *__cdecl CreateFxActorInstance(OC3Ent::Face::FxActor *actor);

} // namespace FacialAnimation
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

template <class T, class K> __declspec(noalias) void StringMap<T, K>::Advance(Cursor *cursor)
{
    Next(*cursor);
}

// FUNCTION: 0x0084CBF0 StringMap<FacialAnimation::FacialAnimationBlueprint *,ECBase::ECString>::Advance
template void StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString>::Advance(Cursor *);

// Unloads every blueprint name that maps to the given blueprint; false when the
// blueprint is null, none maps to it, or one fails to unload.
// FUNCTION: 0x0084CC50
bool FacialAnimation::FacialAnimationManager::UnloadBlueprintsOf(void *blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    if (blueprint == 0)
        return false;
    bool found = false;
    StringMap<FacialAnimationBlueprint *, ECBase::ECString>::Cursor it = blueprints.First();
    while (it.second)
    {
        if (blueprints.GetValue(it) == blueprint)
        {
            if (!UnloadBlueprint(const_cast<ECBase::ECString *>(&it.first->first)))
                return false;
            found = true;
        }
        blueprints.Next(it);
    }
    if (!found)
        return false;
    return true;
}

// ICF-folded with 0x0084CBF0 above (same machine code).
template void StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString>::Advance(Cursor *);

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

// FUNCTION: 0x0084CF30 stdext::_Hash<FacialAnimation::FacialAnimationBlueprint>::erase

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
// src/Animation/0x0084D4F0_FacialAnimation_FacialAnimationBlueprint_FacialAnimationBlueprint.cpp
// FUNCTION: 0x0084D4F0
FacialAnimation::FacialAnimationBlueprint::FacialAnimationBlueprint(OC3Ent::Face::FxActor *param)
    : actor(param), boneIndices(0)
{
    ECBase::ECString defaultName(L"default_");
    unsigned pos = defaultName.size();
    for (unsigned i = 0; i < param->bones.bones.count; ++i)
    {
        unsigned offset = i * sizeof(OC3Ent::Face::FxMasterBoneListEntry);
        offset += (unsigned)param->bones.bones.data;
        OC3Ent::Face::FxString &text = ((OC3Ent::Face::FxMasterBoneListEntry *)offset)->bone.name.GetAsString();
        ECBase::ECString key(text.Substring(pos, 0xffffffff).ToWide().GetData());
        boneIndices.Insert(key, i);
    }
}

// From
// src/Animation/0x0084D660_FacialAnimation_FacialAnimationBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x0084D660
void FacialAnimation::FacialAnimationBlueprint::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes += sizeof(*this);
    StringMap<unsigned int, ECBase::ECString>::Cursor pos = boneIndices.First();
    while (pos.second)
    {
        const ECBase::ECString &key = pos.second ? pos.first->first : boneIndices.name;
        *bytes += key.size() * sizeof(wchar_t) + sizeof(int);
        boneIndices.Next(pos);
    }
}

// From
// src/Animation/0x0084D6D0_FacialAnimation_FacialAnimationBlueprint_GetBoneIndex.cpp
// FUNCTION: 0x0084D6D0
int FacialAnimation::FacialAnimationBlueprint::GetBoneIndex(void *name)
{
    StringMap<unsigned int, ECBase::ECString>::Cursor r =
        boneIndices.Find(*static_cast<const ECBase::ECString *>(name));
    if (!r.second)
    {
        return -1;
    }
    return (int)r.first->second;
}

// From
// src/Animation/0x0084D720_FacialAnimation_FacialAnimationBlueprint_FacialAnimationBlueprint.cpp
// FUNCTION: 0x0084D720
FacialAnimation::FacialAnimationBlueprint::~FacialAnimationBlueprint()
{
    boneIndices.map.clear();
}

// the exe folds this body with Stub::GetDword_0x14 (0x0041F060)
unsigned int FacialAnimation::FacialAnimationBlueprint::vf0C()
{
    return boneIndices.map.size();
}

// From
// src/Animation/0x0084D7E0_FacialAnimation_FacialAnimationManager_FacialAnimationManager.cpp
// FUNCTION: 0x0084D7E0
FacialAnimation::FacialAnimationManager::FacialAnimationManager()
    : hasShutDown(0), sdkInitialized(0), animSets(0), players(0), blueprints(0), mutexA8(true, 0),
      ignoreVoicePosition(0)
{
}

template __declspec(noinline) std::pair<FacialAnimationBlueprintMap::iterator, bool> FacialAnimationBlueprintMap::
    _Mybase::insert(const FacialAnimationBlueprintMap::value_type &);

template <>
inline __declspec(noinline) bool FacialBlueprintMap::Insert(const ECBase::ECString &key,
                                                            FacialAnimation::FacialAnimationBlueprint *const &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

template <>
inline __declspec(noinline) OC3Ent::Face::FxAnimSet *const &FacialAnimSetMap::GetValueOrDefault(
    const Cursor &cursor) const
{
    if (cursor.second)
        return cursor.first->second;
    return defaultValue;
}

static __forceinline bool EqualByte(unsigned char a, unsigned char b)
{
    return a == b;
}

// FUNCTION: 0x0084D870
FacialAnimation::FacialAnimationBlueprint *FacialAnimation::FacialAnimationManager::GetBlueprint(ECBase::ECString *name,
                                                                                                 bool create)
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
    if (!blueprint && create)
    {
        OC3Ent::Face::FxActor *actor = static_cast<OC3Ent::Face::FxActor *>(CreateFxActor());
        if (!actor)
            return 0;
        {
            ECBase::ECString full = key + s_fxaExtension;
            Resources res = Resources::Find(full, DAT_00AF046C);
            if (!res.resource)
            {
                delete actor;
                return 0;
            }
            if (OC3Ent::Face::FxLoadFromMemory(actor, res.Data(), res.Size(), 0, 0.01f) != 1)
            {
                delete actor;
                return 0;
            }
            blueprint = new FacialAnimationBlueprint(actor);
            FacialAnimationBlueprint *created = blueprint;
            if (!created)
            {
                delete actor;
                return 0;
            }
            if (EqualByte(OC3Ent::Face::FxActor::AddActor(actor), 0))
            {
                delete created;
                delete actor;
                return 0;
            }
            if (EqualByte(blueprints.Insert(key, blueprint), 0))
            {
                OC3Ent::Face::FxActor::RemoveActor(actor);
                delete created;
                delete actor;
                return 0;
            }
            FacialAnimSetMap::Cursor it;
            FacialAnimSetMap *sets = &animSets;
            sets->GetFirst(&it);
            while (it.second)
            {
                OC3Ent::Face::FxAnimSet *set = sets->GetValueOrDefault(it);
                actor->MountAnimSet(*set, 0);
                sets->Advance(&it);
            }
        }
    }
    return blueprint;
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
    Resources res = Resources::Find(full, DAT_00AF046C);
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
        result = e.endTime - e.startTime;
        float temp = set->GetAnimGroup().anims.data[found].endTime;
        if (result > temp)
        {
            const OC3Ent::Face::FxAnim &c = set->GetAnimGroup().anims.data[found];
            float duration = c.endTime - c.startTime;
            _ReadWriteBarrier();
            result = duration;
        }
        else
        {
            result = set->GetAnimGroup().anims.data[found].endTime;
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

// the exe folds this empty body with Stub::NoOp (0x005BDCF0)
void FacialAnimation::FacialAnimationManager::vf38()
{
}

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

// FUNCTION: 0x00AD8BE0 `FacialAnimation::FacialAnimationManager::Get'::`2'::`dynamic atexit destructor for 's_instance''

MapWithDescriptor DAT_00c3bb94((LocString())); // unit not proven: placed by tu_map object range

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c39ee4 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c39ee8 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00AD3B00 `dynamic initializer for 'DAT_00c39ee4''
// FUNCTION: 0x00AD3B10 `dynamic initializer for 'DAT_00c39ee8''
