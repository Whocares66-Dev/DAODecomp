#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "Multithreading/ScopedLock.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnimSet.h"

namespace OC3Ent { namespace Face { void FxSDKShutdown(); } }

typedef StringMap<OC3Ent::Face::FxAnimSet*, ECBase::ECString> FacialAnimSetMap;
typedef StringMap<FacialAnimation::FacialAnimationBlueprint*, ECBase::ECString> FacialBlueprintMap;
template<> unsigned int FacialAnimSetMap::Map::_Mybase::erase(const ECBase::ECString&);
template<> __declspec(noinline) void std::vector<FacialAnimation::FacialAnimationPlayer*>::_Tidy() throw();
template<> __forceinline ECBase::ECDynArray<FacialAnimation::FacialAnimationPlayer*>::~ECDynArray() {}

template<class T, class K>
static __forceinline void BeginIter(StringMap<T, K>& map, typename StringMap<T, K>::Iterator& out)
{
    if (!map.map.empty()) {
        out.it = map.map.begin();
        out.valid = true;
    } else {
        out.valid = false;
    }
}

namespace FacialAnimation {

// FUNCTION: 0x0084CAF0
bool FacialAnimationManager::UpdatePlayers(double dt)
{
    bool result = true;
    for (unsigned int i = 0; i < players.InlineSize(); ++i) {
        FacialAnimationPlayer** player = (i < players.InlineSize())
            ? &players.RawFirst()[i]
            : &ECBase::ECDynArray<FacialAnimationPlayer*>::s_default;
        bool updated = (*player)->Update(dt, ignoreVoicePosition);
        result = result & updated;
    }
    return result;
}

// FUNCTION: 0x0084D060
bool FacialAnimationManager::DestroyPlayer(void* player)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    FacialAnimationPlayer* p = static_cast<FacialAnimationPlayer*>(player);
    *static_cast<void* volatile*>(&player) = p;
    if (!p) return false;
    players.RemoveValue(reinterpret_cast<FacialAnimationPlayer*&>(player));
    delete p;
    return true;
}

// FUNCTION: 0x0084D2F0
FacialAnimationManager::~FacialAnimationManager()
{
}

// FUNCTION: 0x0084DDB0
bool FacialAnimationManager::Shutdown()
{
    if (flag5 != 0) {
        Multithreading::ScopedLock lock(&mutexA8, false);
        lock.Lock(-1);
        flag5 = 0;
        FacialAnimSetMap::Iterator it((FacialAnimSetMap::Iterator::UninitTag()));
        BeginIter(unk8, it);
        while (it.valid) {
            const ECBase::ECString& key = it.it->first;
            UnloadAnimSet(const_cast<ECBase::ECString*>(&key));
            BeginIter(unk8, it);
        }
        DeleteAllBlueprints(unk60.map);
        players.DeleteAll(false);
        OC3Ent::Face::FxSDKShutdown();
        flag4 = 1;
    }
    return true;
}

// FUNCTION: 0x0084E270
bool FacialAnimationManager::UnloadAnimSetInternal(ECBase::ECString* name)
{
    ECBase::ECString lower;
    if (name->EndsWithNoCase(s_fxeExtension, s_fxeExtension.length())) {
        int length = name->length() - s_fxeExtension.length();
        name->Left(length).ToLowerAscii(lower);
    } else {
        name->ToLowerAscii(lower);
    }

    OC3Ent::Face::FxAnimSet* found = *unk8.FindOrDefault(lower);
    if (!found) return false;
    unk8.map.erase(lower);

    FacialBlueprintMap::Cursor it = unk60.First();
    while (it.second) {
        OC3Ent::Face::FxActor* actor = unk60.GetValue(it)->actor;
        actor->UnmountAnimSet(found->name, true, 0);
        unk60.Next(it);
    }
    delete found;
    return true;
}

static __forceinline FacialAnimationPlayer::PoseEntry* PoseAt(FacialAnimationPlayer::BoneArray& poses, unsigned int index)
{
    if (index < poses.size())
        return &poses[index];
    return &FacialAnimationPlayer::BoneArray::s_default;
}

// FUNCTION: 0x0084EA30
bool FacialAnimationPlayer::BindBone(void* name, void* node, int level)
{
    unsigned int index = blueprint->GetBoneIndex(name);
    if (index == -1) return false;
    PoseAt(poses, index)->unk00 = reinterpret_cast<int>(node);
    PoseAt(poses, index)->unk54 = level;
    return true;
}

}
