namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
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

struct VFXBuffer {
    int a;
    int b;
    int c;
    ~VFXBuffer();
};

class __declspec(novtable) LoadVFXTask : public Multithreading::Task {
public:
    LoadVFXTask(unsigned int handle, float scale);
    virtual ~LoadVFXTask();
    virtual int Execute(float unused);
    int handle;
    VFXBuffer buffer;
};

// FUNCTION: 0x0079D3C0
LoadVFXTask::~LoadVFXTask() {
}
