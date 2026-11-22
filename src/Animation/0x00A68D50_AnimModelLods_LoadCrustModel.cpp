#include "Graphics.h"  // verified class header (tools/adopt.py)
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual void* CreateModelNode(int a, int b, void* t, int c, int d, int e);
};
}
extern Eclipse::IGraphicsInternal* g_graphics;

struct LodOwner {
    char pad[0x150];
    int level;
};

class AnimModelLods {
public:
    LodOwner* owner;
    char pad0[0x4];
    void* pendingModel;
    void ReleaseCurrentLod();
    bool ActivatePendingModel(int mode, int level);
    bool LoadCrustModel(int a, int b, int c, int d, int e, void* crustTarget);
};

// FUNCTION: 0x00A68D50
bool AnimModelLods::LoadCrustModel(int a, int b, int c, int d, int e, void* crustTarget)
{
    ReleaseCurrentLod();
    pendingModel = g_graphics->CreateModelNode(a, b, crustTarget, c, d, e);
    ActivatePendingModel(0, owner->level);
    return true;
}
