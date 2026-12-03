#include "ECBase/ECStringHashParams.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "Multithreading/ScopedLock.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnimSet.h"
#include "Resources.h"

template <> __forceinline size_t stdext::hash_compare<ECBase::ECString>::operator()(const ECBase::ECString &key) const
{
    return ECBase::ECHashParams<ECBase::ECString>()(key);
}

extern const unsigned int DAT_00AF046C;

namespace OC3Ent
{
namespace Face
{
unsigned char __cdecl FxLoadFromMemory(FxObject *object, void *data, int size, void (*callback)(float), float interval);
} // namespace Face
} // namespace OC3Ent

namespace FacialAnimation
{
void *__cdecl CreateFxActor();
}

typedef StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString> FacialAnimSetMap;
typedef StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString> FacialBlueprintMap;
typedef FacialBlueprintMap::Map FacialAnimationBlueprintMap;

// The executable folds this instantiation with the blueprint map's Advance.
// Each translation unit keeps its own typed instantiation.
// FUNCTION: 0x0084CBF0
template <> inline __declspec(noinline) __declspec(noalias) void FacialAnimSetMap::Advance(Cursor *cursor)
{
    Next(*cursor);
}

template __declspec(noinline) std::pair<FacialAnimationBlueprintMap::iterator, bool>
FacialAnimationBlueprintMap::_Mybase::insert(const FacialAnimationBlueprintMap::value_type &);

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
            Resources res = Resources::Find(&full, DAT_00AF046C);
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
