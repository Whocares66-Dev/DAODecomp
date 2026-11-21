#include <intrin.h>
extern int DAT_00AE1A8C, DAT_00AE199C, DAT_00AE57B0, DAT_00AE57A8, DAT_00AE5774, DAT_00AE570C, DAT_00AE5760, DAT_00AE5720, DAT_00AE52EC;
char* __fastcall FUN_0041CCB0(char*) throw();
class FeslObject { public: void FUN_0041E2D0(int) throw(); void FUN_004362B0(int) throw(); };
class Fesl_Buffer {
public:
    int unk0[0x34 / 4];
    Fesl_Buffer* Reset() throw();
};
extern FeslObject *DAT_00C1D9E4, *DAT_00C1DA20;
namespace Physics { class MemoryReadStream { public: void vfunction8(const char*) throw(); }; }
class Stub { public: void NoOp_4(const char*) throw(); };
struct Node {
    Node *next, *prev;
    Physics::MemoryReadStream alloc;
    __forceinline void init() {
        next = 0;
        _ReadWriteBarrier();
        prev = 0;
        alloc.vfunction8("EASTL list");
        next = this;
        prev = this;
    }
};
__forceinline void initList(Node* n, int** table) {
    *table = &DAT_00AE570C;
    _ReadWriteBarrier();
    n->init();
}

void operator delete(void*);
namespace FESL { void Free(void*,int); }
// Stand-in interface types identified only by their observed vtables.
// Source class names are unknown; these labels are not name proposals.
namespace FeslInterfaces {
class Table00AE1A8C {
public:
 Table00AE1A8C() {}
 virtual ~Table00AE1A8C() throw() {}
 virtual void vf04(int)=0;
};
class Table00AE199C {
public:
 Table00AE199C() {}
 virtual ~Table00AE199C() throw() {}
 virtual void vf04()=0;
 virtual void vf08(int)=0;
 virtual void vf0C()=0;
 virtual void vf10()=0;
 virtual void vf14()=0;
 virtual void vf18()=0;
 virtual void vf1C()=0;
 virtual void vf20(int)=0;
 virtual void vf24()=0;
 virtual void vf28()=0;
 virtual void vf2C()=0;
 virtual void vf30()=0;
};
}
class __declspec(novtable) Table00AE57B0 { public: virtual ~Table00AE57B0() throw() {} };
class FeslObjectCtor : public Table00AE57B0, public FeslInterfaces::Table00AE1A8C, public FeslInterfaces::Table00AE199C { public:
    int unkC;
    char area10[0x28];
    int unk38, unk3C, unk40, unk44, unk48, unk4C;
    int* unk50;
    Node n54;
    int* unk60;
    Node n64;
    int* unk70;
    Node n74;
    int* unk80;
    Node n84;
    int* unk90;
    Node n94;
    int* unkA0;
    Fesl_Buffer bufferA4;
    int unkD8, unkDC, unkE0, unkE4, unkE8;
    Physics::MemoryReadStream allocEC;
    int unkF0;
    Node nF4, n100;

 FeslObjectCtor(int);
 virtual ~FeslObjectCtor() throw();
 virtual void vf04(int);
 virtual void vf04();
 virtual void vf08(int);
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20(int);
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 static void operator delete(void* p, unsigned n) { FESL::Free(p,n); }

};
// Initializes the object, its lists, buffer, and registrations.
// FUNCTION: 0x00440070
FeslObjectCtor::FeslObjectCtor(int value) {
    FUN_0041CCB0(area10);
    initList(&n54, &unk50);
    unk60 = &DAT_00AE5760;
    n64.init();
    unk70 = &DAT_00AE5720;
    n74.init();
    unk80 = &DAT_00AE570C;
    n84.init();
    unk90 = &DAT_00AE5720;
    n94.init();
    unkA0 = &DAT_00AE52EC;
    bufferA4.Reset();

    unkD8 = 0;
    unkDC = 0;
    _ReadWriteBarrier();
    unkE0 = 0;
    unkE4 = 0;
    unkE8 = 0;
    allocEC.vfunction8("EASTL vector");
    ((Stub*)&allocEC)->NoOp_4("EASTL vector_map");
    nF4.init();
    n100.init();

    unk3C = value;
    unk38 = 0;
    unk40 = 0;
    unk44 = 0;
    unk4C = 0;
    unk48 = 1;
    DAT_00C1DA20->FUN_004362B0((int)(FeslInterfaces::Table00AE199C*)this);
    DAT_00C1D9E4->FUN_0041E2D0((int)(FeslInterfaces::Table00AE1A8C*)this);
}
