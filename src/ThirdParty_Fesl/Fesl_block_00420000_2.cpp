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

// From src/ThirdParty_Fesl/0x004209A0_FUN_004209A0.cpp
// FUNCTION: 0x004209A0
FUN_00424FC0_Type* FUN_00424FC0_Class::FUN_004209A0(UnnamedRecord* value) {
    int i = 0;
    if (value) {
    int limit = count;
    FUN_00424FC0_Type* record = (FUN_00424FC0_Type*)((char*)this + 0x2e40);
    for (;;) {
        _ReadWriteBarrier();
        if (!value || i >= limit) break;
        if (*(char*)record && value->FUN_00420780(*(UnnamedRecord*)((char*)record + 4))) return record;
        ++i;
        record = (FUN_00424FC0_Type*)((char*)record + 0x2c);
    }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00420B10_FUN_00420B10.cpp
// FUNCTION: 0x00420B10
void FeslObject::FUN_00420B10(int first, int second)
{
    if (!(unk90 | unk94)) {
        unk90 = first;
        unk94 = second;
    }
}

// From src/ThirdParty_Fesl/0x00420BC0_FUN_00420BC0.cpp
// FUNCTION: 0x00420BC0
__int64 FUN_00420BC0(short* words, unsigned int count)
{
    __int64 sum = 0;
    short* p = words;
    count -= count & 1;
    for (; count != 0; count -= 2)
    {
        sum += *p++;
        if (sum & 0xffff0000)
            sum = (sum & 0xffff) + 1;
    }
    return ~(sum & 0xffff);
}

// From src/ThirdParty_Fesl/0x00420C20_FUN_00420C20.cpp
// FUNCTION: 0x00420C20
void FUN_00420C20(const __int64* values, unsigned count, char* output, unsigned capacity, char separator)
{
    *output = 0;
    if (count >= 1) {
        
        char sep[2]; unsigned length = 0;
        sep[0] = separator;
        sep[1] = 0;
        for (unsigned i = 0; i < count; ++i) {
            int bufferStorage[9]; char* buffer = (char*)bufferStorage;
            sprintf(buffer, "%I64d", values[i]);
            unsigned n = strlen(buffer);
            if (length + n + 1 >= capacity) return;
            if (i > 0) {
                strcat(output, sep);
                ++length;
            }
            strcat(output, buffer);
            length += n;
        }
    }
}

// From src/ThirdParty_Fesl/0x00420D40_FUN_00420D40.cpp
// FUNCTION: 0x00420D40
__int64 FUN_00420D40() {
    __int64 result;
    _time64(&result);
    return result;
}

// From src/ThirdParty_Fesl/0x00420D60_FUN_00420D60.cpp
// FUNCTION: 0x00420D60
void __fastcall FUN_00420D60(FeslList* list) {
 FeslNode* node = list->unk4;
 while (node) {
  FeslNode* next = node->next;
  if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
  DAT_00c1d9e0->Free(node, 0);
  node = next;
 }
 list->unk0 = 0; list->unk4 = 0; list->unk8 = 0;
}

// From src/ThirdParty_Fesl/0x00420DC0_FUN_00420DC0.cpp
// FUNCTION: 0x00420DC0
void* __fastcall FUN_00420DC0(int* list, void*, unsigned size) {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    int* node = (int*)DAT_00C1D9E0->Allocate(size + 4, 0);
    *node = 0;
    if (!list[2]) {
        ++list[0];
        list[1] = (int)node;
        list[2] = (int)node;
        return node + 1;
    }
    *(int*)list[2] = (int)node;
    ++list[0];
    list[2] = (int)node;
    return node + 1;
}

// From src/ThirdParty_Fesl/0x00420E70_FUN_00420E70.cpp
// FUNCTION: 0x00420E70
bool __fastcall FUN_00420E70(State* state, void*, Record* out) {
    --state->count;
    if (state->count >= 0 && state->count < 10) {
        out->unk18 = state->records[state->count].unk18;
        out->unk0 = state->records[state->count].unk0;
        out->unk4 = state->records[state->count].unk4;
        out->unk30 = state->records[state->count].unk30;
        out->unk48 = state->records[state->count].unk48;
        memcpy(out->unk8, state->records[state->count].unk8, out->unk48);
        return true;
    }
    state->count = -1;
    return false;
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

// From src/ThirdParty_Fesl/0x004210E0_FUN_004210E0.cpp
// FUNCTION: 0x004210E0
TreeNode* FUN_004210E0(TreeNode* node)
{
    TreeNode* p = node->left;
    TreeNode* q;
    if (p != 0) {
        while (p->parent) p = p->parent;
        return p;
    } else {
        p = node->right;
        if (node == p->left) {
            do {
                node = p;
                p = node->right;
            } while (node == p->left);
        }
        if (node->left == p)
            p = node;
    }
    return p;
}
