namespace Multithreading {
unsigned int GetCurrentThreadId();
class Task;
class Event {
public:
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
    bool Reset();
    bool Wait(unsigned int timeoutMs);
};
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace ECMemory {
unsigned int GetCurrentPoolId();
}

namespace Stub {
int ReturnMaxInt();
}

extern unsigned int g_graphicsThreadId;

namespace GraphicsStructures {
class ConstructMergeObjectTask {
public:
    ConstructMergeObjectTask();
    virtual ~ConstructMergeObjectTask();
    void Reset(void* event, void* partNames, void* name, int limit, int pool, int w0, int w1, int w2);
    int unk04[5];
    void* field18;
    int unk1C[14];
};

namespace Graphics {
class IGraphicsStructuresManager {
public:
};
}

class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int *a, unsigned int *b);
    virtual void * CreateObjectFromArgs(void*name, void*name2, int a, int b, int c, void*name3, void*variant);
    virtual void * CreateObject(void*objectParams);
    virtual void * CreateObjectDirect(void*name, void*objectName, int a3, int pool, int w1, int w2, int w3, void*replaceNode, void*variant, void*lightmaps);
    virtual void * CreateCrustObject(void*name, void*name2, int a3, int a4, int a5, int a6);
    virtual void * CreateCrustObjectDirect(void*name, void*effectName, void*target, int a4, int pool, int w1, int w2, int w3);
    virtual void * CreatePolygonObject(void*points, unsigned int count, int a, int b);
    virtual void RegisterObject(void*object);
    virtual void UnregisterObject(void*object);
    virtual void * FindByName(void*name);
    virtual void * CreateMergeObject(void*a, void*b, int c, int d, int e);
    virtual void * CreateMergeObjectDirect(void*partNames, void*objectName, int a3, int pool, int w1, int w2, int w3);
};
}

// FUNCTION: 0x005771B0
void * GraphicsStructures::GraphicsStructuresManager::CreateMergeObject(void* a, void* b, int c, int d, int e)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructMergeObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, a, b, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task*)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return s_task.field18;
    }
    return this->CreateMergeObjectDirect(a, b, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
}
