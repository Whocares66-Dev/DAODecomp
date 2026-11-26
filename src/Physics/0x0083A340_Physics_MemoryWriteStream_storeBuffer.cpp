#include <string.h>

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
