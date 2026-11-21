#include <stdio.h>
namespace DirtySDK {
struct NetCrit { int unk0; int unk4; int unk8; char pad[0x18]; };
void NetCritKill(NetCrit* crit);
}
struct FeslAllocator {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Alloc(unsigned size, int flags);
    virtual void Free(void* p, int flags);
};
extern FeslAllocator* DAT_00C1D9E0;
// Logger is the common interface used for DAT_00C1D9E8 by the matched callers.
// Its table at 0x00AE16A4 contains eleven pure virtual entries.
struct Logger {
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    ~Logger() throw() {}
};
// Layout and class name follow the matched constructor at 0x00422BF0.
struct PlasmaLogger : Logger {
    void (*fn4)();
    void (*fn8)();
    int unkC;
    void* buf;
    unsigned size;
    DirtySDK::NetCrit crit;
    char flag;
    PlasmaLogger();
    ~PlasmaLogger() throw();
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28();
};
// Releases the logging buffer and destroys its critical section.
// FUNCTION: 0x00422C90
PlasmaLogger::~PlasmaLogger() throw() {
    if (buf) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        DAT_00C1D9E0->Free(buf, 0);
        buf = 0;
        size = 0;
    }
    DirtySDK::NetCritKill(&crit);
}
