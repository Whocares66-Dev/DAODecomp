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

// The exe's layout: vptr only; vftable 5 slots (destructor, CanAcquire,
// TryAcquire, TryAcquireCommit, TryAcquireCancel; the four fold into
// Stub::ReturnTrue 0x004137C0).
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

    GEXPORT static bool AcquireMultipleObjects(GWaitable **waitList, UInt waitCount,
                                               UInt delay = GFC_WAIT_INFINITE); // 0x00417D20

    GEXPORT static SInt AcquireOneOfMultipleObjects(GWaitable **waitList, UInt waitCount, // 0x00417F10
                                                    UInt delay = GFC_WAIT_INFINITE);
};

class GDefaultAcquireInterface : public GAcquireInterface
{
  public:
    GEXPORT virtual ~GDefaultAcquireInterface()
    {
    }

    GEXPORT static GDefaultAcquireInterface *GetDefaultAcquireInterface(); // 0x00417290
};

// The exe's layout: GRefCountBaseImpl (0x10) + pHandlers at +0x10 = 0x14;
// vftable 3 slots (destructor, IsSignaled, GetAcquireInterface).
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

        GEXPORT void Release(); // 0x004176B0

        GEXPORT void CallWaitHandlers(); // 0x004175D0
    };

    HandlerArray *pHandlers;

  public:
    GWaitable(bool enable) throw(); // 0x00417550

    GWaitable(bool enable, GRefCountImpl *pnormalImpl, GRefCountImpl *pnullImpl = 0) throw();

    virtual ~GWaitable() throw(); // 0x004176F0

    GEXPORT void CallWaitHandlers(); // 0x00417690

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

    GEXPORT bool AddWaitHandler(WaitHandler handler, void *pdata);    // 0x004173C0
    GEXPORT bool RemoveWaitHandler(WaitHandler handler, void *pdata); // 0x00417420

    GEXPORT bool Wait(UInt delay = GFC_WAIT_INFINITE); // 0x00417BC0

    GEXPORT bool Acquire(UInt delay = GFC_WAIT_INFINITE); // 0x00418100

    GEXPORT virtual bool IsSignaled() const;

    GEXPORT virtual GAcquireInterface *GetAcquireInterface(); // 0x004172C0
};

class GMutexImpl;

// The exe's layout: GWaitable (0x14), GAcquireInterface vptr at +0x14, pImpl
// (GMutexImpl, gfx/GThreads_win32.h) at +0x18 = 0x1C.
class GMutex : public GWaitable, public GAcquireInterface
{
    friend class GWaitConditionImpl;
    friend class GMutexImpl;

    GMutexImpl *pImpl;

  public:
    GEXPORT GMutex(bool recursive = 1, bool multiWait = 0) throw(); // 0x00418220
    GEXPORT ~GMutex() throw();                                      // 0x004186D0

    GEXPORT void Lock();    // 0x00418270
    GEXPORT bool TryLock(); // 0x00418280
    GEXPORT void Unlock();  // 0x00418A90

    GEXPORT bool IsLockedByAnotherThread(); // 0x00418AA0

    GEXPORT virtual bool IsSignaled() const;                  // 0x00418290
    GEXPORT virtual GAcquireInterface *GetAcquireInterface(); // 0x00418AB0

    GEXPORT virtual bool CanAcquire();       // 0x00418AC0
    GEXPORT virtual bool TryAcquire();       // 0x004182A0
    GEXPORT virtual bool TryAcquireCommit(); // folded into 0x004137C0
    GEXPORT virtual bool TryAcquireCancel(); // 0x00418AD0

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

// The exe's layout: pImpl (GWaitConditionImpl, gfx/GThreads_win32.h) = 4.
class GWaitCondition
{
    friend class GWaitConditionImpl;

    GWaitConditionImpl *pImpl;

  public:
    GEXPORT GWaitCondition() throw();  // 0x004185B0
    GEXPORT ~GWaitCondition() throw(); // 0x00418710

    GEXPORT bool Wait(GMutex *pmutex, UInt delay = GFC_WAIT_INFINITE); // 0x004185E0

    GEXPORT void Notify(); // 0x004185F0

    GEXPORT void NotifyAll(); // 0x00418600
};

// The exe's layout: GWaitable (0x14), GAcquireInterface vptr +0x14, State
// +0x18, Temporary +0x19, StateMutex +0x1C, StateWaitCondition +0x38 = 0x3C.
class GEvent : public GWaitable, public GAcquireInterface
{

    volatile bool State;
    volatile bool Temporary;
    mutable GMutex StateMutex;
    GWaitCondition StateWaitCondition;

  public:
    GEXPORT GEvent(bool setInitially = 0, bool multiWait = 0) throw(); // 0x00417710
    GEXPORT ~GEvent() throw();                                         // 0x00417760

    GEXPORT bool Wait(UInt delay = GFC_WAIT_INFINITE); // 0x00416F50

    GEXPORT void SetEvent(); // 0x00418060

    GEXPORT void ResetEvent(); // 0x00416FD0

    GEXPORT void PulseEvent(); // 0x00417790

    GEXPORT virtual bool IsSignaled() const; // 0x00507270

    GEXPORT virtual GAcquireInterface *GetAcquireInterface(); // folded into 0x00417280

    GEXPORT virtual bool CanAcquire();
    GEXPORT virtual bool TryAcquire();       // 0x00416FF0
    GEXPORT virtual bool TryAcquireCommit(); // 0x00417000
    GEXPORT virtual bool TryAcquireCancel();
};

// The exe's layout: GWaitable (0x14), GAcquireInterface vptr +0x14, MaxValue
// +0x18, Value +0x1C, ValueMutex +0x20, ValueWaitCondition +0x3C = 0x40.
class GSemaphore : public GWaitable, public GAcquireInterface
{
  protected:
    SInt MaxValue;
    volatile SInt Value;
    mutable GMutex ValueMutex;
    GWaitCondition ValueWaitCondition;

  public:
    GEXPORT GSemaphore(SInt maxValue = 1, bool multiWait = 0); // 0x004177F0
    GEXPORT ~GSemaphore();                                     // 0x00417840

    SInt GetMaxValue() const;
    SInt GetValue() const;
    SInt GetAvailable() const; // 0x00417030

    GEXPORT bool ObtainSemaphore(SInt count = 1, UInt delay = GFC_WAIT_INFINITE); // 0x00417040

    GEXPORT bool ReleaseSemaphore(SInt count = 1); // 0x00417870

    GEXPORT SInt operator++(SInt); // 0x00417130
    GEXPORT SInt operator--(SInt); // 0x004178F0

    GEXPORT SInt operator+=(SInt count); // 0x00417180
    GEXPORT SInt operator-=(SInt count); // 0x00417950

    GEXPORT GWaitable *CreateWaitableIncrement(SInt count); // 0x00417A70

    GEXPORT virtual bool CanAcquire(); // 0x004171D0
    GEXPORT virtual bool TryAcquire(); // 0x004171F0
    GEXPORT virtual bool TryAcquireCommit();
    GEXPORT virtual bool TryAcquireCancel(); // 0x004179C0

    GEXPORT virtual bool IsSignaled() const;                  // 0x00417200
    GEXPORT virtual GAcquireInterface *GetAcquireInterface(); // 0x00417280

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

// The exe's layout: GWaitable (0x14), GAcquireInterface vptr +0x14,
// ThreadFlags +0x18, SuspendCount +0x1C, StackSize +0x20, ThreadHandle +0x24,
// ExitCode +0x28, Processor +0x2C, ThreadFunction +0x30, UserHandle +0x34 =
// 0x38; primary vftable 9 slots (destructor, IsSignaled, GetAcquireInterface,
// Run, OnExit, Start, Exit, Sleep, MSleep).
class GThread : public GWaitable, public GAcquireInterface
{
#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
    friend unsigned WINAPI GThread_Win32StartFn(GThread *pthread);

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

    void CleanupSystemThread(); // 0x00418630

#elif defined(GFC_OS_WII)
    OSThread ThreadHandle;
    void *Stack;
    jmp_buf ExitJmp;

#else
    pthread_t ThreadHandle;
#endif

    SInt ExitCode;

    SInt PRun(); // 0x00418BA0

    void FinishAndRelease(); // 0x00418B40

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

    explicit GEXPORT GThread(UPInt stackSize = 128 * 1024, int processor = -1) throw(); // 0x00418AE0

    GEXPORT GThread(ThreadFn threadFunction, void *userHandle = 0, UPInt stackSize = 128 * 1024,
                    int processor = -1, // 0x00418EE0
                    ThreadState initialState = NotRunning) throw();

    GEXPORT virtual ~GThread() throw(); // 0x00418730

    GEXPORT static void FinishAllThreads(); // 0x00418D40

    GEXPORT virtual SInt Run(); // 0x00418610

    GEXPORT virtual void OnExit(); // folded into 0x005BDCF0

    GEXPORT virtual bool Start(ThreadState initialState = Running); // 0x00418DC0

    GEXPORT virtual void Exit(SInt exitCode = 0); // 0x00418E80

    GEXPORT bool Suspend(); // 0x00418980

    GEXPORT bool Resume(); // 0x004188B0

    GEXPORT bool GetExitFlag() const;        // 0x00418760
    GEXPORT void SetExitFlag(bool exitFlag); // 0x00418950

    GEXPORT bool IsFinished() const; // 0x00418770

    GEXPORT bool IsSuspended() const; // 0x00418780

    GEXPORT ThreadState GetThreadState() const; // 0x00418790

    GEXPORT static int GetCPUCount(); // 0x00418680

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

    GEXPORT virtual bool Sleep(UInt secs); // 0x00418650

    GEXPORT virtual bool MSleep(UInt msecs); // 0x00418670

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
