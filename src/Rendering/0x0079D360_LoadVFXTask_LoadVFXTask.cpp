namespace Multithreading {
class Task {
public:
    Task(int kind);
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

struct VFXParams {
    int a;
    int b;
    int c;
    int d;
};

struct VFXData {
    int handle;
    int a;
    int b;
    float c;
    int d;
    float s;
    VFXData() : c(1.0f), b(-1), a(0), d(0) {}
};

class LoadVFXTask : public Multithreading::Task {
public:
    LoadVFXTask(unsigned int handle, const VFXParams* params, float scale);
    virtual ~LoadVFXTask();
    virtual int Execute(float unused);
    VFXData data;
};

// FUNCTION: 0x0079D360
LoadVFXTask::LoadVFXTask(unsigned int handle, const VFXParams* params, float scale)
    : Multithreading::Task(5)
{
    data.handle = handle;
    data.a = params->a;
    data.b = params->b;
    *(int*)&data.c = params->c;
    data.d = params->d;
    data.s = scale;
}
