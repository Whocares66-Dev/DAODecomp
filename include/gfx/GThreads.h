#ifndef INC_GTHREADS_H
#define INC_GTHREADS_H

#include "GTypes.h"
#include "GAtomic.h"
#include "GRefCount.h"
#include "GTLTypes.h"

#ifdef GFC_OS_WII
#include <setjmp.h>
#endif

#define GFC_WAIT_INFINITE 0xFFFFFFFF

#ifndef GFC_NO_THREADSUPPORT

class GWaitable;
class GAcquireInterface;
class GMutex;
class GWaitCondition;
class GEvent;
class GSemaphore;

#endif

#ifndef GFC_NO_THREADSUPPORT

class GAcquireInterface
{
  public:
    GEXPORT virtual ~GAcquireInterface()
    {
    }

    GEXPORT virtual bool CanAcquire();

    GEXPORT virtual bool TryAcquire();

    GEXPORT virtual bool TryAcquireCommit();

    GEXPORT virtual bool TryAcquireCancel();

    GEXPORT static bool AcquireMultipleObjects(GWaitable **waitList, UInt waitCount, UInt delay = GFC_WAIT_INFINITE);

    GEXPORT static SInt AcquireOneOfMultipleObjects(GWaitable **waitList, UInt waitCount,
                                                    UInt delay = GFC_WAIT_INFINITE);
};

class GDefaultAcquireInterface : public GAcquireInterface
{
  public:
    GEXPORT virtual ~GDefaultAcquireInterface()
    {
    }

    GEXPORT static GDefaultAcquireInterface *GetDefaultAcquireInterface();
};

class GWaitable : public GRefCountBase<GWaitable>
{
  public:
    typedef void (*WaitHandler)(void *pdata);

  protected:
    class HandlerStruct
    {
      public:
        WaitHandler Handler;
        void *pUserData;

        HandlerStruct()
        {
            Handler = 0;
            pUserData = 0;
        }

        HandlerStruct(WaitHandler hArg, void *pdArg)
        {
            Handler = hArg;
            pUserData = pdArg;
        }
        HandlerStruct(const HandlerStruct &srcArg)
        {
            Handler = srcArg.Handler;
            pUserData = srcArg.pUserData;
        }

        HandlerStruct &operator=(const HandlerStruct &srcArg)
        {
            Handler = srcArg.Handler;
            pUserData = srcArg.pUserData;
            return *this;
        }

        bool operator==(const HandlerStruct &srcArg)
        {
            return (Handler == srcArg.Handler) && (pUserData == srcArg.pUserData);
        }
    };

    struct HandlerArray : public GNewOverrideBase
    {
        GAtomicInt<SInt32> RefCount;
        GTL::garray<HandlerStruct> Handlers;
        GLock HandlersLock;

        HandlerArray()
        {
            RefCount.Value = 1;
        }

        void AddRef()
        {
            RefCount++;
        }

        GEXPORT void Release();

        GEXPORT void CallWaitHandlers();
    };

    HandlerArray *pHandlers;

  public:
    GWaitable(bool enable) throw();

    GWaitable(bool enable, GRefCountImpl *pnormalImpl, GRefCountImpl *pnullImpl = 0) throw();

    virtual ~GWaitable() throw();

    GEXPORT void CallWaitHandlers();

    class CallableHandlers
    {
        friend class GWaitable;
        GPtr<HandlerArray> pArray;

      public:
        CallableHandlers()
        {
        }

        inline void CallWaitHandlers()
        {
            if (pArray)
                pArray->CallWaitHandlers();
        }
    };

    inline void GetCallableHandlers(CallableHandlers *phArg)
    {
        if (pHandlers)
            phArg->pArray = pHandlers;
    }

    GEXPORT bool AddWaitHandler(WaitHandler handler, void *pdata);
    GEXPORT bool RemoveWaitHandler(WaitHandler handler, void *pdata);

    GEXPORT bool Wait(UInt delay = GFC_WAIT_INFINITE);

    GEXPORT bool Acquire(UInt delay = GFC_WAIT_INFINITE);

    GEXPORT virtual bool IsSignaled() const;

    GEXPORT virtual GAcquireInterface *GetAcquireInterface();
};

class GMutexImpl;

class GMutex : public GWaitable, public GAcquireInterface
{
    friend class GWaitConditionImpl;
    friend class GMutexImpl;

    GMutexImpl *pImpl;

  public:
    GEXPORT GMutex(bool recursive = 1, bool multiWait = 0) throw();
    GEXPORT ~GMutex() throw();

    GEXPORT void Lock();
    GEXPORT bool TryLock();
    GEXPORT void Unlock();

    GEXPORT bool IsLockedByAnotherThread();

    GEXPORT virtual bool IsSignaled() const;
    GEXPORT virtual GAcquireInterface *GetAcquireInterface();

    GEXPORT virtual bool CanAcquire();
    GEXPORT virtual bool TryAcquire();
    GEXPORT virtual bool TryAcquireCommit();
    GEXPORT virtual bool TryAcquireCancel();

    class Locker
    {
      public:
        GMutex *pMutex;
        Locker(GMutex *mutexArg)
        {
            pMutex = mutexArg;
            pMutex->Lock();
        }
        ~Locker()
        {
            pMutex->Unlock();
        }
    };
};

class GWaitConditionImpl;

class GWaitCondition
{
    friend class GWaitConditionImpl;

    GWaitConditionImpl *pImpl;

  public:
    GEXPORT GWaitCondition() throw();
    GEXPORT ~GWaitCondition() throw();

    GEXPORT bool Wait(GMutex *pmutex, UInt delay = GFC_WAIT_INFINITE);

    GEXPORT void Notify();

    GEXPORT void NotifyAll();
};

class GEvent : public GWaitable, public GAcquireInterface
{

    volatile bool State;
    volatile bool Temporary;
    mutable GMutex StateMutex;
    GWaitCondition StateWaitCondition;

  public:
    GEXPORT GEvent(bool setInitially = 0, bool multiWait = 0) throw();
    GEXPORT ~GEvent() throw();

    GEXPORT bool Wait(UInt delay = GFC_WAIT_INFINITE);

    GEXPORT void SetEvent();

    GEXPORT void ResetEvent();

    GEXPORT void PulseEvent();

    GEXPORT virtual bool IsSignaled() const;

    GEXPORT virtual GAcquireInterface *GetAcquireInterface();

    GEXPORT virtual bool CanAcquire();
    GEXPORT virtual bool TryAcquire();
    GEXPORT virtual bool TryAcquireCommit();
    GEXPORT virtual bool TryAcquireCancel();
};

class GSemaphore : public GWaitable, public GAcquireInterface
{
  protected:
    SInt MaxValue;
    volatile SInt Value;
    mutable GMutex ValueMutex;
    GWaitCondition ValueWaitCondition;

  public:
    GEXPORT GSemaphore(SInt maxValue = 1, bool multiWait = 0);
    GEXPORT ~GSemaphore();

    SInt GetMaxValue() const;
    SInt GetValue() const;
    SInt GetAvailable() const;

    GEXPORT bool ObtainSemaphore(SInt count = 1, UInt delay = GFC_WAIT_INFINITE);

    GEXPORT bool ReleaseSemaphore(SInt count = 1);

    GEXPORT SInt operator++(SInt);
    GEXPORT SInt operator--(SInt);

    GEXPORT SInt operator+=(SInt count);
    GEXPORT SInt operator-=(SInt count);

    GEXPORT GWaitable *CreateWaitableIncrement(SInt count);

    GEXPORT virtual bool CanAcquire();
    GEXPORT virtual bool TryAcquire();
    GEXPORT virtual bool TryAcquireCommit();
    GEXPORT virtual bool TryAcquireCancel();

    GEXPORT virtual bool IsSignaled() const;
    GEXPORT virtual GAcquireInterface *GetAcquireInterface();

    class Locker
    {
      public:
        GSemaphore *pSemaphore;
        SInt Count;
        Locker(GSemaphore *semaphoreArg, SInt countArg = 1)
        {
            pSemaphore = semaphoreArg;
            Count = countArg;
            pSemaphore->ObtainSemaphore(countArg);
        }
        ~Locker()
        {
            pSemaphore->ReleaseSemaphore(Count);
        }
    };
};

#define GFC_THREAD_STARTED 0x01

#define GFC_THREAD_FINISHED 0x02

#define GFC_THREAD_START_SUSPENDED 0x08

#define GFC_THREAD_EXIT 0x10

class GThread : public GWaitable, public GAcquireInterface
{
#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
    friend unsigned WINAPI GThread_Win32StartFn(void *pthread);

#elif defined(GFC_OS_WII)
    friend void *GThread_PthreadStartFn(void *phandle);

#else
    friend void *GThread_PthreadStartFn(void *phandle);

    static int InitAttr;
    static pthread_attr_t Attr;
#endif

  protected:
    GAtomicInt<UInt32> ThreadFlags;
    GAtomicInt<SInt32> SuspendCount;
    UPInt StackSize;

#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
    void *ThreadHandle;

    void CleanupSystemThread();

#elif defined(GFC_OS_WII)
    OSThread ThreadHandle;
    void *Stack;
    jmp_buf ExitJmp;

#else
    pthread_t ThreadHandle;
#endif

    SInt ExitCode;

    SInt PRun();

    void FinishAndRelease();

    GThread(const GThread &sourceArg) : GWaitable(1)
    {
        GUNUSED(sourceArg);
    }

    int Processor;

  public:
    typedef SInt (*ThreadFn)(GThread *pthread, void *h);

    ThreadFn ThreadFunction;

    void *UserHandle;

    enum ThreadState
    {
        NotRunning = 0,
        Running = 1,
        Suspended = 2
    };

    explicit GEXPORT GThread(UPInt stackSize = 128 * 1024, int processor = -1) throw();

    GEXPORT GThread(ThreadFn threadFunction, void *userHandle = 0, UPInt stackSize = 128 * 1024, int processor = -1,
                    ThreadState initialState = NotRunning) throw();

    GEXPORT virtual ~GThread() throw();

    GEXPORT static void FinishAllThreads();

    GEXPORT virtual SInt Run();

    GEXPORT virtual void OnExit();

    GEXPORT virtual bool Start(ThreadState initialState = Running);

    GEXPORT virtual void Exit(SInt exitCode = 0);

    GEXPORT bool Suspend();

    GEXPORT bool Resume();

    GEXPORT bool GetExitFlag() const;
    GEXPORT void SetExitFlag(bool exitFlag);

    GEXPORT bool IsFinished() const;

    GEXPORT bool IsSuspended() const;

    GEXPORT ThreadState GetThreadState() const;

    GEXPORT static int GetCPUCount();

    GINLINE SInt GetExitCode() const
    {
        return ExitCode;
    }

#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
    GINLINE void *GetOSHandle() const
    {
        return ThreadHandle;
    }

#elif defined(GFC_OS_WII)
    GINLINE OSThread *GetOSHandle() const
    {
        return const_cast<OSThread *>(&ThreadHandle);
    }

#else
    GINLINE pthread_t GetOSHandle() const
    {
        return ThreadHandle;
    }
#endif

    GEXPORT virtual bool Sleep(UInt secs);

    GEXPORT virtual bool MSleep(UInt msecs);

    virtual bool IsSignaled() const
    {
        return (ThreadFlags & GFC_THREAD_FINISHED) != 0;
    }

    virtual GAcquireInterface *GetAcquireInterface()
    {
        return this;
    }

    virtual bool CanAcquire()
    {
        return IsSignaled();
    }
    virtual bool TryAcquire()
    {
        return IsSignaled();
    }
};

#endif

#endif
