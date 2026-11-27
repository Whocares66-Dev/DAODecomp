#include "FacialAnimation/FacialAnimationManager.h"
#include <intrin.h>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "Resources.h"

extern int DAT_00AF046C;

unsigned int FacialAnimation::FacialAnimationManager::s_allocatedBytes;

typedef StringMap<FacialAnimation::FacialAnimationBlueprint*, ECBase::ECString>::Map FacialAnimationBlueprintMap;
typedef StringMap<OC3Ent::Face::FxAnimSet*, ECBase::ECString>::Map FacialAnimationAnimSetMap;
template<> FacialAnimationAnimSetMap::iterator FacialAnimationAnimSetMap::_Mybase::lower_bound(const ECBase::ECString&);
template<> void std::list<FacialAnimationBlueprintMap::value_type>::clear();
template<> void std::vector<FacialAnimationBlueprintMap::_Myvec_value_type>::_Assign_n(
    size_type, const FacialAnimationBlueprintMap::_Myvec_value_type&);

template<class T, class K>
static __forceinline const K& MapKey(StringMap<T, K>& m, typename StringMap<T, K>::Cursor& c)
{
    return c.second ? c.first->first : m.name;
}

template<> inline ECBase::ECDynArray<void*>::~ECDynArray() {}

template<> inline __declspec(noinline) void std::vector<void*>::_Tidy() { if (_Myfirst != 0) { _Destroy(_Myfirst, _Mylast); this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst); } _Myfirst = 0, _Mylast = 0, _Myend = 0; }


// From src/Animation/0x0084C600_FacialAnimation_FacialAnimationManager_Allocate.cpp
// FUNCTION: 0x0084C600
void * __cdecl FacialAnimation::FacialAnimationManager::Allocate(unsigned int size)
{
    void *p = ::operator new(size);
    if (p != 0) {
        s_allocatedBytes = s_allocatedBytes + size;
    }
    return p;
}

// From src/Animation/0x0084C620_FacialAnimation_FacialAnimationManager_AllocateDebug.cpp
// FUNCTION: 0x0084C620
void * __cdecl FacialAnimation::FacialAnimationManager::AllocateDebug(unsigned int size)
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

// From src/Animation/0x0084CB60_FacialAnimation_FacialAnimationManager_Update.cpp
// FUNCTION: 0x0084CB60
bool FacialAnimation::FacialAnimationManager::Update(double dt)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return UpdatePlayers(dt);
}

// FUNCTION: 0x0084CD70
void FacialAnimation::FacialAnimationManager::GetMemoryFootprint(int* bytes, int* other)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    *bytes += sizeof(*this);
    unsigned int allocated = s_allocatedBytes;
    if (static_cast<int>(allocated) > 0) {
        *bytes = allocated + *bytes;
    }

    {
        StringMap<FacialAnimationBlueprint*, ECBase::ECString>::Cursor it = unk60.First();
        while (it.second) {
            *bytes += MapKey(unk60, it).size() * sizeof(wchar_t);
            unk60.GetValue(it)->GetMemoryFootprint(bytes, other);
            unk60.Next(it);
        }
    }

    *bytes += players.size() * sizeof(FacialAnimationPlayer*);
    for (unsigned int i = 0; i < players.size(); ++i) {
        players[i]->GetMemoryFootprint(bytes, other);
    }

    {
        StringMap<OC3Ent::Face::FxAnimSet*, ECBase::ECString>::Cursor it = unk8.First();
        while (it.second) {
            *bytes += MapKey(unk8, it).size() * sizeof(wchar_t) + sizeof(OC3Ent::Face::FxAnimSet*);
            unk8.Next(it);
        }
    }
}

// From src/Animation/0x0084D370_FacialAnimation_FacialAnimationManager_SetIgnoreVoicePosition.cpp
// FUNCTION: 0x0084D370
void FacialAnimation::FacialAnimationManager::SetIgnoreVoicePosition(unsigned char flag)
{
    ignoreVoicePosition = flag;
}

// From src/Animation/0x0084D3A0_FacialAnimation_FacialAnimationManager_CreatePlayer.cpp
// FUNCTION: 0x0084D3A0
void* FacialAnimation::FacialAnimationManager::CreatePlayer(void* blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    blueprint = FacialAnimationPlayer::Create((FacialAnimationBlueprint*)blueprint);
    if (!blueprint) {
        return 0;
    }
    reinterpret_cast<std::vector<unsigned int>*>(&players)->push_back(*reinterpret_cast<unsigned int*>(&blueprint));
    return blueprint;
}

// From src/Animation/0x0084D7E0_FacialAnimation_FacialAnimationManager_FacialAnimationManager.cpp
// FUNCTION: 0x0084D7E0
FacialAnimation::FacialAnimationManager::FacialAnimationManager()
    : flag4(0), flag5(0), unk8(0), players(0), unk60(0), mutexA8(true, 0), ignoreVoicePosition(0)
{
}

// From src/Animation/0x0084DCB0_FacialAnimation_FacialAnimationManager_Get.cpp
// FUNCTION: 0x0084DCB0
FacialAnimation::FacialAnimationManager* FacialAnimation::FacialAnimationManager::Get()
{
    static FacialAnimationManager s_instance;
    return &s_instance;
}

// FUNCTION: 0x0084DD20
void __fastcall FacialAnimation::FacialAnimationManager::DeleteAllBlueprints(StringMap<FacialAnimationBlueprint*, ECBase::ECString>::Map& blueprints)
{
    StringMap<FacialAnimationBlueprint*, ECBase::ECString>::Map::iterator it;
    for (it = blueprints.begin(); it != blueprints.end(); ++it) {
        delete (*it).second;
    }
    blueprints.clear();
}

// FUNCTION: 0x0084DEA0
bool FacialAnimation::FacialAnimationManager::LoadAnimSetInternal(ECBase::ECString* name)
{
    ECBase::ECString lower;
    if (name->EndsWithNoCase(s_fxeExtension, s_fxeExtension.size())) {
        unsigned length = name->size() - s_fxeExtension.size();
        name->Left(length).ToLowerAscii(lower);
    } else {
        name->ToLowerAscii(lower);
    }
    if (unk8.HasKey(lower)) {
        return true;
    }
    ECBase::ECString full = lower + s_fxeExtension;
    Resources res = Resources::Find(&full, DAT_00AF046C);
    if (!res.resource) {
        return false;
    }
    return LoadAnimSetFromResource(&lower, &res);
}

// FUNCTION: 0x0084E070
bool FacialAnimation::FacialAnimationManager::LoadAnimSetFromHandle(ECBase::ECString* name, Resources* resource)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    ECBase::ECString lower;
    if (name->EndsWithNoCase(s_fxeExtension, s_fxeExtension.size())) {
        unsigned length = name->size() - s_fxeExtension.size();
        name->Left(length).ToLowerAscii(lower);
    } else {
        name->ToLowerAscii(lower);
    }
    if (unk8.HasKey(lower)) {
        return true;
    }
    return LoadAnimSetFromResource(&lower, resource);
}

// FUNCTION: 0x0084E1E0
bool FacialAnimation::FacialAnimationManager::LoadAnimSet(ECBase::ECString* name)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return LoadAnimSetInternal(name);
}

// FUNCTION: 0x0084E6C0
bool FacialAnimation::FacialAnimationManager::UnloadAnimSet(void* name)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return UnloadAnimSetInternal(static_cast<ECBase::ECString*>(name));
}
