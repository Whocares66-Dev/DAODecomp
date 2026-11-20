#include <string.h>
#include <stdio.h>
namespace DirtySDK {
struct NetCrit { int unk0; int unk4; int unk8; char pad[0x18]; };
void NetCritInit(NetCrit* crit, char* name);
}
void FUN_0041df70();
void NoOp();
struct FeslAllocator {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Alloc(unsigned size, int flags);
};
extern FeslAllocator* DAT_00C1D9E0;

struct PlasmaLogger {
    void (*fn4)();
    void (*fn8)();
    int unkC;
    void* buf;
    unsigned size;
    DirtySDK::NetCrit crit;
    char flag;
    PlasmaLogger();
    virtual ~PlasmaLogger();
};

// Constructs a logging buffer guarded by a "PlasmaLoggingCrit" critical section.
// FUNCTION: 0x00422BF0
PlasmaLogger::PlasmaLogger() {
    fn4 = FUN_0041df70;
    fn8 = NoOp;
    unkC = 0;
    size = 0x400;
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    buf = DAT_00C1D9E0->Alloc(size, 0);
    memset(buf, 0, size);
    DirtySDK::NetCritInit(&crit, "PlasmaLoggingCrit");
    flag = 1;
}
