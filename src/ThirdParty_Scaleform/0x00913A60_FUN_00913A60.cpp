struct GFxResource;
struct Arg;
struct GFxLoadStates { void FUN_0091DCE0(Arg*); };
struct GFxMovieBindProcess;
struct ArgVtable { void* unk0; void (__fastcall *release)(GFxMovieBindProcess*, int); };
struct GFxMovieBindProcess { int unk0, unk4; ArgVtable* unk8; };
__declspec(noalias) extern GFxResource* __cdecl FUN_00913810(GFxLoadStates*, Arg*, int, GFxMovieBindProcess**, int, int);
__declspec(noalias) extern GFxResource* __cdecl FUN_00913670(GFxResource*, GFxMovieBindProcess*, GFxLoadStates*, int, int);
// Resolves an object and releases the temporary reference.
// FUNCTION: 0x00913A60
GFxResource* FUN_00913A60(GFxLoadStates* outer, Arg* arg, int value) {
    if (arg) outer->FUN_0091DCE0(arg);
    GFxMovieBindProcess* temp = 0;
    GFxResource* result = FUN_00913810(outer, arg, value, &temp, 0, 0);
    if (!result) {
        GFxMovieBindProcess* current = *(GFxMovieBindProcess* volatile*)&temp; if (current) current->unk8->release(current, 0);
        return 0;
    }
    GFxMovieBindProcess* __restrict& saved = temp;
    GFxResource* out = FUN_00913670(result, saved, outer, value, 0);
    if (saved) saved->unk8->release(saved, 0);
    return out;
}


