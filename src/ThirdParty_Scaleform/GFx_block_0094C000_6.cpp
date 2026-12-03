#include <stddef.h>
#include <string.h>
#include "gfx/GRefCount.h"
#include <windows.h>
#include "GFile.h" // verified class header (tools/adopt.py)
#include "GFxString.h"

int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
struct FUN_009804B0Receiver
{
    int FUN_009804B0(const char *);
};
struct Result
{
    int pad[3];
    int refs;
};
struct Owner
{
    char pad[0x23c];
    FUN_009804B0Receiver names;
};
struct FUN_0094E0C0Receiver
{
    char pad[0x9d4];
    Owner *owner;
    char pad2[0x18];
    unsigned counter;
    Result **FUN_0094E0C0(Result **out);
};
// Generates an instance name and returns its reference-counted entry.

class ScaleformTarget;
class ScaleformOwner
{
  public:
    ScaleformTarget *Method(ScaleformTarget *);
};
struct ScaleformTarget
{
    void **unk0;
    int unk4;
    void **unk8;
};
class ScaleformCommand
{
  public:
    int unk0, unk4;
    ScaleformOwner *unk8;
    int unkC;
    int unk10[4];
    int unk20[3];
    int unk2C;
    int unk30[4];
    void FUN_0094E5F0(ScaleformTarget *);
};
typedef void(__fastcall *Begin)(ScaleformTarget *);
typedef void(__fastcall *End)(ScaleformTarget *, int);
typedef void(__thiscall *Call1)(ScaleformTarget *, int);
typedef void(__thiscall *Call2)(ScaleformTarget *, void *);
typedef void(__thiscall *Call3)(ScaleformTarget *, void *, void *);
typedef void(__thiscall *Call4)(ScaleformTarget *, int, void *);
// Dispatches the stored operation to the target returned by the owner.

struct Holder;
struct Child
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Child *Find(int id);
};
struct Node;
struct NodeTable
{
    void *unk0;
    void(__fastcall *fn)(Node *, int);
};
struct Node
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Attach(Holder *h);
    int unk4;
    NodeTable *table;
};
struct ScaleformObject
{
    void FUN_009B3C00();
};
struct Holder
{
    char pad0[0x10];
    Child child;
    char pad1[0x9d0 - 0x14];
    ScaleformObject *obj;
    char pad2[0xae9 - 0x9d4];
    bool flag;
    void FUN_0094EAB0(bool b);
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct RCPtr
{
    int *p;
    void FUN_0090F560(const unsigned short *, int);
    void FUN_0090F610(const char *, int);
};
int **__fastcall FUN_0090F280(int **);

void FUN_00930B10(unsigned char *, int, RCPtr *);
// Reads text from a file, detects its encoding, and converts it into the
// output.

typedef bool(__thiscall *CheckFn)(void *);
typedef void(__thiscall *ActionFn)(void *, int, int, void *);
typedef struct
{
    void **vtable;
} Interface;
// Checks the secondary interface and forwards a request through the containing
// object.

struct RefCounted
{
    int pad[3];
    int refs;
};
struct CopyRecord
{
    int first;
    RefCounted *second;
    int third;
    CopyRecord &operator=(const CopyRecord &other);
};
// Copies the record and increments the referenced object's count.

struct Object;
struct Ops
{
    void(__fastcall *add)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Ops *unk8;
};
// Swaps two reference-counted object pointers.

struct GFxLoadQueueEntryMT_LoadMovie
{
    int pad0[5];
    int unk14;
    bool vfunction3();
};

bool __fastcall FUN_0094F6E0(int self);

// From src/ThirdParty_Scaleform/0x0094EFC0_FUN_0094EFC0.cpp
// FUNCTION: 0x0094EFC0
bool FUN_0094EFC0(GFile *file, RCPtr *out, int *size)
{
    *size = ((int(__thiscall *)(GFile *))(*(void ***)file)[6])(file);
    if (!*size)
        return false;
    RCPtr str;
    FUN_0090F280(&str.p);
    unsigned short *data = (unsigned short *)GMemory::Alloc(*size);
    ((void(__thiscall *)(GFile *, void *, int))(*(void ***)file)[10])(file, data, *size);
    int length = *size;
    unsigned short bom = *data;
    if (bom == 0xfeff)
    {
        unsigned short *p = data + 1;
        int n = length / 2 - 1;
        for (int i = 0; i < n; ++i)
        {
            p[i] = p[i];
        }
        reinterpret_cast<GFxString *>(&str)->AppendString(reinterpret_cast<const wchar_t *>(p), n);
    }
    else if (bom == 0xfffe)
    {
        unsigned short *p = data + 1;
        int n = length / 2 - 1;
        for (int i = 0; i < n; ++i)
            p[i] = (p[i] << 8) | (p[i] >> 8);
        reinterpret_cast<GFxString *>(&str)->AppendString(reinterpret_cast<const wchar_t *>(p), n);
    }
    else
    {
        char *p = (char *)data;
        if (length > 2 && (unsigned char)p[0] == 0xef && (unsigned char)p[1] == 0xbb && (unsigned char)p[2] == 0xbf)
            reinterpret_cast<GFxString *>(&str)->AppendString(p + 3, length - 3);
        else
            reinterpret_cast<GFxString *>(&str)->AppendString(p, length);
    }
    FUN_00930B10((unsigned char *)(str.p + 3), *str.p & 0x7fffffff, out);
    GMemory::Free(data);
    int *release = str.p;
    if (InterlockedExchangeAdd((LONG *)(release + 2), -1) - 1 == 0)
        GMemory::Free(release);
    return true;
}
