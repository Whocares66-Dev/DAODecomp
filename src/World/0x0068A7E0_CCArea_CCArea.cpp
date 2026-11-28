#include "ChunkPool.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "EffectsHolder.h"
#include "SEffectsHolder.h"
class EventListenerEntry;
class KDCreatureNode;
struct CreatureTreeEntry;
class IKDNode;
class CGameObject;
struct PooledVfx;
template <> __forceinline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<unsigned int *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<EventListenerEntry *>::~ECDynArray()
{
}
template <> std::vector<ECBase::ECString>::~vector();
template <> __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<KDCreatureNode *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<CreatureTreeEntry>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<IKDNode *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<CGameObject *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<PooledVfx>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<unsigned int *>::_Tidy();
template <> __declspec(nothrow) void std::vector<EventListenerEntry *>::_Tidy();
template <> __declspec(nothrow) void std::vector<KDCreatureNode *>::_Tidy();
template <> __declspec(nothrow) void std::vector<CreatureTreeEntry>::_Tidy();
template <> __declspec(nothrow) void std::vector<IKDNode *>::_Tidy();
template <> __declspec(nothrow) void std::vector<CGameObject *>::_Tidy();
template <> __declspec(nothrow) void std::vector<int>::_Tidy();
template <> __declspec(nothrow) void std::vector<PooledVfx>::_Tidy();
inline EffectsHolder::~EffectsHolder()
{
}
inline SEffectsHolder::~SEffectsHolder()
{
}

#include "CCArea.h"
#include "PooledList.h"
inline Container12::~Container12()
{
    reinterpret_cast<PooledList *>(this)->~PooledList();
}
#include "CClientExoApp.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CGameObjectArray.h"
#include "VfxManager.h"
#include "EclipseGame.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "EffectList.h"
#include "Renderer/FrameBufferEffects.h"
#include "EC/ChunkManager.h"
#include "SmartData/TokenManager.h"
#include "CPhysicsTriggerReport.h"
#include "Stub.h"
class ExploredAreaMap
{
  public:
    ~ExploredAreaMap();
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

template <> void std::map<int, TeamMap *>::clear();
template <> std::vector<CCArea::StageEntry>::~vector();
template <> __forceinline ECBase::ECDynArray<CCArea::StageEntry>::~ECDynArray()
{
}
template <> __forceinline PooledVfx &ECBase::ECDynArray<PooledVfx>::operator[](unsigned i)
{
    if (i < InlineSize())
    {
        _ReadWriteBarrier();
        return RawFirst()[i];
    }
    return CCArea::s_emptyPooledVfx;
}

static __forceinline bool IsCurrentAreaToken(CCArea *self, const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return manager->GetObject(manager->tokens.GetMemberId((void *)&name)) == (SmartData::SmartObject *)self;
}

static __forceinline void ClearAreaToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId((void *)&name));
}

// FUNCTION: 0x0068A7E0
CCArea::~CCArea()
{
    for (unsigned i = 0; i < pooledVfx.InlineSize(); ++i)
    {
        unsigned objectId = pooledVfx[i].key;
        CCObject *obj = g_clientExoApp->GetObjectById(objectId);
        if (obj && obj->GetCreature())
            obj->GetCreature()->pooledVfxHandle = -1;
        VfxManager::Get()->Remove(pooledVfx[i].handle, false);
    }
    pooledVfx.Clear(false);
    if (IsCurrentAreaToken(this, L"Area"))
    {
        ClearAreaToken(L"Area");
    }
    DestroyContents();
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    objects->RemoveObject(CGameObject_data.Get());
    unsigned id = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(id, false);
    if (currentEvent)
    {
        delete currentEvent;
        currentEvent = 0;
    }
    if (redirectedEvent)
    {
        delete redirectedEvent;
        redirectedEvent = 0;
    }
    if (objectTimer)
    {
        ObjectTimer *t = objectTimer;
        ((Stub *)t)->NoOp();
        ::operator delete(t);
        objectTimer = 0;
    }
    {
        Graphics::ISceneInstance *areaScene = scene;
        EclipseGame::Get()->DestroyScene(areaScene);
    }
    if (physicsTriggerReport)
        delete physicsTriggerReport;
    if (frameEffects)
    {
        SetCurrentFrameEffects(false);
        delete frameEffects;
        frameEffects = 0;
        Renderer::FrameBufferEffects::ClearAreaColorCurve();
    }
    if (chunkManager_658)
    {
        delete chunkManager_658;
        chunkManager_658 = 0;
    }
    RemoveAllEffectsAndDropQuiet();
    if (effectList)
    {
        delete effectList;
        effectList = 0;
    }
    if (exploredMap)
    {
        delete exploredMap;
        exploredMap = 0;
    }
    reinterpret_cast<NamedHashMap *>(&creaturePools)->ClearAndDeleteValues();
    teamMaps.entries.clear();
    VfxManager::Get()->ReleaseListedEffects();
    reverbPreset.Assign(L"");
    ApplyReverbPreset(0.0f);
    if (reverbTriggersNow)
    {
        delete reverbTriggersNow;
        reverbTriggersNow = 0;
    }
    if (reverbTriggersBefore)
    {
        delete reverbTriggersBefore;
        reverbTriggersBefore = 0;
    }
}
