class FUN_009173F0_owner {
public:
    char pad0[8];
    void** unk8;
    char padC[0x60];
    volatile int unk6C;
    void FUN_009173F0(int);
};
class GFxLoaderTask {
public:
    virtual ~GFxLoaderTask() throw();
    char pad4[0x20];
};
class GFxMovieBindProcess : public GFxLoaderTask {
public:
    FUN_009173F0_owner* volatile unk24;
    virtual ~GFxMovieBindProcess() throw();
};
// Cancels and releases the bind state before destroying the loader task.
// FUNCTION: 0x00917C00
GFxMovieBindProcess::~GFxMovieBindProcess() throw() {
    FUN_009173F0_owner* p = unk24;
    if (p) {
        if (p->unk6C == 1) unk24->FUN_009173F0(3);
        p = unk24; if (p) ((void (__fastcall *)(FUN_009173F0_owner*, int))p->unk8[1])(p, 0);
        unk24 = 0;
    }
    p = unk24; if (p) ((void (__fastcall *)(FUN_009173F0_owner*, int))p->unk8[1])(p, 0);
}



