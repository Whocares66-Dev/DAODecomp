class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned) throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};

class GFxTask : public GRefCountBaseImpl {
public:
    volatile int unk10;
    volatile int unk14;

    __forceinline GFxTask(int value) throw() : unk10(value), unk14(0) {
        SetRefCountMode(1);
    }
    virtual ~GFxTask() throw();
};

class GFxLoaderTask;
struct UnkOwner;
struct UnkVTable {
    void (__thiscall *addref)(UnkOwner*);
};
struct UnkOwner {
    int unk0[2];
    UnkVTable* unk8;
    int unkC[12];
    void* unk3C;
};

void __fastcall FUN_00913540(char*, void*, int);

template<class T> struct GPtr {
    T* p;

    __forceinline GPtr(T* x) throw() {
        if (x)
            x->unk8->addref(x);
        p = x;
    }
    __forceinline T* operator->() const {
        return p;
    }
};

class GFxLoaderTask : public GFxTask {
public:
    GPtr<UnkOwner> unk18;
    GFxLoaderTask(UnkOwner*, int) throw();
    virtual ~GFxLoaderTask() throw();
};

// Constructs a loader task, retains its owner, and registers it.
// FUNCTION: 0x009142A0
GFxLoaderTask::GFxLoaderTask(UnkOwner* owner, int value) throw()
    : GFxTask(value), unk18(owner)
{
    typedef void (__thiscall *RegisterTask)(void*, GFxLoaderTask*);
    ((RegisterTask)FUN_00913540)(unk18->unk3C, this);
}
