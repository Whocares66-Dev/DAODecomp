#include "GFxFileOpener.h"

// The public loader header has a larger reference-count base.
#define GRefCountBaseImpl LoaderRefCountBaseImpl
#define GRefCountBase LoaderRefCountBase
#include "GFxLoader.h"
#undef GRefCountBase
#undef GRefCountBaseImpl

// The opener header carries a compact log layout; keep the full log hierarchy separate.
#define GRefCountBaseImpl LogRefCountBaseImpl
#define GRefCountBase LogRefCountBase
#define GFxState LogState
#define GFxLog FullGFxLog
#include "GFxLog.h"
#undef GFxLog
#undef GFxState
#undef GRefCountBase
#undef GRefCountBaseImpl

void FUN_0090C4A0(char*, const char*, const char*);
struct GFxLoaderState { char pad[0x10]; GFxFileOpener* opener; };
// GFxLoadVarsTask owns this context rather than the public GFxLoader facade.
class LoadStateContext {
public:
    char pad[0x10];
    GFxLoaderState* state;
    GFxLog* log;
    GFxFile* FUN_0091DD20(const char*, unsigned);
};
// Opens a file through the installed opener, or logs its absence.
// FUNCTION: 0x0091DD20
GFxFile* LoadStateContext::FUN_0091DD20(const char* filename, unsigned flags) {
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
    GFxFile* result = opener->OpenFileChecked(filename, chosen);
    if ((temporary & 1) && cleanup) { GFxFile* tmp = (GFxFile*)cleanup; tmp->table->release(tmp, 0); }
    return result;
}
