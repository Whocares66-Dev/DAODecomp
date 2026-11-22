#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
// The bind-process header supplies its own declarations for these helper types.
#define GRefCountBaseImpl BindProcessRefCountBaseImpl
#define GRefCountBase BindProcessRefCountBase
#define RefVtable BindProcessRefVtable
#define Ref BindProcessRef
#include "GFxMovieBindProcess.h"  // verified class header (tools/adopt.py)
#undef Ref
#undef RefVtable
#undef GRefCountBase
#undef GRefCountBaseImpl
#include "GFxLoadStates.h"  // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct GFxMovieDefImpl : GFxResource, GFxSharedState {
    struct BindTaskData {
        bool FUN_00917420(unsigned mask);
    };

    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual const char* vf2C();

    char pad18[4];
    BindTaskData* unk1C;
};

// Declaration from the matched wrapper at 0x0091DDF0.
struct Interface { virtual void unused(); virtual bool call(int); };
struct Object {
    int pad[8];
    Interface* target;
    bool FUN_0091DDF0(int);
};

struct Node {
    GFxMovieDefImpl* movie;
    Node* next;
};

struct Buffer {
    unsigned unk0;
    unsigned unk4;
    volatile LONG refs;
    char text[1];
};

struct RCPtr {
    Buffer* data;
    void FUN_0090F970(const char*);
};

RCPtr* __fastcall FUN_0090F280(RCPtr*);
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
void __cdecl FUN_0090C4A0(char*, const char*, const char*);

__forceinline GFxMovieDefImpl* CheckImport(GFxMovieBindProcess* process,
    GFxMovieDefImpl* movie, GFxLoadStates* states, unsigned flags, Node* stack)
{
    if (process && ((flags & 1) || !reinterpret_cast<Object*>(states)->FUN_0091DDF0(reinterpret_cast<int>(process))))
        process->FUN_0091D2B0();

    Node* entry = stack;
    while (entry) {
        if (entry->movie == movie)
            goto recursiveImport;
        entry = entry->next;
    }

    if (flags & 1) {
        if (movie->unk1C->FUN_00917420(0x200))
            goto success;
        goto failure;
    }
    goto checkSecondFlag;

recursiveImport:
    if (!entry->next)
        goto success;
    if (states->unk14.p) {
        RCPtr trace;
        FUN_0090F280(&trace);
        char line[128] = {0};
        do {
            FUN_0090B0D0(line, sizeof(line), "%s\n", stack->movie->vf2C());
            trace.FUN_0090F970(line);
            stack = stack->next;
        } while (stack);
        FUN_0090B0D0(line, sizeof(line), "%s\n", movie->vf2C());
        trace.FUN_0090F970(line);
        FUN_0090C4A0(reinterpret_cast<char*>(states->unk14.p) + 0x14,
            "Error: Recursive import detected. Import stack:\n%s", trace.data->text);

        Buffer* data = trace.data;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) {
            GMemory::Free(data);
            movie->Release();
            _ReadWriteBarrier();
            return 0;
        }
    }
    goto failure;

checkSecondFlag:
    if (!(flags & 2))
        goto success;
    if (!movie->unk1C->FUN_00917420(0x100))
        goto failure;
success:
    return movie;
failure:
    movie->Release();
    return 0;
}

// Checks the import stack for recursion and waits for the requested movie binding state.
// FUNCTION: 0x00913670
GFxMovieDefImpl* FUN_00913670(GFxMovieDefImpl* movie, GFxMovieBindProcess* process,
    GFxLoadStates* states, unsigned flags, Node* stack)
{
    return CheckImport(process, movie, states, flags, stack);
}
