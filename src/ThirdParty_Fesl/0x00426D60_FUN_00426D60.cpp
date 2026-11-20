#include <new>
#include <stdlib.h>
#include <stdio.h>
struct ProtoAriesRef;
namespace DirtySDK { ProtoAriesRef* ProtoAriesCreate(int); }
struct FeslAllocator {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void* alloc(int, int);
};
extern FeslAllocator* DAT_00C1D9E0;
extern void* DAT_00AE3974;
struct FeslObject {
 void* unk00;
 int unk04; ProtoAriesRef* unk08; int unk0C; int unk10; int unk14; char unk18, unk19, unk1A;
};
// Allocates and initializes a FESL object with a ProtoAries connection.
// FUNCTION: 0x00426D60
FeslObject* FUN_00426D60(int size) {
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void* mem = DAT_00C1D9E0 ? DAT_00C1D9E0->alloc(0x1c, 0) : malloc(0x1c);
 if (mem) {
 FeslObject* p = (FeslObject*)mem;
 p->unk00 = &DAT_00AE3974;
 p->unk08 = DirtySDK::ProtoAriesCreate(size + 0x80);
 p->unk04 = 0; p->unk0C = 0; p->unk14 = 0;
 p->unk18 = 0; p->unk19 = 0; p->unk1A = 0; p->unk10 = 240000;
 return p;
 }
 return 0;
}



