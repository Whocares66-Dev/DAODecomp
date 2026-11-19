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

class SplashSubobject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
};

extern unsigned char g_splashScreenActive;

class UpdateSplashScreenTask : public Multithreading::Task {
public:
    virtual int Execute(float dt);
    int pad4[5];
    SplashSubobject* splash;
};

// FUNCTION: 0x00401ED0
int UpdateSplashScreenTask::Execute(float dt)
{
    this->splash->Slot5();
    while (g_splashScreenActive != 0) {
        Multithreading::ThreadManager* tm = Multithreading::ThreadManager::Get();
        if (tm->IsShuttingDown()) {
            break;
        }
        this->splash->Slot6();
    }
    this->splash->Slot7();
    delete (Multithreading::Task*)this;
    return 3;
}
