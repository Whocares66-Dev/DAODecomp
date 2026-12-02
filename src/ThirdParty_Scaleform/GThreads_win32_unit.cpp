// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMutex_AreadyLockedAcquireInterface.h"
#include "gfx/GThreads.h"

#ifndef GFC_NO_THREADSUPPORT

#include <process.h>

class GLock;
class GMutex;
class GWaitCondition;

bool GMutex_AreadyLockedAcquireInterface::CanAcquire()
{
    return 1;
}
// FUNCTION: 0x00418130
bool GMutex_AreadyLockedAcquireInterface::TryAcquire()
{
    return pMutex->TryAcquire();
}
// FUNCTION: 0x00418140
bool GMutex_AreadyLockedAcquireInterface::TryAcquireCommit()
{
    return pMutex->TryAcquireCommit();
}
// FUNCTION: 0x00418150
bool GMutex_AreadyLockedAcquireInterface::TryAcquireCancel()
{
    return pMutex->TryAcquireCancel();
}

class GMutexImpl : public GNewOverrideBase
{

    HANDLE hMutexOrSemaphore;
    bool Recursive;
    volatile UInt LockCount;

    GMutex_AreadyLockedAcquireInterface AreadyLockedAcquire;

    friend class GWaitConditionImpl;

  public:
    GMutexImpl(GMutex *pmutex, bool recursive = 1);
    ~GMutexImpl();

    void Lock();
    bool TryLock();
    void Unlock(GMutex *pmutex);

    bool IsLockedByAnotherThread(GMutex *pmutex);
    bool IsSignaled() const;
    GAcquireInterface *GetAcquireInterface(GMutex *pmutex);
};

// FUNCTION: 0x00418160
GMutexImpl::GMutexImpl(GMutex *mutexArg, bool recursiveArg)
{
    AreadyLockedAcquire.pMutex = mutexArg;
    Recursive = recursiveArg;
    LockCount = 0;
    hMutexOrSemaphore = Recursive ? CreateMutex(NULL, 0, NULL) : CreateSemaphore(NULL, 1, 1, NULL);
}
// FUNCTION: 0x004181B0
GMutexImpl::~GMutexImpl()
{
    CloseHandle(hMutexOrSemaphore);
}

// FUNCTION: 0x004181D0
void GMutexImpl::Lock()
{
    if (::WaitForSingleObject(hMutexOrSemaphore, INFINITE) != WAIT_OBJECT_0)
        return;
    LockCount++;
}

// FUNCTION: 0x004181F0
bool GMutexImpl::TryLock()
{
    DWORD retVar;
    if ((retVar = ::WaitForSingleObject(hMutexOrSemaphore, 0)) != WAIT_OBJECT_0)
        return 0;
    LockCount++;
    return 1;
}

// FUNCTION: 0x004189B0
void GMutexImpl::Unlock(GMutex *mutexArg)
{
    UInt lockCountVar;
    LockCount--;
    lockCountVar = LockCount;

    GMutex::CallableHandlers handlersVar;
    mutexArg->GetCallableHandlers(&handlersVar);

    if ((Recursive ? ReleaseMutex(hMutexOrSemaphore) : ReleaseSemaphore(hMutexOrSemaphore, 1, NULL)) != 0)
    {

        if (lockCountVar == 0)
            handlersVar.CallWaitHandlers();
    }
}

// FUNCTION: 0x00418A20
bool GMutexImpl::IsLockedByAnotherThread(GMutex *mutexArg)
{

    if (LockCount == 0)
        return 0;
    if (!TryLock())
        return 1;
    Unlock(mutexArg);
    return 0;
}

// FUNCTION: 0x00418210
bool GMutexImpl::IsSignaled() const
{
    return LockCount == 0;
}

// FUNCTION: 0x00418A50
GAcquireInterface *GMutexImpl::GetAcquireInterface(GMutex *mutexArg)
{

    if (LockCount && !IsLockedByAnotherThread(mutexArg))
        return &AreadyLockedAcquire;

    return mutexArg;
}

// FUNCTION: 0x00418220
GMutex::GMutex(bool recursiveArg, bool multiWaitArg) throw() : GWaitable(multiWaitArg)
{

    pImpl = new GMutexImpl(this, recursiveArg);
}
// FUNCTION: 0x004186D0
GMutex::~GMutex() throw()
{
    delete pImpl;
}

// FUNCTION: 0x00418270
void GMutex::Lock()
{
    pImpl->Lock();
}
// FUNCTION: 0x00418280
bool GMutex::TryLock()
{
    return pImpl->TryLock();
}
// FUNCTION: 0x00418A90
void GMutex::Unlock()
{
    pImpl->Unlock(this);
}
// FUNCTION: 0x00418AA0
bool GMutex::IsLockedByAnotherThread()
{
    return pImpl->IsLockedByAnotherThread(this);
}
// FUNCTION: 0x00418290
bool GMutex::IsSignaled() const
{
    return pImpl->IsSignaled();
}

// FUNCTION: 0x00418AB0
GAcquireInterface *GMutex::GetAcquireInterface()
{
    return pImpl->GetAcquireInterface(this);
}

// FUNCTION: 0x00418AC0
bool GMutex::CanAcquire()
{
    return !IsLockedByAnotherThread();
}
// FUNCTION: 0x004182A0
bool GMutex::TryAcquire()
{
    return TryLock();
}
bool GMutex::TryAcquireCommit()
{
    return 1;
}
// FUNCTION: 0x00418AD0
bool GMutex::TryAcquireCancel()
{
    Unlock();
    return 1;
}

class GWaitConditionImpl : public GNewOverrideBase
{

    struct EventPoolEntry : public GNewOverrideBase
    {
        HANDLE hEvent;
        EventPoolEntry *pNext;
        EventPoolEntry *pPrev;
    };

    GLock WaitQueueLoc;

    EventPoolEntry *pFreeEventList;

    EventPoolEntry *pQueueHead;
    EventPoolEntry *pQueueTail;

    EventPoolEntry *GetNewEvent();
    void ReleaseEvent(EventPoolEntry *pevent);

    void QueuePush(EventPoolEntry *pentry);
    EventPoolEntry *QueuePop();
    void QueueFindAndRemove(EventPoolEntry *pentry);

  public:
    GWaitConditionImpl();
    ~GWaitConditionImpl();

    bool Wait(GMutex *pmutex, UInt delay = GFC_WAIT_INFINITE);

    void Notify();

    void NotifyAll();
};

// FUNCTION: 0x004182B0
GWaitConditionImpl::GWaitConditionImpl()
{
    pFreeEventList = 0;
    pQueueHead = pQueueTail = 0;
}

// FUNCTION: 0x004182E0
GWaitConditionImpl::~GWaitConditionImpl()
{

    EventPoolEntry *pVar = pFreeEventList;
    EventPoolEntry *entryVar;

    while (pVar)
    {

        entryVar = pVar;
        pVar = pVar->pNext;

        ::CloseHandle(entryVar->hEvent);
        delete entryVar;
    }

    pFreeEventList = 0;
    pQueueHead = pQueueTail = 0;
}

// FUNCTION: 0x00418320
GWaitConditionImpl::EventPoolEntry *GWaitConditionImpl::GetNewEvent()
{
    EventPoolEntry *entryVar;

    if (pFreeEventList)
    {
        entryVar = pFreeEventList;
        pFreeEventList = pFreeEventList->pNext;
    }
    else
    {

        entryVar = new EventPoolEntry;
        entryVar->pNext = 0;
        entryVar->pPrev = 0;

        entryVar->hEvent = ::CreateEvent(NULL, TRUE, 0, NULL);
    }

    return entryVar;
}

// FUNCTION: 0x00418360
void GWaitConditionImpl::ReleaseEvent(EventPoolEntry *eventArg)
{

    ::ResetEvent(eventArg->hEvent);

    eventArg->pNext = pFreeEventList;
    eventArg->pPrev = 0;
    pFreeEventList = eventArg;
}

// FUNCTION: 0x00418390
void GWaitConditionImpl::QueuePush(EventPoolEntry *entryArg)
{

    if (pQueueTail)
    {
        entryArg->pPrev = pQueueTail;
        pQueueTail->pNext = entryArg;
        entryArg->pNext = 0;
        pQueueTail = entryArg;
    }
    else
    {

        entryArg->pNext = entryArg->pPrev = 0;
        pQueueHead = pQueueTail = entryArg;
    }
}

// FUNCTION: 0x004183D0
GWaitConditionImpl::EventPoolEntry *GWaitConditionImpl::QueuePop()
{
    EventPoolEntry *entryVar = pQueueHead;

    if (entryVar)
    {

        if (pQueueHead->pNext)
        {
            pQueueHead = entryVar->pNext;
            pQueueHead->pPrev = 0;
        }
        else
        {

            pQueueTail = pQueueHead = 0;
        }
    }
    return entryVar;
}

// FUNCTION: 0x00418400
void GWaitConditionImpl::QueueFindAndRemove(EventPoolEntry *entryArg)
{

    EventPoolEntry *pVar = pQueueHead;

    while (pVar)
    {

        if (pVar == entryArg)
        {

            if (entryArg->pPrev)
                entryArg->pPrev->pNext = entryArg->pNext;
            else
                pQueueHead = entryArg->pNext;

            if (entryArg->pNext)
                entryArg->pNext->pPrev = entryArg->pPrev;
            else
                pQueueTail = entryArg->pPrev;

            return;
        }

        pVar = pVar->pNext;
    }
}

// FUNCTION: 0x00418450
bool GWaitConditionImpl::Wait(GMutex *mutexArg, UInt delayArg)
{
    bool resultVar = 0;
    UInt iVar;
    UInt lockCountVar = mutexArg->pImpl->LockCount;
    EventPoolEntry *entryVar;

    if (lockCountVar == 0)
        return 0;

    WaitQueueLoc.Lock();
    QueuePush(entryVar = GetNewEvent());
    WaitQueueLoc.Unlock();

    if (mutexArg->pImpl->Recursive)
    {

        mutexArg->pImpl->LockCount = 0;
        for (iVar = 0; iVar < lockCountVar; iVar++)
            ::ReleaseMutex(mutexArg->pImpl->hMutexOrSemaphore);

        mutexArg->CallWaitHandlers();
    }
    else
    {
        mutexArg->pImpl->LockCount = 0;
        ::ReleaseSemaphore(mutexArg->pImpl->hMutexOrSemaphore, 1, NULL);
        mutexArg->CallWaitHandlers();
    }

    DWORD waitResultVar =
        ::WaitForSingleObject(entryVar->hEvent, (delayArg == GFC_WAIT_INFINITE) ? INFINITE : delayArg);

    WaitQueueLoc.Lock();
    switch (waitResultVar)
    {
    case WAIT_ABANDONED:
    case WAIT_OBJECT_0:
        resultVar = 1;

        ReleaseEvent(entryVar);
        break;
    default:

        QueueFindAndRemove(entryVar);
        ReleaseEvent(entryVar);
    }
    WaitQueueLoc.Unlock();

    for (iVar = 0; iVar < lockCountVar; iVar++)
        mutexArg->Lock();

    return resultVar;
}

// FUNCTION: 0x00418540
void GWaitConditionImpl::Notify()
{
    GLock::Locker lockVar(&WaitQueueLoc);

    EventPoolEntry *entryVar = QueuePop();
    if (entryVar)
        ::SetEvent(entryVar->hEvent);
}

// FUNCTION: 0x00418570
void GWaitConditionImpl::NotifyAll()
{
    GLock::Locker lockVar(&WaitQueueLoc);

    EventPoolEntry *entryVar = QueuePop();
    while (entryVar)
    {
        ::SetEvent(entryVar->hEvent);
        entryVar = QueuePop();
    }
}

// FUNCTION: 0x004185B0
GWaitCondition::GWaitCondition() throw()
{
    pImpl = new GWaitConditionImpl;
}
// FUNCTION: 0x00418710
GWaitCondition::~GWaitCondition() throw()
{
    delete pImpl;
}

// FUNCTION: 0x004185E0
bool GWaitCondition::Wait(GMutex *mutexArg, UInt delayArg)
{
    return pImpl->Wait(mutexArg, delayArg);
}

// FUNCTION: 0x004185F0
void GWaitCondition::Notify()
{
    pImpl->Notify();
}
// FUNCTION: 0x00418600
void GWaitCondition::NotifyAll()
{
    pImpl->NotifyAll();
}

// FUNCTION: 0x00418AE0
GThread::GThread(UPInt stackSizeArg, int rocessorArg) throw() : GWaitable(1)
{

    ThreadFlags = 0;
    ThreadHandle = 0;
    ExitCode = 0;
    SuspendCount = 0;
    StackSize = stackSizeArg;
    Processor = rocessorArg;

    ThreadFunction = 0;
    UserHandle = 0;
}

// FUNCTION: 0x00418EE0
GThread::GThread(GThread::ThreadFn threadFunctionArg, void *userHandleArg, UPInt stackSizeArg, int rocessorArg,
                 GThread::ThreadState initialStateArg) throw()
    : GWaitable(1)
{

    ThreadFlags = 0;
    ThreadHandle = 0;
    ExitCode = 0;
    SuspendCount = 0;
    StackSize = stackSizeArg;
    Processor = rocessorArg;

    ThreadFunction = threadFunctionArg;
    UserHandle = userHandleArg;

    if (initialStateArg != NotRunning)
        Start(initialStateArg);
}

// FUNCTION: 0x00418730
GThread::~GThread() throw()
{

    CleanupSystemThread();
    ThreadHandle = 0;
}

// FUNCTION: 0x00418610
SInt GThread::Run()
{

    return (ThreadFunction) ? ThreadFunction(this, UserHandle) : 0;
}
void GThread::OnExit()
{
}

// FUNCTION: 0x00418B40
void GThread::FinishAndRelease()
{

    CallableHandlers handlersVar;
    GetCallableHandlers(&handlersVar);

    ThreadFlags &= (UInt32) ~(GFC_THREAD_STARTED);
    ThreadFlags |= GFC_THREAD_FINISHED;

    Release();

    handlersVar.CallWaitHandlers();
}

class GThreadList : public GNewOverrideBase
{

    struct ThreadHashOp
    {
        size_t operator()(const GThread *trArg)
        {
            return (((size_t)trArg) >> 6) ^ (size_t)trArg;
        }
    };

    GTL::ghash_set<GThread *, ThreadHashOp> ThreadSet;
    GMutex ThreadMutex;
    GWaitCondition ThreadsEmpty;

    DWORD RootThreadId;

    static GThreadList *volatile pRunningThreads;

    void addThread(GThread *threadArg)
    {
        GMutex::Locker lockVar(&ThreadMutex);
        ThreadSet.add(threadArg);
    }

    void removeThread(GThread *threadArg)
    {
        GMutex::Locker lockVar(&ThreadMutex);
        ThreadSet.remove(threadArg);
        if (ThreadSet.size() == 0)
            ThreadsEmpty.Notify();
    }

    void finishAllThreads()
    {

        GASSERT(GetCurrentThreadId() == RootThreadId);

        GMutex::Locker lockVar(&ThreadMutex);
        while (ThreadSet.size() != 0)
            ThreadsEmpty.Wait(&ThreadMutex);
    }

  public:
    GThreadList()
    {
        RootThreadId = GetCurrentThreadId();
    }
    ~GThreadList()
    {
    }

    static void AddRunningThread(GThread *threadArg)
    {

        if (!pRunningThreads)
        {
            pRunningThreads = new GThreadList;
            GASSERT(pRunningThreads);
        }
        pRunningThreads->addThread(threadArg);
    }

    static void RemoveRunningThread(GThread *threadArg)
    {
        GASSERT(pRunningThreads);
        pRunningThreads->removeThread(threadArg);
    }

    static void FinishAllThreads()
    {

        if (pRunningThreads)
        {
            pRunningThreads->finishAllThreads();
            delete pRunningThreads;
            pRunningThreads = 0;
        }
    }
};

GThreadList *volatile GThreadList::pRunningThreads = 0;

// FUNCTION: 0x00418D40
void GThread::FinishAllThreads()
{
    GThreadList::FinishAllThreads();
}

// FUNCTION: 0x00418BA0
SInt GThread::PRun()
{

    if (ThreadFlags & GFC_THREAD_START_SUSPENDED)
    {
        Suspend();
        ThreadFlags &= (UInt32)~GFC_THREAD_START_SUSPENDED;
    }

    ExitCode = Run();
    return ExitCode;
}

// FUNCTION: 0x00418760
bool GThread::GetExitFlag() const
{
    return (ThreadFlags & GFC_THREAD_EXIT) != 0;
}

// FUNCTION: 0x00418950
void GThread::SetExitFlag(bool exitFlagArg)
{

    if (exitFlagArg)
        ThreadFlags |= GFC_THREAD_EXIT;
    else
        ThreadFlags &= (UInt32)~GFC_THREAD_EXIT;
}

// FUNCTION: 0x00418770
bool GThread::IsFinished() const
{
    return (ThreadFlags & GFC_THREAD_FINISHED) != 0;
}

// FUNCTION: 0x00418780
bool GThread::IsSuspended() const
{
    return SuspendCount > 0;
}

// FUNCTION: 0x00418790
GThread::ThreadState GThread::GetThreadState() const
{
    if (IsSuspended())
        return Suspended;
    if (ThreadFlags & GFC_THREAD_STARTED)
        return Running;
    return NotRunning;
}

// FUNCTION: 0x00418D50
unsigned WINAPI GThread_Win32StartFn(void *handleArg)
{
    GThread *threadVar = (GThread *)handleArg;
    if (threadVar->Processor != -1)
    {
#if defined(GFC_OS_XBOX360)
        DWORD retVar = XSetThreadProcessor(GetCurrentThread(), threadVar->Processor);
        GFC_DEBUG_ERROR(retVar == (DWORD)-1, "Could not set hardware processor for the thread");
        GUNUSED(retVar);
#elif defined(GFC_OS_WIN32)
        DWORD_PTR retVar = SetThreadAffinityMask(GetCurrentThread(), (DWORD)threadVar->Processor);
        GFC_DEBUG_ERROR(retVar == 0, "Could not set hardware processor for the thread");
        GUNUSED(retVar);
#endif
    }
    DWORD resultVar = threadVar->PRun();

    threadVar->FinishAndRelease();

    GThreadList::RemoveRunningThread(threadVar);
    return (unsigned)resultVar;
}

// FUNCTION: 0x00418DC0
bool GThread::Start(ThreadState initialStateArg)
{
    if (initialStateArg == NotRunning)
        return 0;

    if ((GetThreadState() != NotRunning) && !Wait())
        return 0;

    CleanupSystemThread();

    AddRef();
    GThreadList::AddRunningThread(this);

    ExitCode = 0;
    SuspendCount = 0;
    ThreadFlags = (initialStateArg == Running) ? 0 : GFC_THREAD_START_SUSPENDED;
    ThreadHandle = (HANDLE)_beginthreadex(0, (unsigned)StackSize, GThread_Win32StartFn, this, 0, 0);

    if (ThreadHandle == 0)
    {
        ThreadFlags = 0;
        Release();
        GThreadList::RemoveRunningThread(this);
        return 0;
    }

    return 1;
}

// FUNCTION: 0x00418980
bool GThread::Suspend()
{

    if (!(ThreadFlags & GFC_THREAD_STARTED))
        return 0;

    if (::SuspendThread(ThreadHandle) != 0xFFFFFFFF)
    {
        SuspendCount++;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x004188B0
bool GThread::Resume()
{

    if (!(ThreadFlags & GFC_THREAD_STARTED))
        return 0;

    SInt32 oldCountVar = SuspendCount.ExchangeAdd_Acquire(-1);
    if (oldCountVar >= 1)
    {
        if (oldCountVar == 1)
        {
            if (::ResumeThread(ThreadHandle) != 0xFFFFFFFF)
                return 1;
        }
        else
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00418E80
void GThread::Exit(SInt exitCodeArg)
{

    OnExit();

    FinishAndRelease();
    GThreadList::RemoveRunningThread(this);

    _endthreadex((unsigned)exitCodeArg);
}

// FUNCTION: 0x00418630
void GThread::CleanupSystemThread()
{
    if (ThreadHandle != 0)
    {
        ::CloseHandle(ThreadHandle);
        ThreadHandle = 0;
    }
}

// FUNCTION: 0x00418650
bool GThread::Sleep(UInt secsArg)
{
    ::Sleep(secsArg * 1000);
    return 1;
}
// FUNCTION: 0x00418670
bool GThread::MSleep(UInt msecsArg)
{
    ::Sleep(msecsArg);
    return 1;
}

// FUNCTION: 0x00418680
int GThread::GetCPUCount()
{
#if defined(GFC_OS_WIN32)
    SYSTEM_INFO sysInfoVar;
    GetSystemInfo(&sysInfoVar);
    return (int)sysInfoVar.dwNumberOfProcessors;
#elif defined(GFC_OS_XBOX)
    return 1;
#elif defined(GFC_OS_XBOX360)
    return 6;
#endif
}

#endif

// Instances and in-class members the exe emits out of line from this file.
// FUNCTION: 0x004186A0 ghash_set<GThread *,GThreadList::ThreadHashOp>::size
// FUNCTION: 0x004188F0 GAtomicInt<unsigned long>::operator&=
// FUNCTION: 0x00418920 GAtomicInt<unsigned long>::operator|=
// FUNCTION: 0x00418BD0 GThreadList::finishAllThreads
// FUNCTION: 0x00418C10 GThreadList::AddRunningThread
// FUNCTION: 0x00418C90 GThreadList::RemoveRunningThread
// FUNCTION: 0x00418CE0 GThreadList::FinishAllThreads
