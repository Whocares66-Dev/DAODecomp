#include "NxMat34.h"  // verified class header (tools/adopt.py)
#include <string.h>

extern bool g_physicsReportErrors;

namespace Physics {

class PhysicsNxActorBase {
public:
    virtual void v00() {}
    virtual void v04() {}
    virtual void v08() {}
    virtual void v0C() {}
    virtual void v10() {}
    virtual void v14() {}
    virtual void v18() {}
    virtual void v1C() {}
    virtual void v20() {}
    virtual void v24() {}
    virtual void v28() {}
    virtual void v2C() {}
    virtual void v30() {}
    virtual void v34() {}
    virtual void v38() {}
    virtual void v3C() {}
    virtual void v40() {}
    virtual void v44() {}
    virtual void v48() {}
    virtual void v4C() {}
    virtual void v50() {}
    virtual void v54() {}
    virtual void v58() {}
    virtual void v5C() {}
    virtual void v60() {}
    virtual void v64() {}
    virtual void v68() {}
    virtual void v6C() {}
    virtual void v70() {}
    virtual bool IsReportingSuppressed() { return false; }
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    void MuteErrors();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsNxActorBase* unk4;
    char pad8[0x31];
    char unk39;
};

}

class NxAllocator {
public:
    virtual void s0();
    virtual void s1();
    virtual void* Alloc(unsigned int size, int flags);
    virtual void s3();
    virtual void s4();
    virtual void Free(void* p);
};

class NxFoundation {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual NxAllocator* GetAllocator();
};

__declspec(dllimport) NxFoundation* NxGetFoundationSDK();

namespace Physics {
class MemoryWriteStream {
public:
    MemoryWriteStream();
    virtual void Clone();
    virtual ~MemoryWriteStream();
    virtual void* storeBuffer(const void* data, unsigned int size);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

namespace Physics {

struct Raw8 {
    unsigned int lo;
    unsigned int hi;
};

class MemoryReadStream {
public:
    int pad0[2];
    Raw8* cursor;   // +0x8
    double readDouble();
};

}

// From src/Physics/0x00838A20_Physics_PhysicsNxActorVariableSet_MuteErrors.cpp
// FUNCTION: 0x00838A20
template<>
void Physics::PhysicsNxActorVariableSet<NxMat34>::MuteErrors()
{
    if (!unk4->IsReportingSuppressed() && unk39 != 0) {
        g_physicsReportErrors = false;
    }
}

// From src/Physics/0x0083A340_Physics_MemoryWriteStream_storeBuffer.cpp
// FUNCTION: 0x0083A340
void* Physics::MemoryWriteStream::storeBuffer(const void* src, unsigned int size)
{
    unsigned int need = unk10 + size;
    if (need > (unsigned int)unkC) {
        unsigned int newCap;
        if (unkC == 0) {
            if (size < 0x1000) {
                newCap = 0x1000;
            } else {
                newCap = size;
            }
        } else {
            newCap = need + unkC;
        }
        NxFoundation* (*getSdk)() = NxGetFoundationSDK;
        unkC = newCap;
        void* dst = getSdk()->GetAllocator()->Alloc(unkC, 0);
        if (unk8 != 0) {
            memcpy(dst, (void*)unk8, unk10);
            getSdk()->GetAllocator()->Free((void*)unk8);
            unk8 = 0;
        }
        unk14++;
        unk8 = (int)dst;
    }
    memcpy((char*)unk8 + unk10, src, size);
    unk10 += size;
    return this;
}

// From src/Physics/0x0083A5D0_Physics_MemoryReadStream_readDouble.cpp
// FUNCTION: 0x0083A5D0
double Physics::MemoryReadStream::readDouble()
{
    Raw8* p = this->cursor;
    union {
        double d;
        Raw8 r;
    } v;
    v.r = *p;
    this->cursor = p + 1;
    return v.d;
}
