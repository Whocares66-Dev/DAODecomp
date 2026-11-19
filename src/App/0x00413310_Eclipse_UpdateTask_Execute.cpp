namespace Multithreading {

class ThreadManager {
public:
    static ThreadManager* Get();
    bool IsShuttingDown();
};

class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
};

}

namespace Eclipse {

class EclipseGame {
public:
    static EclipseGame* Get();
    bool Update();
};

class UpdateTask : public Multithreading::Task {
public:
    virtual void* GetName();
    virtual int Execute(float step);
    int pad4[5];
    unsigned char flag18;
};

}

// FUNCTION: 0x00413310
int Eclipse::UpdateTask::Execute(float step)
{
    if (Multithreading::ThreadManager::Get()->IsShuttingDown()) {
        return 4;
    }
    int result;
    if (this->flag18 == 1) {
        result = 4;
        delete this;
    } else {
        result = 2;
        bool updated = Eclipse::EclipseGame::Get()->Update();
        this->flag18 = updated ? 0 : 1;
    }
    return result;
}
