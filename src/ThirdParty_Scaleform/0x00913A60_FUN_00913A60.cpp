#include "GFxLoadStates.h"  // verified class header (tools/adopt.py)
// The bind-process header has its own declarations for these implementation types.
#define Ref BindProcessRef
#define RefVtable BindProcessRefVtable
#define GRefCountBaseImpl BindProcessRefCountBaseImpl
#define GRefCountBase BindProcessRefCountBase
#include "GFxMovieBindProcess.h"
#undef GRefCountBase
#undef GRefCountBaseImpl
#undef RefVtable
#undef Ref
struct GFxResource;
struct Arg;
struct Outer { void FUN_0091DCE0(Arg*); };
__declspec(noalias) extern GFxResource* __cdecl FUN_00913810(GFxLoadStates*, Arg*, int, GFxMovieBindProcess**, int, int);
__declspec(noalias) extern GFxResource* __cdecl FUN_00913670(GFxResource*, GFxMovieBindProcess*, GFxLoadStates*, int, int);
// Resolves an object and releases the temporary reference.
// FUNCTION: 0x00913A60
GFxResource* FUN_00913A60(GFxLoadStates* outer, Arg* arg, int value) {
    if (arg) reinterpret_cast<Outer*>(outer)->FUN_0091DCE0(arg);
    GFxMovieBindProcess* temp = 0;
    GFxResource* result = FUN_00913810(outer, arg, value, &temp, 0, 0);
    if (!result) {
        GFxMovieBindProcess* current = *(GFxMovieBindProcess* volatile*)&temp;
        if (current) ((Ref*)current)->vt->release(current, 0);
        return 0;
    }
    GFxMovieBindProcess* __restrict& saved = temp;
    GFxResource* out = FUN_00913670(result, saved, outer, value, 0);
    if (saved) ((Ref*)saved)->vt->release(saved, 0);
    return out;
}


