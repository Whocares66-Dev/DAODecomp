#include <stdlib.h>
#include <stdio.h>
struct ServiceHubImpl;
struct TitleParameters { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual int f12(); };
struct Provider { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual TitleParameters* f5(); };
extern Provider* DAT_00C1DA08;
struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* alloc(int,int); };
extern FeslAllocator* DAT_00C1D9E0;
struct FeslObject { virtual void f0(); virtual void f1(void*); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(int); };
FeslObject* FUN_00426D60(int);
void* FUN_00428400(int);
extern int DAT_00BF1DDC;
struct TransactorImpl { char pad[0x24]; FeslObject* unk24; void* unk28; TransactorImpl(ServiceHubImpl*); };
struct ServiceHubImpl { char pad0[4]; void* unk4; void* services[16]; char pad48[0x94]; FeslObject* unkDC; TransactorImpl* unkE0; void FUN_00430000(); };
// Initializes the transactor and registers its service interfaces.
// FUNCTION: 0x00430000
void ServiceHubImpl::FUN_00430000() {
 if (unk4) return;
 unk4 = FUN_00428400((int)this);
 unkDC = FUN_00426D60(DAT_00C1DA08->f5()->f12());
 unkDC->f6(0);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void* mem = DAT_00C1D9E0 ? DAT_00C1D9E0->alloc(0x36d0,0) : malloc(0x36d0);
 TransactorImpl* p = mem ? &((TransactorImpl*)mem)->TransactorImpl::TransactorImpl(this) : 0;
 unkE0 = p;
 unkDC->f1(p ? (char*)p + 4 : 0);
 unkE0->unk24 = unkDC;
 unkE0->unk28 = &DAT_00BF1DDC;
 void* service = unkE0 ? (char*)unkE0 + 8 : 0;
 for (int i=0; i<16; ++i) { if (!services[i]) { services[i] = service; return; } }
}

