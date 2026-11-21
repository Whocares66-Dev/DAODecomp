#include <stdlib.h>
#include <stdio.h>
#include <new>
class ServiceHubImpl;
struct FeslObject;
struct FeslObj;
namespace Fesl { struct Allocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* Alloc(size_t, unsigned); }; }
extern Fesl::Allocator* DAT_00C1D9E0;
struct FeslService { FeslService(ServiceHubImpl*) throw(); int pad[3]; };
class ServiceHubImpl { public: char pad0[0x6c]; FeslObj* unk6C; char pad70[0xc]; FeslService* unk7C; char pad80[4]; FeslObject* unk84; char pad88[0x44]; int unkCC; void FUN_00430000(); };
extern ServiceHubImpl* DAT_00C1D9E4;
FeslObject* FUN_00427400(ServiceHubImpl*);
FeslObj* FUN_0042B8B0(int);
int FUN_00443550(int);
// Initializes the global service hub's service objects.
// FUNCTION: 0x00430320
void FUN_00430320() {
 ServiceHubImpl* first = DAT_00C1D9E4;
 first->unk84 = FUN_00427400(DAT_00C1D9E4);
 ServiceHubImpl* hub = DAT_00C1D9E4;
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void* mem = DAT_00C1D9E0 ? DAT_00C1D9E0->Alloc(12, 0) : malloc(12);
 DAT_00C1D9E4->unk7C = mem ? new (mem) FeslService(hub) : 0;
 ServiceHubImpl* second = DAT_00C1D9E4;
 second->unk6C = FUN_0042B8B0((int)DAT_00C1D9E4);
 ServiceHubImpl* third = DAT_00C1D9E4;
 third->unkCC = FUN_00443550((int)DAT_00C1D9E4);
 DAT_00C1D9E4->FUN_00430000();
}


