namespace D3DDriver {

class D3DDevice {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* Slot7();
    virtual void Slot8();
};

class D3DGraphicsDriverManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual D3DDevice* Slot7();
    static D3DGraphicsDriverManager* Get();
};

}

namespace Multithreading {

class ThreadManager {
public:
    static ThreadManager* Get();
    void RequestShutdown();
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
    bool ShutdownSystems();
};

class ShutdownTask : public Multithreading::Task {
public:
    virtual void* GetName();
    virtual int Execute(float dt);
};

}

// FUNCTION: 0x00404F90
int Eclipse::ShutdownTask::Execute(float dt)
{
    if (D3DDriver::D3DGraphicsDriverManager::Get() != 0) {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->Slot7() != 0) {
            D3DDriver::D3DGraphicsDriverManager::Get()->Slot7()->Slot8();
        }
    }
    Eclipse::EclipseGame::Get()->ShutdownSystems();
    Multithreading::ThreadManager::Get()->RequestShutdown();
    delete (Multithreading::Task*)this;
    return 3;
}
