#pragma once
namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk04, unk08, unk0C, unk10, unk14; // Task occupies 0x18 bytes.
};
}
struct VFXParams { int a, b, c, d; };
struct VFXBuffer { int a, b, c; ~VFXBuffer(); };
struct VFXData {
    int handle;
    int a;
    int b;
    float c;
    int d;
    float s;
    VFXData() : c(1.0f), b(-1), a(0), d(0) {}
    ~VFXData() { reinterpret_cast<VFXBuffer*>(&a)->~VFXBuffer(); }
};
class LoadVFXTask : public Multithreading::Task {
public:
    LoadVFXTask(unsigned int handle, const VFXParams* params, float scale);
    virtual ~LoadVFXTask();
    virtual int Execute(float unused);
    VFXData data; // +0x18; total LoadVFXTask size is 0x30.
};
class VfxManager {
public:
    static VfxManager* Get();
    void LoadAndPlace(unsigned int* holder, void* descriptor, int crustTarget, float size);
};

