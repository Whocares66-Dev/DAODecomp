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

template <> std::list<unsigned int>::~list();
template <> __forceinline ECBase::ECDynArray<EventListenerEntry *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<AnimationRequest *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<EventListenerEntry *>::_Tidy();
template <> __declspec(nothrow) void std::vector<AnimationRequest *>::_Tidy();
template <> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
inline EffectsHolder::~EffectsHolder()
{
}
inline SEffectsHolder::~SEffectsHolder()
{
}

template <class T> __forceinline void DeleteAndClear(T *&ptr)
{
    if (ptr)
    {
        delete ptr;
        ptr = 0;
    }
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
            CommandPool *pool = &handler->pool;
            _ReadWriteBarrier();
            pool->ReleaseQueue(&commandQueue);
            if (previousCommand != 0)
            {
                pool->Release((void *)&previousCommand);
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
