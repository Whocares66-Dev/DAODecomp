#include <windows.h>

namespace Multithreading {
unsigned int GetCurrentThreadId();

class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Multithreading::Task * RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk4[5];
    Task(int kind);
};

class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

class KeyedEntryList {
public:
    static bool ReleaseIfListed(void* object);
};

class ModelBase {
public:
    virtual void unkVf0(int flags);
};

class ModelDeleteTask : public Multithreading::Task {
public:
    ModelDeleteTask(void* m) : Multithreading::Task(1), model(m) {}
    virtual int Execute(float unused);
    void* model;
    static void __stdcall Queue(void* model);
};

extern unsigned int __security_cookie;
extern int g_graphicsThreadId;

// FUNCTION: 0x00A67B00
void __stdcall ModelDeleteTask::Queue(void* model)
{
    if (!KeyedEntryList::ReleaseIfListed(model)) {
        if ((int)Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
            Multithreading::Task* task = new ModelDeleteTask(model);
            Multithreading::ThreadManager::Get()->QueueTask(task, 0);
            return;
        }
        if (model) {
            ((ModelBase*)model)->unkVf0(1);
        }
    }
}
