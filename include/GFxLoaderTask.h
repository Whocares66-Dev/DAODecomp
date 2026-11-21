#pragma once

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned) throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk4;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GFxTask : public GRefCountBase<GFxTask> {
public:
    int unk8, unkC;
    volatile int unk10;
    volatile int unk14;
    __forceinline GFxTask(int value) throw() : unk10(value), unk14(0) {
        SetRefCountMode(1);
    }
    virtual ~GFxTask() throw() {}
    virtual void vf04() = 0;
    virtual void vf08(void*) {}
};

class GFxLoaderTask;
struct UnkOwner;
struct UnkVTable {
    void (__thiscall *addref)(UnkOwner*);
    void (__fastcall *release)(UnkOwner*, int);
};
struct UnkOwner {
    int unk0[2];
    UnkVTable* unk8;
    int unkC[12];
    struct { void FUN_00913590(GFxLoaderTask*); } *unk3C;
};

template<class T> struct GPtr {
    T* p;
    __forceinline GPtr(T* x) throw() {
        if (x)
            x->unk8->addref(x);
        p = x;
    }
    __forceinline T* operator->() const { return p; }
    __forceinline operator T*() const { return p; }
};

class GFxLoaderTask : public GFxTask {
public:
    GPtr<UnkOwner> unk18;
    GFxLoaderTask(UnkOwner*, int) throw();
    virtual ~GFxLoaderTask() throw();
};




