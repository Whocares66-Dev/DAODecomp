#pragma once
#include "Multithreading/Task.h"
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
    virtual int Execute(float dt);
    VFXData data; // +0x18; total LoadVFXTask size is 0x30.
};
class CCVisualEffect;
class VfxManager {
public:
    CCVisualEffect* Find(unsigned int handle);  // 0x0079D780 (CCArea::StopVfxByKey 0x0067D1D3: one handle pushed, ecx = Get(); the result's vftable slot 77 is called)
    static VfxManager* Get();
    void LoadAndPlace(unsigned int* holder, void* descriptor, int crustTarget, float size);
    int Place(void* request, int a, int b, int c, int d, int e);  // 0x0079EDC0 (CCArea::CreateVisual 0x0067C0B9: six stack arguments, ecx = Get())
    void DestroyAllEffects();  // 0x0079E0B0 (GameModeLoading::ResetWorldForLoad 0x006C5E7F: no arguments, ecx = Get())
};

