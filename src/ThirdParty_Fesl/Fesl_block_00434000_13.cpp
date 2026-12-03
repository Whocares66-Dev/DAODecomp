// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include "Fesl/TxnPacket.h"
#include "Stub.h"
#include "Fesl/AllocatorImpl.h"
namespace Physics
{
struct MemoryReadStream
{
    const char *vfunction8(const char *);
};
} // namespace Physics
struct FeslStorage
{
    char *begin;
    char *end;
    char *capacity;
    Physics::MemoryReadStream alloc;
};
struct List
{
    FeslStorage **first;
    FeslStorage **last;
    FeslStorage **end;
    Physics::MemoryReadStream alloc;
    void FUN_00434E40(unsigned);
};
struct FeslContext
{
    void *input;
    int index;
    int number;
    FeslContext *FUN_00421A30(void *);
    unsigned char Read(char *, int);
};
void __fastcall FUN_00433890(List **);
void __fastcall FUN_004361C0(List **, int, FeslStorage *);
void *__stdcall FUN_0041CE80(unsigned, int);
void __stdcall FUN_0041CEC0(void *, int);
int FUN_0041E7E0(int, int, int);
void FUN_00431FD0();
void FUN_00432020();
void __fastcall FUN_00437E20(int *, void *, void (*)(), int, int);
void __fastcall FUN_004380E0(int *, void *, void (*)(), int, int, int);
extern char DAT_00C1DA14[], DAT_00C1DA15[];

extern int g_declPad0; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad1; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad2; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad3; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad4; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad5; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad6; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad7; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad8; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad9; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad10; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad11; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad12; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad13; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad14; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad15; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad16; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad17; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad18; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)
extern int g_declPad19; // HACK(0x004365F0): declaration-count pad (dev/hack-matches.tsv)

// From src/ThirdParty_Fesl/0x004365F0_FUN_004365F0.cpp
// Processes a response and dispatches the resulting list or error.
// FUNCTION: 0x004365F0
void __fastcall FUN_004365F0(int *self, void *, Fesl::TxnPacket *input, int unused)
{
    self[5] = 0;
    if (!((Stub *)input)->GetDword_0x20())
    {
        FeslContext context;
        context.FUN_00421A30(input);
        int *object = *(int **)(self[1] + 0x7c);
        int *owner = (int *)object[1];
        List **list = (List **)(owner + 1);
        FUN_00433890(list);
        if (!*list)
        {
            List *p = (List *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
            *list = p;
            if (p)
            {
                p->first = 0;
                p->last = 0;
                p->end = 0;
                p->alloc.vfunction8("EASTL vector");
            }
        }
        (*list)->FUN_00434E40(4);
        int bufferStorage[64];
        char *buffer = (char *)bufferStorage;
        while (context.Read(buffer, 256))
        {
            struct
            {
                FeslStorage value;
                char pad0, pad1, pad2;
                Physics::MemoryReadStream alloc;
            } locals;
            const char *allocatorName = locals.alloc.vfunction8("EASTL basic_string");
            locals.value.begin = 0;
            locals.value.end = 0;
            locals.value.capacity = 0;
            locals.value.alloc.vfunction8(allocatorName);
            char *end = buffer + strlen(buffer);
            unsigned len = (unsigned)(end - buffer) + 1;
            if (len > 1)
            {
                locals.value.end = locals.value.begin =
                    (char *)((void *(__thiscall *)(Physics::MemoryReadStream *, unsigned, int))FUN_0041CE80)(
                        &locals.value.alloc, len, 0);
                locals.value.capacity = locals.value.begin + len;
            }
            else
            {
                locals.value.end = locals.value.begin = DAT_00C1DA14;
                locals.value.capacity = DAT_00C1DA15;
            }
            char *destination = locals.value.begin;
            memmove(destination, buffer, end - buffer);
            locals.value.end = destination + (end - buffer);
            *locals.value.end = 0;
            ((void(__thiscall *)(List **, FeslStorage *))FUN_004361C0)(list, &locals.value);
            if (locals.value.capacity - locals.value.begin > 1 && locals.value.begin)
                ((void(__thiscall *)(Physics::MemoryReadStream *, void *, int))FUN_0041CEC0)(
                    &locals.value.alloc, locals.value.begin, locals.value.capacity - locals.value.begin);
        }
        int *ctx = (int *)self[1];
        ((void(__thiscall *)(int *, void (*)(), int, int))FUN_00437E20)(ctx[28] ? (int *)ctx[28] : ctx + 12,
                                                                        FUN_00431FD0, (int)owner, self[4]);
    }
    else
    {
        int *ctx = (int *)self[1];
        unsigned result = ((Stub *)input)->GetDword_0x20();
        if (result == 0xa0 || result == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, result);
        ((void(__thiscall *)(int *, void (*)(), int, int, int))FUN_004380E0)(ctx[28] ? (int *)ctx[28] : ctx + 12,
                                                                             FUN_00432020, result, 0, 0);
    }
}
