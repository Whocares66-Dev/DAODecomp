#include "GFxLog.h"  // verified class header (tools/adopt.py)
struct GFxLogRefOps {
    void (__thiscall *AddRef)(GFxLog*) throw();
    void (__fastcall *Release)(GFxLog*, int) throw();
};

__forceinline void AddRef(GFxLog* log) throw()
{
    reinterpret_cast<GFxLogRefOps*>(log->unk08)->AddRef(log);
}

__forceinline void Release(GFxLog* log) throw()
{
    reinterpret_cast<GFxLogRefOps*>(log->unk08)->Release(log, 0);
}

struct GFxSharedState {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual GFxLog* GetStateAddRef(int type) throw();
};
template<class T> struct GPtr {
    T* pObject;
    __forceinline explicit GPtr(T* p) throw() : pObject(p) {}
    __forceinline ~GPtr() throw() { if (pObject) Release(pObject); }
    __forceinline GPtr& operator=(const GPtr& other) throw() {
        if (other.pObject) AddRef(other.pObject);
        if (pObject) Release(pObject);
        pObject = other.pObject;
        return *this;
    }
};

struct GFxMovieRoot {
    int pad0[4];
    GFxSharedState state;
    int pad14[44];
    bool unkC4;
    GPtr<GFxLog> cachedLog;

    GFxLog* FUN_00933EA0();
};

// Refreshes the cached log from shared state when the flag is clear.
// FUNCTION: 0x00933EA0
GFxLog* GFxMovieRoot::FUN_00933EA0()
{
    if (!unkC4)
        cachedLog = GPtr<GFxLog>(state.GetStateAddRef(4));
    return cachedLog.pObject;
}
