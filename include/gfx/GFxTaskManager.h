#ifndef INC_GFxTaskManager_H
#define INC_GFxTaskManager_H

#include "GTypes.h"
#include "GRefCount.h"

#include "GFxLoader.h"

class GFxTask : public GRefCountBase<GFxTask>
{
  public:
    enum TaskType
    {

        Type_Computation = 0x00010000,

        Type_IO = 0x00020000,

        Type_Mask = 0x00FF0000,
    };

    enum TaskId
    {
        Id_Unknown = Type_Computation | 1,

        Id_MovieDataLoad = Type_IO | 1,
        Id_MovieImageLoad = Type_IO | 2,
        Id_MovieBind = Type_IO | 3,
    };

    enum TaskState
    {
        State_Idle,
        State_Pending,
        State_Running,
        State_Abandoned,

        State_Finished,
    };

  protected:
    TaskId ThisTaskId;
    volatile TaskState CurrentState;

  public:
    __forceinline GFxTask(TaskId idArg = Id_Unknown) : ThisTaskId(idArg), CurrentState(State_Idle)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }

    virtual ~GFxTask()
    {
    }

    inline TaskId GetTaskId() const
    {
        return ThisTaskId;
    }
    inline TaskType GetTaskType() const
    {
        return (TaskType)(GetTaskId() & Type_Mask);
    }
    inline TaskState GetTaskState() const
    {
        return CurrentState;
    }

    virtual void Execute() = 0;

    virtual void OnAbandon(bool startedArg)
    {
        GUNUSED(startedArg);
    }
};

class GFxTaskManager : public GFxState
{
  public:
    GFxTaskManager() : GFxState(State_TaskManager)
    {
    }

    virtual ~GFxTaskManager()
    {
    }

    virtual bool AddTask(GFxTask *ptask) = 0;

    virtual bool AbandonTask(GFxTask *ptask) = 0;

    virtual void RequestShutdown() = 0;
};

inline void GFxSharedState::SetTaskManager(GFxTaskManager *trArg)
{
    SetState(GFxState::State_TaskManager, trArg);
}
inline GPtr<GFxTaskManager> GFxSharedState::GetTaskManager() const
{
    return *(GFxTaskManager *)GetStateAddRef(GFxState::State_TaskManager);
}

#ifndef GFC_NO_THREADSUPPORT

class GFxThreadedTaskManagerImpl;
class GFxThreadedTaskManager : public GFxTaskManager
{
  public:
    GFxThreadedTaskManager(UPInt stackSize = 128 * 1024);
    ~GFxThreadedTaskManager();

    bool AddWorkerThreads(UInt taskMask, UInt count, UPInt stackSize = 128 * 1024, int processor = -1);

    bool AddTask(GFxTask *ptask);
    bool AbandonTask(GFxTask *ptask);
    void RequestShutdown();

  private:
    GFxThreadedTaskManagerImpl *pImpl;
    UPInt ThreadStackSize;
};

#endif

#endif
