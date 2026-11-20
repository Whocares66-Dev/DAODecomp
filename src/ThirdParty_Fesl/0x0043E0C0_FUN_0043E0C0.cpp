typedef struct { void FUN_0043D000(void*); } FeslResult;
typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual FeslResult* f3c();
} FeslInterface;
extern FeslInterface* DAT_00C1D9E4;
typedef struct { char pad[0x64]; int unk64; char pad68[0xc]; char unk74; } FeslData;
// Starts the operation when the object is ready and idle.
// FUNCTION: 0x0043E0C0
int __stdcall FUN_0043E0C0(FeslData* data) {
    if (data->unk74) {
        if (!data->unk64) {
            data->unk64 = 1;
            DAT_00C1D9E4->f3c()->FUN_0043D000(data);
            return 0;
        }
        return -712;
    }
    return -710;
}


