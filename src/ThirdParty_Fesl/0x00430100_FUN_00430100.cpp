#include <stdlib.h>
#include <stdio.h>
#include <new>
#include <intrin.h>

class ServiceHubImpl;
struct FeslObject {
    virtual void vf00();
    virtual void vf04(void*);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(int);
};
struct FeslAllocator {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void* vf1C(unsigned, int);
};
extern FeslAllocator* DAT_00C1D9E0;
extern int PTR_PTR_00BF1DE0;
struct TransactorImpl {
    char pad0[0x24];
    FeslObject* unk24;
    void* unk28;
    TransactorImpl(ServiceHubImpl*) throw();
};
FeslObject* FUN_00426D60(int);
void* FUN_004297C0(int);
class ServiceHubImpl {
public:
    char pad0[8];
    void* unk8[16];
    char pad48[0x6c];
    void* unkB4;
    char padB8[0x38];
    FeslObject* unkF0;
    TransactorImpl* unkF4;
    void FUN_00430100();
};
// Initializes the service hub's transactor and registers its interfaces.
// FUNCTION: 0x00430100
void ServiceHubImpl::FUN_00430100() {
    if (unkB4) goto done;
    unkF0 = FUN_00426D60(0x1fa0);
    unkF0->vf18(0);
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    void* p;
    if (DAT_00C1D9E0) p = DAT_00C1D9E0->vf1C(0x36d0, 0);
    else p = malloc(0x36d0);
    unkF4 = p ? new(p) TransactorImpl(this) : 0;
    unkF0->vf04(unkF4 ? (char*)unkF4 + 4 : 0);
    unkF4->unk24 = unkF0;
    unkF4->unk28 = &PTR_PTR_00BF1DE0;
    void* q = unkF4 ? (char*)unkF4 + 8 : 0;
    for (int i = 0; i < 16; ++i) {
        if (!unk8[i]) { unk8[i] = q; void* result = FUN_004297C0((int)this); _ReadWriteBarrier(); unkB4 = result; done: _ReadWriteBarrier(); return; }
    }
    unkB4 = FUN_004297C0((int)this);
}


