struct GFxLog;
struct GFxLogRefOps {
    void (__thiscall *AddRef)(GFxLog*) throw();
    void (__fastcall *Release)(GFxLog*, int) throw();
};

struct GFxLog {
    int unk0, unk4;
    GFxLogRefOps* unk8;

    __forceinline void AddRef() throw() { unk8->AddRef(this); }
    __forceinline void Release() throw() { unk8->Release(this, 0); }
};

struct GFxSharedState {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual GFxLog* GetStateAddRef(int type) throw();
};
template<class T> struct GPtr {
    T* pObject;
    __forceinline explicit GPtr(T* p) throw() : pObject(p) {}
    __forceinline ~GPtr() throw() { if (pObject) pObject->Release(); }
    __forceinline GPtr& operator=(const GPtr& other) throw() {
        if (other.pObject) other.pObject->AddRef();
        if (pObject) pObject->Release();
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
