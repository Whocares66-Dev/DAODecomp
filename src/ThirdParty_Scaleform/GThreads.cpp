// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// The platform-independent half of the threading kernel: waitables with their
// handler lists, the acquire interfaces, events and semaphores.
#include "gfx/GThreads.h"
#include <windows.h>
#include "gfx/GTimer.h"
#include "GSemaphoreWaitableIncrement.h"

// FUNCTION: 0x00416D60 GLock::Locker::~Locker

// FUNCTION: 0x00416D70 GNewOverrideBase::operator delete

// FUNCTION: 0x00416D80 GRefCountBaseImpl::operator new

// The compiler's array destructor helper and the vector deleting destructor of
// GDefaultAcquireInterface (compiled without /EHsc, 93B -> 96B aligned).
// FUNCTION: 0x00416DA0 `vector destructor iterator'

// FUNCTION: 0x00416DE0 GDefaultAcquireInterface::`vector deleting destructor'

// *** GWaitable

// The acquire interfaces of a wait list, in place for up to 32 objects.
struct GAcquireInterface_AcquireList
{
    GAcquireInterface **pList;
    GAcquireInterface *StaticList[32];

    GAcquireInterface_AcquireList(GWaitable **pwaitList, UInt waitCount);
    ~GAcquireInterface_AcquireList()
    {
        if (pList != StaticList)
            GFREE(pList);
    }
};

// FUNCTION: 0x00417290
GDefaultAcquireInterface *GDefaultAcquireInterface::GetDefaultAcquireInterface()
{
    static GDefaultAcquireInterface s_instance;
    return &s_instance;
}

// FUNCTION: 0x004172C0
GAcquireInterface *GWaitable::GetAcquireInterface()
{
    return GDefaultAcquireInterface::GetDefaultAcquireInterface();
}

// FUNCTION: 0x00416E40
GAcquireInterface_AcquireList::GAcquireInterface_AcquireList(GWaitable **pwaitList, UInt waitCount)
{
    pList = waitCount > 32 ? (GAcquireInterface **)GALLOC(waitCount * sizeof(GAcquireInterface *)) : StaticList;
    for (UInt i = 0; i < waitCount; i++)
        pList[i] = pwaitList[i]->GetAcquireInterface();
}

bool GAcquireInterface::TryAcquire()
{
    return true;
}

bool GAcquireInterface::TryAcquireCommit()
{
    return true;
}

bool GAcquireInterface::TryAcquireCancel()
{
    return true;
}

// Acquires all or nothing: on a failure, cancels the acquisitions made so far.
// FUNCTION: 0x00416E90
bool GAcquireInterface_TryAcquireAll(GAcquireInterface **pacquireList, UInt waitCount)
{
    UInt i = 0;
    for (; i < waitCount; i++)
    {
        if (!pacquireList[i]->TryAcquire())
            break;
    }
    if (i == waitCount)
    {
        for (i = 0; i < waitCount; i++)
            pacquireList[i]->TryAcquireCommit();
        return 1;
    }
    while (i > 0)
        pacquireList[--i]->TryAcquireCancel();
    return 0;
}

// Acquires the first object that can be: returns its index, or -1.
// FUNCTION: 0x00416F00
SInt GAcquireInterface_TryAcquireOne(GWaitable **pwaitList, UInt waitCount)
{
    for (UInt i = 0; i < waitCount; i++)
    {
        GAcquireInterface *acquire = pwaitList[i]->GetAcquireInterface();
        if (acquire->TryAcquire())
        {
            acquire->TryAcquireCommit();
            return i;
        }
    }
    return -1;
}

// FUNCTION: 0x00416F50
bool GEvent::Wait(UInt delay)
{
    StateMutex.Lock();
    if (delay)
    {
        if (delay != GFC_WAIT_INFINITE)
        {
            if (!State)
                StateWaitCondition.Wait(&StateMutex, delay);
        }
        else
        {
            while (!State)
                StateWaitCondition.Wait(&StateMutex, GFC_WAIT_INFINITE);
        }
    }
    bool state = State;
    // A pulse signals one wait only.
    if (Temporary)
    {
        Temporary = false;
        State = false;
    }
    StateMutex.Unlock();
    return state;
}

// FUNCTION: 0x00416FD0
void GEvent::ResetEvent()
{
    StateMutex.Lock();
    State = false;
    Temporary = false;
    StateMutex.Unlock();
}

// The exe serves these four and GWaitable::IsSignaled with one function (Stub::ReturnTrue 0x004137C0, folded).
bool GWaitable::IsSignaled() const
{
    return true;
}

// FUNCTION: 0x00416FF0
bool GEvent::TryAcquire()
{
    return IsSignaled();
}

// FUNCTION: 0x00417000
bool GEvent::TryAcquireCommit()
{
    StateMutex.Lock();
    if (Temporary)
    {
        Temporary = false;
        State = false;
    }
    StateMutex.Unlock();
    return 1;
}

// FUNCTION: 0x00417030
SInt GSemaphore::GetAvailable() const
{
    return MaxValue - Value;
}

// What a single-object wait hands its handler: the waitable and the event to
// pulse once it is signaled.
struct GWaitable_SingleWaitData
{
    GWaitable *pWaitable;
    GEvent *pEvent;
};

// FUNCTION: 0x00417040
bool GSemaphore::ObtainSemaphore(SInt count, UInt delay)
{
    if (count > MaxValue)
        return false;
    ValueMutex.Lock();
    if (Value + count <= MaxValue)
    {
        Value += count;
        ValueMutex.Unlock();
        return true;
    }
    if (delay)
    {
        if (delay == GFC_WAIT_INFINITE)
        {
            if (Value + count > MaxValue)
                do
                {
                    ValueWaitCondition.Wait(&ValueMutex, GFC_WAIT_INFINITE);
                } while (Value + count > MaxValue);
        }
        else
        {
            UInt64 start = GTimer::GetTicks();
            bool waited = ValueWaitCondition.Wait(&ValueMutex, delay);
            while (waited)
            {
                if (Value + count <= MaxValue)
                    goto obtained;
                UInt elapsed = (UInt)(GTimer::GetTicks() - start);
                if (elapsed >= delay)
                    break;
                waited = ValueWaitCondition.Wait(&ValueMutex, delay - elapsed);
            }
            ValueMutex.Unlock();
            return false;
        }
    obtained:
        Value += count;
        ValueMutex.Unlock();
        return true;
    }
    ValueMutex.Unlock();
    return false;
}

// FUNCTION: 0x00417130
SInt GSemaphore::operator++(SInt)
{
    ValueMutex.Lock();
    while (Value >= MaxValue)
        ValueWaitCondition.Wait(&ValueMutex, GFC_WAIT_INFINITE);
    ++Value;
    SInt value = Value;
    ValueMutex.Unlock();
    return value;
}

// FUNCTION: 0x00417180
SInt GSemaphore::operator+=(SInt count)
{
    ValueMutex.Lock();
    while (Value + count > MaxValue)
        ValueWaitCondition.Wait(&ValueMutex, GFC_WAIT_INFINITE);
    Value += count;
    SInt value = Value;
    ValueMutex.Unlock();
    return value;
}

bool GAcquireInterface::CanAcquire()
{
    return true;
}

// *** Acquire interfaces

bool GEvent::CanAcquire()
{
    return IsSignaled();
}

// FUNCTION: 0x004171D0
bool GSemaphore::CanAcquire()
{
    return GetAvailable() > 0;
}

// The atexit destructor thunk of the function-local static is its own COMDAT,
// selected by demangled name.
// FUNCTION: 0x00AD52C0 `GDefaultAcquireInterface::GetDefaultAcquireInterface'::`2'::`dynamic atexit destructor for 's_instance''

// The objects of a multiple wait, the event their handlers pulse, and the
// acquire interfaces the handlers test.
struct GAcquireInterface_AcquireDesc
{
    GWaitable **pWaitList;
    UInt WaitCount;
    GEvent *pEvent;
    GAcquireInterface **pAcquireList;

    bool AddHandlers(GWaitable::WaitHandler handler);
    void RemoveHandlers(GWaitable::WaitHandler handler);
};

// FUNCTION: 0x004171F0
bool GSemaphore::TryAcquire()
{
    return ObtainSemaphore(1, 0);
}

// FUNCTION: 0x00417200
bool GSemaphore::IsSignaled() const
{
    return GetAvailable() > 0;
}

// FUNCTION: 0x00417210
bool GSemaphoreWaitableIncrement::CanAcquire()
{
    if (!pSemaphore)
        return 0;
    return pSemaphore->GetAvailable() >= Count;
}

// FUNCTION: 0x00417230
bool GSemaphoreWaitableIncrement::TryAcquire()
{
    if (!pSemaphore)
        return 0;
    return pSemaphore->ObtainSemaphore(Count, 0);
}

bool GSemaphore::TryAcquireCommit()
{
    return 1;
}

// FUNCTION: 0x00417250
bool GSemaphoreWaitableIncrement::TryAcquireCommit()
{
    return pSemaphore ? true : false;
}

// FUNCTION: 0x00417260
bool GSemaphoreWaitableIncrement::IsSignaled() const
{
    if (!pSemaphore)
        return 0;
    return pSemaphore->GetAvailable() >= Count;
}

// The exe folds this with GSemaphore::GetAcquireInterface (0x00417280).
GAcquireInterface *GEvent::GetAcquireInterface()
{
    return this;
}

// FUNCTION: 0x00417280
GAcquireInterface *GSemaphore::GetAcquireInterface()
{
    return this;
}

// The exe folds this with GSemaphore::GetAcquireInterface (0x00417280).
GAcquireInterface *GSemaphoreWaitableIncrement::GetAcquireInterface()
{
    return this;
}

// *** GEvent

// FUNCTION: 0x004172D0 garray<GWaitable::HandlerStruct>::resize_impl

// FUNCTION: 0x00417370 garray_base<GWaitable::HandlerStruct,garray<GWaitable::HandlerStruct>>::operator=

// FUNCTION: 0x004173C0
bool GWaitable::AddWaitHandler(WaitHandler handler, void *pdata)
{
    HandlerArray *handlers = pHandlers;
    if (!handlers)
        return 0;
    handlers->HandlersLock.Lock();
    pHandlers->Handlers.push_back(HandlerStruct(handler, pdata));
    handlers->HandlersLock.Unlock();
    return 1;
}

// FUNCTION: 0x00417420
bool GWaitable::RemoveWaitHandler(WaitHandler handler, void *pdata)
{
    if (!pHandlers)
        return 0;
    GLock *lock = &pHandlers->HandlersLock;
    bool removed = 0;
    lock->Lock();
    HandlerArray *handlers = pHandlers;
    for (UInt i = 0; i < handlers->Handlers.size(); i++)
    {
        if (handlers->Handlers[i] == HandlerStruct(handler, pdata))
        {
            handlers->Handlers.remove(i);
            removed = 1;
            break;
        }
    }
    lock->Unlock();
    return removed;
}

// FUNCTION: 0x004174D0
bool GAcquireInterface_AcquireDesc::AddHandlers(GWaitable::WaitHandler handler)
{
    for (UInt i = 0; i < WaitCount; i++)
    {
        if (!pWaitList[i]->AddWaitHandler(handler, this))
        {
            while (i > 0)
                pWaitList[--i]->RemoveWaitHandler(handler, this);
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x00417520
void GAcquireInterface_AcquireDesc::RemoveHandlers(GWaitable::WaitHandler handler)
{
    for (UInt i = 0; i < WaitCount; i++)
        pWaitList[i]->RemoveWaitHandler(handler, this);
}

// FUNCTION: 0x00417550
GWaitable::GWaitable(bool enable) throw()
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    HandlerArray *handlers;
    if (enable)
    {
        handlers = new HandlerArray;
    }
    else
    {
        handlers = 0;
    }
    pHandlers = handlers;
    if (handlers)
    {
        handlers->Handlers.set_size_policy(GTL::garray<HandlerStruct>::Buffer_NoClear);
    }
}

// FUNCTION: 0x004175D0
void GWaitable::HandlerArray::CallWaitHandlers()
{
    GLock::Locker lock(&HandlersLock);
    if (Handlers.size() == 0)
        return;
    if (Handlers.size() == 1)
    {
        Handlers[0].Handler(Handlers[0].pUserData);
    }
    else
    {
        // Call a copy: a handler may add or remove handlers.
        GTL::garray<HandlerStruct> handlers(Handlers);
        for (UInt i = 0; i < handlers.size(); i++)
            handlers[i].Handler(handlers[i].pUserData);
    }
}

// FUNCTION: 0x00417690
void GWaitable::CallWaitHandlers()
{
    if (pHandlers)
        pHandlers->CallWaitHandlers();
}

bool GEvent::TryAcquireCancel()
{
    return 1;
}

// *** GSemaphore

// Passes a change of the semaphore on to the increment's own handlers.
// FUNCTION: 0x004176A0
void GSemaphoreWaitableIncrement_SemaphoreHandler(void *pdata)
{
    ((GSemaphoreWaitableIncrement *)pdata)->CallWaitHandlers();
}

// FUNCTION: 0x00417BA0
void GWaitable_SingleWaitHandler(void *pdata)
{
    GWaitable_SingleWaitData *data = (GWaitable_SingleWaitData *)pdata;
    if (data->pWaitable->IsSignaled())
        data->pEvent->PulseEvent();
}

// FUNCTION: 0x00417BC0
bool GWaitable::Wait(UInt timeout)
{
    if (IsSignaled())
        return true;
    if (!timeout)
        return false;

    GEvent event(false, false);
    GWaitable_SingleWaitData context = {this, &event};
    if (!AddWaitHandler(GWaitable_SingleWaitHandler, &context))
        return false;
    if (IsSignaled())
    {
        RemoveWaitHandler(GWaitable_SingleWaitHandler, &context);
        return true;
    }

    bool result = false;
    UInt64 start = 0;
    UInt remaining = timeout;
    if (timeout != GFC_WAIT_INFINITE)
        start = GTimer::GetTicks();
    while (event.Wait(remaining))
    {
        if (IsSignaled())
        {
            result = true;
            break;
        }

        if (timeout != GFC_WAIT_INFINITE)
        {
            UInt elapsed = UInt(GTimer::GetTicks() - start);
            if (elapsed >= timeout)
                break;
            remaining = timeout - elapsed;
        }
    }

    RemoveWaitHandler(GWaitable_SingleWaitHandler, &context);
    return result;
}

// Pulses the event once every object can be acquired.
// FUNCTION: 0x00417CE0
void GAcquireInterface_MultipleWaitHandler(void *pdata)
{
    GAcquireInterface_AcquireDesc *desc = (GAcquireInterface_AcquireDesc *)pdata;
    for (UInt i = 0; i < desc->WaitCount; i++)
    {
        if (!desc->pAcquireList[i]->CanAcquire())
            return;
    }
    desc->pEvent->PulseEvent();
}

// FUNCTION: 0x00417D20
bool GAcquireInterface::AcquireMultipleObjects(GWaitable **pwaitList, UInt waitCount, UInt delay)
{
    GAcquireInterface_AcquireList acquireList(pwaitList, waitCount);
    if (GAcquireInterface_TryAcquireAll(acquireList.pList, waitCount))
        return 1;
    if (!delay)
        return 0;

    GEvent event(false, false);
    GAcquireInterface_AcquireDesc desc = {pwaitList, waitCount, &event, acquireList.pList};
    if (!desc.AddHandlers(GAcquireInterface_MultipleWaitHandler))
        return 0;
    if (GAcquireInterface_TryAcquireAll(acquireList.pList, waitCount))
    {
        desc.RemoveHandlers(GAcquireInterface_MultipleWaitHandler);
        return 1;
    }

    bool result = 0;
    UInt64 start = 0;
    UInt remaining = delay;
    if (delay != GFC_WAIT_INFINITE)
        start = GTimer::GetTicks();
    while (event.Wait(remaining))
    {
        if (GAcquireInterface_TryAcquireAll(acquireList.pList, waitCount))
        {
            result = 1;
            break;
        }
        if (delay != GFC_WAIT_INFINITE)
        {
            UInt elapsed = (UInt)(GTimer::GetTicks() - start);
            if (elapsed >= delay)
                break;
            remaining = delay - elapsed;
        }
    }
    desc.RemoveHandlers(GAcquireInterface_MultipleWaitHandler);
    return result;
}

// Pulses the event once any one object can be acquired.
// FUNCTION: 0x00417ED0
void GAcquireInterface_OneOfMultipleWaitHandler(void *pdata)
{
    GAcquireInterface_AcquireDesc *desc = (GAcquireInterface_AcquireDesc *)pdata;
    for (UInt i = 0; i < desc->WaitCount; i++)
    {
        if (desc->pWaitList[i]->GetAcquireInterface()->CanAcquire())
        {
            desc->pEvent->PulseEvent();
            return;
        }
    }
}

// FUNCTION: 0x00417F10
SInt GAcquireInterface::AcquireOneOfMultipleObjects(GWaitable **pwaitList, UInt waitCount, UInt delay)
{
    SInt result = GAcquireInterface_TryAcquireOne(pwaitList, waitCount);
    if (result != -1)
        return result;
    if (!delay)
        return -1;

    GEvent event(false, false);
    GAcquireInterface_AcquireDesc desc = {pwaitList, waitCount, &event, 0};
    if (!desc.AddHandlers(GAcquireInterface_OneOfMultipleWaitHandler))
        return 0;
    result = GAcquireInterface_TryAcquireOne(pwaitList, waitCount);
    if (result != -1)
    {
        desc.RemoveHandlers(GAcquireInterface_OneOfMultipleWaitHandler);
        return result;
    }

    UInt64 start = 0;
    UInt remaining = delay;
    if (delay != GFC_WAIT_INFINITE)
        start = GTimer::GetTicks();
    result = GAcquireInterface_TryAcquireOne(pwaitList, waitCount);
    if (result == -1 && event.Wait(delay))
    {
        do
        {
            result = GAcquireInterface_TryAcquireOne(pwaitList, waitCount);
            if (result != -1)
                break;
            if (delay != GFC_WAIT_INFINITE)
            {
                UInt elapsed = (UInt)(GTimer::GetTicks() - start);
                if (elapsed >= delay)
                    break;
                remaining = delay - elapsed;
            }
        } while (event.Wait(remaining));
    }
    desc.RemoveHandlers(GAcquireInterface_OneOfMultipleWaitHandler);
    return result;
}

// FUNCTION: 0x00418060
void GEvent::SetEvent()
{
    StateMutex.Lock();
    State = true;
    Temporary = false;
    StateWaitCondition.NotifyAll();
    HandlerArray *handlers = pHandlers;
    HandlerArray *held = 0;
    if (handlers)
    {
        handlers->AddRef();
        held = handlers;
    }
    StateMutex.Unlock();
    if (held)
    {
        held->CallWaitHandlers();
        held->Release();
    }
}

// FUNCTION: 0x004176B0
void GWaitable::HandlerArray::Release()
{
    if (--RefCount == 0)
        delete this;
}

SInt GSemaphore::GetMaxValue() const
{
    return MaxValue;
}

SInt GSemaphore::GetValue() const
{
    return Value;
}

// FUNCTION: 0x004176F0
GWaitable::~GWaitable() throw()
{
    if (pHandlers)
        pHandlers->Release();
}

// FUNCTION: 0x00417710
GEvent::GEvent(bool setInitially, bool multiWait) throw()
    : GWaitable(multiWait), StateMutex(true, false), StateWaitCondition()
{
    State = setInitially;
    Temporary = 0;
}

// FUNCTION: 0x00417760
GEvent::~GEvent() throw()
{
}

// FUNCTION: 0x00417790
void GEvent::PulseEvent()
{
    StateMutex.Lock();
    State = true;
    Temporary = true;
    StateWaitCondition.Notify();
    HandlerArray *handlers = pHandlers;
    HandlerArray *held = 0;
    if (handlers)
    {
        handlers->AddRef();
        held = handlers;
    }
    StateMutex.Unlock();
    if (held)
    {
        held->CallWaitHandlers();
        held->Release();
    }
}

// FUNCTION: 0x004177F0
GSemaphore::GSemaphore(SInt maxValue, bool multiWait) : GWaitable(multiWait), ValueMutex(true, false)
{
    MaxValue = maxValue;
    Value = 0;
}

// FUNCTION: 0x00417840
GSemaphore::~GSemaphore()
{
}

// FUNCTION: 0x00417870
bool GSemaphore::ReleaseSemaphore(SInt count)
{
    if (count != 0)
    {
        ValueMutex.Lock();
        if (Value - count >= 0)
            Value -= count;
        else
            Value = 0;
        if (count == 1)
            ValueWaitCondition.Notify();
        else
            ValueWaitCondition.NotifyAll();
        HandlerArray *handlers = pHandlers;
        HandlerArray *held = 0;
        if (handlers)
        {
            handlers->AddRef();
            held = handlers;
        }
        ValueMutex.Unlock();
        if (held)
        {
            held->CallWaitHandlers();
            held->Release();
        }
    }
    return true;
}

// FUNCTION: 0x004178F0
SInt GSemaphore::operator--(SInt)
{
    ValueMutex.Lock();
    if (Value > 0)
        --Value;
    ValueWaitCondition.Notify();
    HandlerArray *handlers = pHandlers;
    HandlerArray *held = 0;
    if (handlers)
    {
        handlers->AddRef();
        held = handlers;
    }
    ValueMutex.Unlock();
    if (held)
        held->CallWaitHandlers();
    SInt val = Value;
    if (held)
        held->Release();
    return val;
}

// FUNCTION: 0x00417950
SInt GSemaphore::operator-=(SInt count)
{
    ValueMutex.Lock();
    if (Value - count >= 0)
        Value -= count;
    else
        Value = 0;
    ValueWaitCondition.NotifyAll();
    HandlerArray *handlers = pHandlers;
    HandlerArray *held = 0;
    if (handlers)
    {
        handlers->AddRef();
        held = handlers;
    }
    ValueMutex.Unlock();
    if (held)
        held->CallWaitHandlers();
    SInt val = Value;
    if (held)
        held->Release();
    return val;
}

// FUNCTION: 0x004179C0
bool GSemaphore::TryAcquireCancel()
{
    return ReleaseSemaphore(1);
}

// FUNCTION: 0x004179D0
GSemaphoreWaitableIncrement::GSemaphoreWaitableIncrement(GSemaphore *psemaphore, SInt count) throw()
    : GWaitable(1), pSemaphore(psemaphore), Count(count)
{
    psemaphore->AddWaitHandler(GSemaphoreWaitableIncrement_SemaphoreHandler, this);
}

// FUNCTION: 0x00417A20
GSemaphoreWaitableIncrement::~GSemaphoreWaitableIncrement() throw()
{
    pSemaphore->RemoveWaitHandler(GSemaphoreWaitableIncrement_SemaphoreHandler, this);
}

// *** GSemaphoreWaitableIncrement

// FUNCTION: 0x00417A50
bool GSemaphoreWaitableIncrement::TryAcquireCancel()
{
    if (!pSemaphore)
        return 0;
    return pSemaphore->ReleaseSemaphore(Count);
}

// FUNCTION: 0x00417A70
GWaitable *GSemaphore::CreateWaitableIncrement(SInt count)
{
    return new GSemaphoreWaitableIncrement(this, count);
}

// FUNCTION: 0x00417AB0 GEvent::`vector deleting destructor'

// FUNCTION: 0x00417B20 GSemaphore::`vector deleting destructor'

// FUNCTION: 0x00417B80 GWaitable::`scalar deleting destructor'

// FUNCTION: 0x004180C0 GSemaphoreWaitableIncrement::`scalar deleting destructor'

// FUNCTION: 0x00418100
bool GWaitable::Acquire(UInt delay)
{
    GWaitable *waitable = this;
    return GAcquireInterface::AcquireOneOfMultipleObjects(&waitable, 1, delay) == 0;
}

// FUNCTION: 0x00507270
bool GEvent::IsSignaled() const
{
    return State;
}
