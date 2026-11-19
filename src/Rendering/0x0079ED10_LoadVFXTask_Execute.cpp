namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};
}

struct VFXData {
    int handle;
    int a;
    int b;
    float c;
    int d;
    float s;
};

class VfxManager {
public:
    static VfxManager* Get();
    void LoadAndPlace(unsigned int* holder, void* descriptor, int crustTarget, float size);
};

class LoadVFXTask : public Multithreading::Task {
public:
    virtual ~LoadVFXTask();
    virtual int Execute(float unused);
    VFXData data;
};

// FUNCTION: 0x0079ED10
int LoadVFXTask::Execute(float unused)
{
    VfxManager::Get()->LoadAndPlace((unsigned int*)&data.handle, &data.a, 0, data.s);
    delete this;
    return 3;
}
