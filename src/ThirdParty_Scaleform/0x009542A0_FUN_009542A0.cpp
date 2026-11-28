#include "gfx/GMemory.h"
#include <windows.h>
struct RefObj
{
    int pad[3];
    int count;
    void FUN_009802B0() throw();
};
struct FUN_009804B0Receiver
{
    RefObj *FUN_009804B0(const char *) throw();
};
struct Object
{
    void *p;
    Object *FUN_0090F2A0(const char *) throw();
};
struct RCPtr
{
    char *p;
};
int **__fastcall FUN_0090F280(int **) throw();
struct FUN_0097B320_t
{
};
struct Outer
{
    int pad[0x1a8 / 4];
    int unk1A8;
};
struct Inner
{
    Outer *ToOuter() throw();
};
struct GFxASCharacter
{
    int pad[0x6c / 4];
    Inner inner;
    FUN_0097B320_t *FUN_0097DC20() throw();
};
struct FUN_0094F360_t
{
    int unk0, unk4, unk8;
    int *unkC;
    int unk10;
    FUN_0097B320_t *volatile unk14;
    char unk18;
    char pad19[3];
    char unk1C;
    char pad1D[15];
    char unk2C;
    char pad2D[15];
    volatile char unk3C;
    char pad3D[15];
    volatile int unk4C;
    volatile char unk50;
    char pad51[15];
    volatile int unk60;
    char unk64;
    char pad65[3];
    void FUN_0094F360(int, FUN_0097B320_t *, int, const RCPtr &, int, unsigned char) throw();
};
struct FUN_0094F470_t
{
    int pad[0x68 / 4];
    FUN_0094F470_t *FUN_0094F470(int, const RCPtr &, int, bool, char) throw();
};
long __cdecl FUN_0094D430(char *, char **, bool) throw();
unsigned __fastcall FUN_0097B170(void *) throw();
struct ScaleformOwner
{
    int pad0[4];
    void *unk10;
    int pad14[4];
    void *unk24;
    int pad28[0x9ac / 4];
    char *unk9D4;
    GFxASCharacter *FUN_0094D400(void *) throw();
    void FUN_0094D510(void *) throw();
    void FUN_00954080(void *) throw();
    void FUN_009542A0(char *, const char *, int);
};
// Resolves an input name and creates and attaches a link.
// FUNCTION: 0x009542A0
void ScaleformOwner::FUN_009542A0(char *name, const char *text, int arg)
{
    unsigned flags = 0;
    // The string temporary and parsing flag have disjoint lifetimes.
    union {
        Object temp;
        bool sensitive;
    };
    (void *volatile &)temp.p = 0;
    char *manager = (char *volatile &)unk9D4;
    char *original = (char *volatile &)name;
    GFxASCharacter *character;
    {
        name = (char *)((FUN_009804B0Receiver *)(manager + 0x23c))->FUN_009804B0(original);
        RefObj *ref = (RefObj *)name;
        ++ref->count;
        character = FUN_0094D400(&name);
        ref = (RefObj *)name;
        --ref->count;
        if (ref->count == 0)
            ref->FUN_009802B0();
    }
    int index;
    void *link;
    if (character)
    {
        Outer *outer = character->inner.ToOuter();
        if (outer && (index = outer->unk1A8) != -1)
            goto numeric;
        FUN_0094F360_t *p = (FUN_0094F360_t *)GMemory::Alloc(0x68);
        if (p)
        {
            temp.FUN_0090F2A0(text);
            flags |= 1;
            FUN_0097B320_t *result = character->FUN_0097DC20();
            FUN_0090F280(&p->unkC);
            p->unk14 = 0;
            p->unk1C = 0;
            p->unk2C = 0;
            p->unk3C = 0;
            p->unk4C = 0;
            p->unk50 = 0;
            p->unk60 = 0;
            p->FUN_0094F360(4, result, -1, *(RCPtr *)&temp, arg, 0);
        }
        else
            p = 0;
        link = p;
        if (flags & 1)
        {
            char *old = (char *)temp.p;
            if (InterlockedExchangeAdd((LONG *)(old + 8), -1) - 1 == 0)
                GMemory::Free(old);
        }
    }
    else
    {
        name = "";
        sensitive = FUN_0097B170(unk24) > 6;
        index = FUN_0094D430(original, &name, sensitive);
        if (*name || index == -1)
            return;
    numeric:
        FUN_0094F470_t *p = (FUN_0094F470_t *)GMemory::Alloc(0x68);
        if (p)
        {
            ((Object *)&name)->FUN_0090F2A0(text);
            flags |= 2;
            link = p->FUN_0094F470(index, *(RCPtr *)&name, arg, true, 0);
        }
        else
            link = 0;
        if (flags & 2)
        {
            char *old = name;
            if (InterlockedExchangeAdd((LONG *)(old + 8), -1) - 1 == 0)
                GMemory::Free(old);
        }
    }
    if (link)
    {
        typedef void *(__thiscall * Lookup)(void *, int);
        void *found = (*(Lookup **)&unk10)[3](&unk10, 0x16);
        if (found)
        {
            typedef void(__fastcall * Invoke)(void *, int);
            (*(Invoke **)((char *)found + 8))[1](found, 0);
            FUN_00954080(link);
        }
        else
            FUN_0094D510(link);
    }
}
