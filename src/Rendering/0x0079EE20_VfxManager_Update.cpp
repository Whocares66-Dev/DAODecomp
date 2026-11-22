#include <list>
// VisualEffectCache.h defines the base itself. Supply the nonvirtual lookup
// declaration from TwoDimArrayCache.h at the base destructor declaration.
#define TwoDimArrayCache() TwoDimArrayCache(); void* GetEntry(volatile unsigned int key)
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache
class CCVisualEffect {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC();
    virtual void vD0(); virtual void vD4(); virtual void vD8(); virtual void vDC();
    virtual void vE0(); virtual void vE4(); virtual void vE8(); virtual void vEC();
    virtual void vF0(); virtual void vF4(); virtual void vF8(); virtual void vFC();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C();
    virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12C();
    virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13C();
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14C();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15C();
    virtual void AIUpdate(float dt);
    int pad0[0x440 / 4];
    int phase;
    int unk448;
    int row; int GetRow() const { return row; }
    unsigned int owner; unsigned int GetOwner() const { return owner; }
};

class GameObject {
public:
    virtual int v00(); virtual int v04(); virtual int v08(); virtual int v0C();
    virtual int v10(); virtual int v14(); virtual int v18();
};



namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
    T* b; T* e;
    unsigned int size() const { if (!b) return 0; return (unsigned int)(e - b); }
    T& vec_at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return b[i];
    }
    T& operator[](unsigned int i) {
        if (i < size()) {
            return vec_at(i);
        }
        return s_default;
    }
};
}



class Stub {
public:
    unsigned char GetByte_0xC();
};

class CClientExoApp {
public:
    int pad0[0xd8 / 4];
    Stub pausedFlag;
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;
extern VisualEffectCache g_visualEffectCache;

class VfxManager {
public:
    int pad0[0x48 / 4];
    ECBase::ECDynArray<CCVisualEffect*> effects;
    void Update(float dt, bool forceWhilePaused);
    void DispatchAnimationEvents();
    bool SyncEffectToOwner(CCVisualEffect* effect);
};

// FUNCTION: 0x0079EE20
void VfxManager::Update(float dt, bool forceWhilePaused)
{
    unsigned int i = 0;
    int paused = g_clientExoApp->pausedFlag.GetByte_0xC();
    char show = 1;
    for (; i < effects.size(); ++i) {
        CCVisualEffect* e = effects[i];
        if (e != 0 && e->phase != 0) {
            if (paused != 0 && !forceWhilePaused) {
                show = *((char*)g_visualEffectCache.GetEntry(e->GetRow()) + 0xd);
            }
            if (show || forceWhilePaused) {
                e->AIUpdate(dt);
                GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(e->GetOwner());
                if (obj != 0) {
                    int a = obj->v18();
                    int b = obj->v08();
                    if (a != 0 && b == 0) {
                        SyncEffectToOwner(e);
                    }
                }
            }
        }
    }
    DispatchAnimationEvents();
}
