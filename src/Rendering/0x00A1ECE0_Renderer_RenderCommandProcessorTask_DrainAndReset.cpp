namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* Get();
    bool IsShuttingDown();
};
void Yield();
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
protected:
    int unk4[5];
};
}

namespace Renderer {
struct GraphicsCommandRing {
    char pad0[0x600000];
    unsigned readCursor;
    unsigned writeCursor;
    unsigned pad1[1];
    unsigned freeBytes;
    volatile int pendingCommands;
};

struct ThreadedGraphicsDriver {
    int pad0[2];
    GraphicsCommandRing* commandRing;
};

class RenderCommandProcessorTask : public Multithreading::Task {
public:
    RenderCommandProcessorTask(ThreadedGraphicsDriver* threadedDriver);
    virtual int Execute(float unused);
    void* wrappedDriver;
    ThreadedGraphicsDriver* threadedDriver;
    void DrainAndReset();
};
}

// FUNCTION: 0x00A1ECE0
void Renderer::RenderCommandProcessorTask::DrainAndReset()
{
    Renderer::GraphicsCommandRing* ring = this->threadedDriver->commandRing;
    while (ring->pendingCommands > 0) {
        Multithreading::ThreadManager* tm = Multithreading::ThreadManager::Get();
        if (tm->IsShuttingDown())
            return;
        Multithreading::Yield();
    }
    ring->writeCursor = (unsigned)ring;
    ring->readCursor = (unsigned)ring;
    ring->freeBytes = 0x600000;
}
