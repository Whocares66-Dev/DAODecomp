extern unsigned int g_graphicsThreadId;

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace Stub {
int __cdecl ReturnMaxInt();
}

namespace Multithreading {
unsigned int GetCurrentThreadId();

class Task {
public:
    int pad0[1];
};

class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};

class Event {
public:
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
    bool Reset();
    bool Wait(unsigned int timeoutMs);
};
}

namespace GraphicsStructures {
class ConstructObjectTask {
public:
    ConstructObjectTask();
    virtual ~ConstructObjectTask();
    void Reset(void* event, void* params, int word, int pool);
    int pad0[5];
    void* result18;
};

class GraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
    virtual void* CreateObjectFromArgs(void* name, void* name2, int a, int b, int c, void* name3, void* variant);
    virtual void* CreateObject(void* objectParams);
    virtual void* CreateObjectDirect(void* name, void* objectName, int a3, int pool, int w1, int w2, int w3, void* replaceNode, void* variant, void* lightmaps);
};
}

// FUNCTION: 0x00578340
void* GraphicsStructures::GraphicsStructuresManager::CreateObject(void* objectParams)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, objectParams, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task*)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return s_task.result18;
    }
    char* o = (char*)objectParams;
    return this->CreateObjectDirect(objectParams, o + 0x1c, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(),
                                    *(int*)(o + 0x38), *(int*)(o + 0x3c), *(int*)(o + 0x40),
                                    o + 0x44, o + 0x60, o + 0x7c);
}
