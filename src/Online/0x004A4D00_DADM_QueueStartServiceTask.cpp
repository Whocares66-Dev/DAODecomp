class EclipseGame;

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

class OnlineFeatures {
public:
    char pad[0x6d2c];
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class StartDADMServiceTask : public Multithreading::Task {
public:
    StartDADMServiceTask(int* feat) : Multithreading::Task(4)
    {
        unk18 = feat;
        unk1C = 0;
    }
    int* unk18;
    unsigned char unk1C;
};

class DADM {
public:
    bool QueueStartServiceTask();
};

// FUNCTION: 0x004A4D00
bool DADM::QueueStartServiceTask()
{
    bool ok = false;
    Multithreading::Task* task = 0;
    if (EclipseGame::Get() != 0) {
        EclipseGame* g = EclipseGame::Get();
        OnlineFeatures* f = g->GetOnlineFeatures();
        int* edi = (int*)((char*)f + 0x6d2c);
        if (edi != 0) {
            StartDADMServiceTask* t = new StartDADMServiceTask(edi);
            Multithreading::ThreadManager::Get()->QueueTask(t, task);
            ok = true;
        }
    }
    return ok;
}
