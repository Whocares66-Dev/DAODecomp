#include <stdio.h>
#include <stdlib.h>

struct FUN_0041E300 {
    int pad0[2];
    int entries[16];
    void Remove(int value);
};

namespace Fesl {
struct Allocator {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Free(void* p, unsigned flags);
};
}
extern Fesl::Allocator* DAT_00C1D9E0;

struct FeslBaseA {
    virtual ~FeslBaseA() throw() {}
};
struct FeslBaseB {
    virtual ~FeslBaseB() throw() {}
};

struct FeslMid : FeslBaseA, FeslBaseB {
    static void operator delete(void* p) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->Free(p, 0);
        else
            free(p);
    }
};

struct FeslDerived : FeslMid {
    char pad[0x88 - 8];
    int count;
    FUN_0041E300* table;
    virtual ~FeslDerived() throw() {
        if (count > 0)
            table->Remove((int)static_cast<FeslBaseB*>(this));
    }
    FeslDerived* Destroy(unsigned char flags);
};

// FUNCTION: 0x00428380
FeslDerived* FeslDerived::Destroy(unsigned char flags) {
    this->FeslDerived::~FeslDerived();
    if (flags & 1)
        FeslMid::operator delete(this);
    return this;
}
