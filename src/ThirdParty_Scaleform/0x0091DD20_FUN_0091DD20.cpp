void FUN_0090C4A0(char*, const char*, const char*);
struct GFxLog;
struct GFxFileOpener { virtual void f0(); virtual void f1(); virtual void f2(); virtual int Open(const char*, GFxLog*); };
struct GFxLog { int unk0, unk4; struct Dispatch { void* unk0; void (__fastcall *Release)(GFxLog*, int); } *unk8; };
struct GFxRef { char pad[8]; virtual void dummy(); };
struct GFxLoaderState { char pad[0x10]; GFxFileOpener* opener; };
struct GFxLoader { char pad[0x10]; GFxLoaderState* state; GFxLog* log; int FUN_0091DD20(const char*, unsigned); };
// Opens a file through the installed opener, or logs its absence.
// FUNCTION: 0x0091DD20
int GFxLoader::FUN_0091DD20(const char* filename, unsigned flags) {
    GFxFileOpener* opener = state->opener;
    int temporary = 0;
    volatile int unused = temporary;
    if (!opener) {
        if (log && !(flags & 0x200000))
            FUN_0090C4A0((char*)log + 0x14, "Error: GFxLoader failed to open '%s', GFxFileOpener not installed\n", filename);
        return 0;
    }
    unsigned cleanup;
    void** p;
    if (flags & 0x200000) { temporary = 1; cleanup = 0; flags = cleanup; p = (void**)&flags; }
    else { cleanup = (volatile unsigned&)flags; p = (void**)&log; }
    GFxLog* chosen = *(GFxLog**)p;
    int result = opener->Open(filename, chosen);
    if ((temporary & 1) && cleanup) { GFxLog* tmp = (GFxLog*)cleanup; tmp->unk8->Release(tmp, 0); }
    return result;
}

