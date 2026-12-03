#include "VfxManager.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "AIMaster.h"
#include "AnimBase.h"
#include "AnimationRequest.h"
#include "CAmbientDialogManager.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "CGameObjectArray.h"
#include "ClientAIMaster.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "CScriptEvent.h"
#include "CurrentActionQueue.h"
#include "EffectList.h"
#include "FloatyLayer.h"
#include "ObjectMap.h"
#include "ObjectTimer.h"
#include "Stub.h"
#include "LocString.h"
#include "ECBase/ECString.h"

template <> __forceinline ECBase::ECDynArray<EventListenerEntry *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<AnimationRequest *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}
template __declspec(noinline) __declspec(nothrow) void std::vector<EventListenerEntry *>::_Tidy();
template __declspec(noinline) __declspec(nothrow) void std::vector<AnimationRequest *>::_Tidy();
template __declspec(noinline) __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template <class T> __forceinline void DeleteAndClear(T *&ptr)
{
    if (ptr)
    {
        delete ptr;
        ptr = 0;
    }
}

// The Tag attribute's constructor (0x007510E0) does not throw: the caller keeps
// no unwinding state for the string temporary around the call.
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::Attribute(const ECBase::ECString &value) throw();

static __forceinline void SetXYZ(Math::Vector4f &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

static __forceinline void AssignXYZ(Math::Vector4f &dst, float x, float y, float z)
{
    Math::Vector4f v(x, y, z);
    _mm_store_ps(&dst.x, v.v);
}

extern const int DAT_00B5940C;
extern const int g_invalidTeamId;

// FUNCTION: 0x00699670
CCObject::CCObject(unsigned char objectType, int objectId)
    : CGameObject(objectType, objectId), SmartData::SmartObject(), SEffectsHolder(), tagAttribute(ECBase::ECString()),
      worldPositionX(0.0f), worldPositionY(0.0f), worldOrientationY(0.0f), nameAttribute(LocString()), attachedIds(0),
      attachedToId(-1), position(0.0f, 0.0f, 0.0f), orientation(0.0f, 0.0f, 0.0f),
      placementRotation(0.0f, 0.0f, 0.0f, 1.0f), roomId(-1), animBase(0), effectList(0), animationRequestsOnce(0),
      animationRequestsLooping(0), appliedFadeValue(0.0f), fadeScale(1.0f), appliedFadeScale(0.0f), fadeFlag(0),
      appliedFadeFlag(0), visible(0), groundVector(0.0f, 0.0f, 0.0f), visibilityLock(0), shownInRoom(0),
      notHeldByCutscene(1), reserved248(0), reserved24C(0.0f), unusedFlag250(0), areaId(DAT_00B5940C),
      animBaseCreated(0), isPlotDestination(0), isPlotGiver(0), mapNoteVisibleAttribute(false), eventListeners(0),
      previousCommand(0), commandQueue(0), interactionRadius(0.0f)
{
    fadeValue = 0.0f;
    room = 0;
    savedUnavailableLodLevels = 0;
    savedModelLodLevel = -1;
    interactive = 1;
    highlighted = 0;
    areaTargetHighlight = 0;
    mouseOver = 0;
    dragSelectHighlight = 0;
    registeredInWorld = 0;
    SetXYZ(position, 0.0f, 0.0f, 0.0f);
    SetXYZ(orientation, 0.0f, 1.0f, 0.0f);
    effectList = new EffectList;
    projectileQueue = 0;
    visibilityState = 0;
    visibilityTarget = 0;
    reserved1A0 = 0;
    AssignXYZ(groundVector, 0.0f, 0.0f, 1.0f);
    groundHeight = 0.0f;
    groundCacheValid = 0;
    reserved188 = 0;
    objectTimer = new ObjectTimer;
    reserved160 = 0;
    visualStateLocked = 0;
    sceneControlled = 0;
    lodClass = 2;
    lodCost = 1.0f;
    deactivationPending = 0;
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), (GameObject *)this));
    destroyable = 1;
    destroyRequested = 0;
    aiLevel = -1;
    aiLevelLock = 0;
    lastHostileActor = -1;
    plot = 0;
    currentScriptEvent = 0;
    redirectedEvent = 0;
    reactionOverrideSet = 0;
    reactionOverrideValue = 0;
    groupId = -1;
    teamId = g_invalidTeamId;
    originalTeamId = g_invalidTeamId;
    immortal = 0;
    currentActionQueue = new CurrentActionQueue;
    commandResult = 0x80000000;
    active = 1;
    alwaysVisible = 0;
    animPlayFlag = 0;
    mapNoteVisibleAttribute.Set(false);
    eventScriptSet = 0;
    AddNamedMember(L"ID", &CGameObject_data);
    tagAttribute.value = &tagText;
    AddNamedMember(L"Tag", &tagAttribute);
    AddNamedMember(L"Name", &nameAttribute);
    AddNamedMember(L"WorldPositionX", &worldPositionX);
    AddNamedMember(L"WorldPositionY", &worldPositionY);
    AddNamedMember(L"WorldOrientationY", &worldOrientationY);
    AddNamedMember(L"MapNoteVisible", &mapNoteVisibleAttribute);
    manualPlacement = 0;
}

// FUNCTION: 0x0069A130
void CCObject::RunEventScript(int event_id)
{
    RunEventScript(reinterpret_cast<CScriptEvent *&>(event_id));
}

// FUNCTION: 0x0069A140
CCObject::~CCObject()
{
    unsigned int uStack_1c;
    unsigned int uVar4 = CGameObject_data.Get();
    CAmbientDialogManager::Get()->Clear(uVar4, false, 1);
    ((ObjectMap *)FloatyLayer::Get())->EraseAllWithValue(this);
    CClientExoApp *app = g_clientExoApp;
    if (app != 0)
    {
        AIMaster *ai = app->aiMaster;
        if (ai != 0)
        {
            CSCommandHandler *handler = ai->commandHandler;
            _ReadWriteBarrier();
            ChunkPool<Command> *pool = &handler->pool;
            _ReadWriteBarrier();
            static_cast<CommandPool *>(pool)->ReleaseQueue(&commandQueue);
            if (previousCommand != 0)
            {
                pool->Release(&previousCommand);
            }
        }
    }
    if (currentActionQueue != 0 && g_clientExoApp != 0 && g_clientExoApp->aiMaster != 0)
    {
        currentActionQueue->ReleaseSubActions();
        CurrentActionQueue *q = currentActionQueue;
        if (q != 0)
        {
            q->~CurrentActionQueue();
            ::operator delete(q);
        }
        currentActionQueue = 0;
    }
    DeleteAndClear(currentScriptEvent);
    DeleteAndClear(redirectedEvent);
    DeleteAndClear(animBase);
    SEffectsHolder::RemoveAllEffectsAndDropQuiet();
    if (effectList != 0)
    {
        delete effectList;
        effectList = 0;
    }
    if (projectileQueue != 0)
    {
        delete projectileQueue;
        projectileQueue = 0;
    }
    if (attachedToId != 0xffffffff)
    {
        CCObject *o = (CCObject *)GetObjectById(attachedToId);
        if (o != 0)
        {
            uStack_1c = CGameObject_data.Get();
            if (o->attachedIds.size() != 0)
            {
                o->attachedIds.RemoveValue(uStack_1c);
            }
        }
    }
    for (unsigned int i = 0; i < attachedIds.size(); i++)
    {
        CCObject *o = (CCObject *)GetObjectById(attachedIds[i]);
        if (o != 0)
        {
            o->attachedToId = 0xffffffff;
        }
    }
    if (g_clientExoApp != 0 && g_clientExoApp->aiMaster != 0)
    {
        if (registeredInWorld != 0)
        {
            g_clientExoApp->clientAIMaster->UnregisterObject(this);
            registeredInWorld = 0;
        }
        areaId = 0xffffffff;
        unsigned int aid = CGameObject_data.Get();
        CGameObjectArray *objects = g_clientExoApp->objectArray;
        objects->RemoveObject(aid);
    }
    while (animationRequestsOnce.size() != 0)
    {
        ::operator delete(animationRequestsOnce[animationRequestsOnce.size() - 1]);
        ((ECBase::ECDynArray<unsigned int> *)&animationRequestsOnce)->RemoveAt(animationRequestsOnce.size() - 1);
    }
    if (objectTimer != 0)
    {
        ObjectTimer *timer = objectTimer;
        ((Stub *)timer)->NoOp();
        ::operator delete(timer);
        objectTimer = 0;
    }
    unsigned int id2 = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(id2, true);
    SetSceneControlled(0);
}
