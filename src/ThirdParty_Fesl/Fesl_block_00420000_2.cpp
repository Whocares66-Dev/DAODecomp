#include <intrin.h>
#include <stdio.h>
#include <string.h>

typedef void (__thiscall *LogMethod)(void*, const char*);
typedef void (__thiscall *NotifyMethod)(void*, int, int);
extern void* DAT_00C1D9E8;
__int64 __cdecl _time64(__int64* timer);

struct Log { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void log(int, const char *, ...); };
extern Log *DAT_00c1d9e8;
struct Callback { virtual void f0(); virtual void f1(); virtual void call(int, int *); };
struct FeslContext { char pad[0x33bc]; Callback *callback; };
// Logs a connection error and forwards its value to the callback.

#pragma intrinsic(_ReadWriteBarrier)
struct UnnamedRecord {
    const char *unk0, *unk4;
    int unk8;
    bool FUN_00420780(const UnnamedRecord &other);
};
struct FUN_00424FC0_Type {
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
};
class FUN_00424FC0_Class {
public:
    int unk00, unk04, unk08, unk0C, unk10;
    int count;
    int pad18[(0x2e40 - 0x18) / 4];
    FUN_00424FC0_Type* FUN_004209A0(UnnamedRecord* value);
};
// Searches active records for a matching value.

struct FeslObject {
    int pad[36];
    int unk90;
    int unk94;
    void FUN_00420B10(int first, int second);
};

struct FeslNode { FeslNode* next; };
struct FeslAllocator {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void Free(void*, int);
};
extern FeslAllocator* DAT_00c1d9e0;
struct FeslList { int unk0; FeslNode* unk4; int unk8; };
// Frees each node and clears the three list fields.

extern struct {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* Allocate(unsigned, int);
} *DAT_00C1D9E0;
// Allocates and appends a node, returning its payload.

struct Six { int a,b,c,d,e,f; };
struct Record { int unk0, unk4; int unk8[4]; Six unk18; Six unk30; unsigned unk48; };
struct State { int count; Record records[10]; };
// Pops a record and copies its data to the output.

struct FixedPool {
    void* unk0;
    void FUN_00421070(char* base, unsigned size, unsigned stride, unsigned align, int unused);
};
// Builds a free list in an aligned buffer.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

// Returns the previous node in an ordered tree traversal.

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void __fastcall FUN_00420850(void* self)
{
    void* logger = DAT_00C1D9E8;
    (*(LogMethod**)logger)[4](logger, "conn broken\n");
    void* target = *(void**)((char*)self + 0x33bc);
    (*(NotifyMethod**)target)[2](target, 0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// FUNCTION: 0x00420880
void __fastcall FUN_00420880(FeslContext *self, void *, int value)
{
    Log *logger = DAT_00c1d9e8;
    int local = value;
    logger->log(0, "conn err %d\n", value);
    self->callback->call(0, &local);
}

// From src/ThirdParty_Fesl/0x00421070_FUN_00421070.cpp
// FUNCTION: 0x00421070
void FixedPool::FUN_00421070(char* base, unsigned size, unsigned stride, unsigned align, int unused) {
    if (align < 1) align = 1;
    if (stride < 4) stride = (align + 3) & ~(align - 1);
    char* p = (char*)(((unsigned)base + align - 1) & ~(align - 1));
    unk0 = p;
    char* end = base + (size / stride - 1) * stride;
    while (p < end) {
        *(char**)p = p + stride;
        p += stride;
    }
    *(char**)p = 0;
}
